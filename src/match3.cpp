#include "match3.hpp"

#include <iostream>

namespace match3 {
namespace {

bool same_gem(int a, int b) { return a != kEmpty && a == b; }

void mark_run(std::set<Cell>& matches, int row, int col, int length,
              bool horizontal) {
  for (int i = 0; i < length; ++i) {
    if (horizontal) {
      matches.insert({row, col + i});
    } else {
      matches.insert({row + i, col});
    }
  }
}

}  // namespace

bool in_bounds(int row, int col) {
  return row >= 0 && row < kRows && col >= 0 && col < kCols;
}

bool adjacent(int row1, int col1, int row2, int col2) {
  const int dr = row1 > row2 ? row1 - row2 : row2 - row1;
  const int dc = col1 > col2 ? col1 - col2 : col2 - col1;
  return dr + dc == 1;
}

Board make_empty_board() {
  Board board{};
  return board;
}

Board make_random_board(std::mt19937& rng) {
  std::uniform_int_distribution<int> gem(1, kGemTypes);
  Board board{};
  for (int row = 0; row < kRows; ++row) {
    for (int col = 0; col < kCols; ++col) {
      board[row][col] = gem(rng);
    }
  }
  return board;
}

Board make_playable_board(std::mt19937& rng) {
  for (int attempt = 0; attempt < 200; ++attempt) {
    Board board = make_random_board(rng);
    if (find_matches(board).empty() && has_valid_move(board)) {
      return board;
    }
  }

  // Deterministic fallback: a repeating pattern with no opening matches and
  // at least one swap that creates a match.
  Board board{};
  for (int row = 0; row < kRows; ++row) {
    for (int col = 0; col < kCols; ++col) {
      board[row][col] = (row + col) % kGemTypes + 1;
    }
  }
  board[0][0] = 1;
  board[0][1] = 2;
  board[0][2] = 1;
  board[1][1] = 1;
  return board;
}

std::set<Cell> find_matches(const Board& board) {
  std::set<Cell> matches;

  for (int row = 0; row < kRows; ++row) {
    int col = 0;
    while (col < kCols) {
      int end = col + 1;
      while (end < kCols && same_gem(board[row][col], board[row][end])) {
        ++end;
      }
      const int length = end - col;
      if (length >= 3 && board[row][col] != kEmpty) {
        mark_run(matches, row, col, length, true);
      }
      col = end;
    }
  }

  for (int col = 0; col < kCols; ++col) {
    int row = 0;
    while (row < kRows) {
      int end = row + 1;
      while (end < kRows && same_gem(board[row][col], board[end][col])) {
        ++end;
      }
      const int length = end - row;
      if (length >= 3 && board[row][col] != kEmpty) {
        mark_run(matches, row, col, length, false);
      }
      row = end;
    }
  }

  return matches;
}

bool swap_cells(Board& board, int row1, int col1, int row2, int col2) {
  if (!in_bounds(row1, col1) || !in_bounds(row2, col2)) {
    return false;
  }
  if (!adjacent(row1, col1, row2, col2)) {
    return false;
  }
  const int tmp = board[row1][col1];
  board[row1][col1] = board[row2][col2];
  board[row2][col2] = tmp;
  return true;
}

int clear_cells(Board& board, const std::set<Cell>& cells) {
  int cleared = 0;
  for (const Cell& cell : cells) {
    if (!in_bounds(cell.first, cell.second)) {
      continue;
    }
    if (board[cell.first][cell.second] != kEmpty) {
      board[cell.first][cell.second] = kEmpty;
      ++cleared;
    }
  }
  return cleared;
}

void apply_gravity(Board& board) {
  for (int col = 0; col < kCols; ++col) {
    int write_row = kRows - 1;
    for (int row = kRows - 1; row >= 0; --row) {
      if (board[row][col] != kEmpty) {
        board[write_row][col] = board[row][col];
        if (write_row != row) {
          board[row][col] = kEmpty;
        }
        --write_row;
      }
    }
    for (int row = write_row; row >= 0; --row) {
      board[row][col] = kEmpty;
    }
  }
}

void refill(Board& board, std::mt19937& rng) {
  std::uniform_int_distribution<int> gem(1, kGemTypes);
  for (int row = 0; row < kRows; ++row) {
    for (int col = 0; col < kCols; ++col) {
      if (board[row][col] == kEmpty) {
        board[row][col] = gem(rng);
      }
    }
  }
}

int resolve(Board& board, std::mt19937& rng) {
  int total_cleared = 0;
  for (int step = 0; step < 64; ++step) {
    const std::set<Cell> matches = find_matches(board);
    if (matches.empty()) {
      break;
    }
    total_cleared += clear_cells(board, matches);
    apply_gravity(board);
    refill(board, rng);
  }
  return total_cleared;
}

bool try_swap(Board& board, int row1, int col1, int row2, int col2,
              std::mt19937& rng, int* cleared) {
  if (cleared != nullptr) {
    *cleared = 0;
  }
  if (!swap_cells(board, row1, col1, row2, col2)) {
    return false;
  }
  if (find_matches(board).empty()) {
    swap_cells(board, row1, col1, row2, col2);
    return false;
  }
  const int n = resolve(board, rng);
  if (cleared != nullptr) {
    *cleared = n;
  }
  return true;
}

bool has_empty(const Board& board) {
  for (int row = 0; row < kRows; ++row) {
    for (int col = 0; col < kCols; ++col) {
      if (board[row][col] == kEmpty) {
        return true;
      }
    }
  }
  return false;
}

bool has_valid_move(const Board& board) {
  Board copy = board;
  for (int row = 0; row < kRows; ++row) {
    for (int col = 0; col < kCols; ++col) {
      const int neighbors[2][2] = {{row, col + 1}, {row + 1, col}};
      for (const auto& next : neighbors) {
        if (!in_bounds(next[0], next[1])) {
          continue;
        }
        swap_cells(copy, row, col, next[0], next[1]);
        const bool matched = !find_matches(copy).empty();
        swap_cells(copy, row, col, next[0], next[1]);
        if (matched) {
          return true;
        }
      }
    }
  }
  return false;
}

void print_board(const Board& board) {
  std::cout << "   ";
  for (int col = 0; col < kCols; ++col) {
    std::cout << col << ' ';
  }
  std::cout << '\n';
  for (int row = 0; row < kRows; ++row) {
    std::cout << row << "  ";
    for (int col = 0; col < kCols; ++col) {
      const int gem = board[row][col];
      if (gem == kEmpty) {
        std::cout << ". ";
      } else {
        std::cout << static_cast<char>('A' + gem - 1) << ' ';
      }
    }
    std::cout << '\n';
  }
}

}  // namespace match3
