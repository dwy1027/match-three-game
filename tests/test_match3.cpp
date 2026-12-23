#include "match3.hpp"

#include <cstdlib>
#include <iostream>
#include <random>
#include <string>

namespace {

int g_failures = 0;

void expect(bool condition, const std::string& message) {
  if (!condition) {
    std::cerr << "FAIL: " << message << '\n';
    ++g_failures;
  }
}

match3::Board filled_board(int gem) {
  match3::Board board{};
  for (int row = 0; row < match3::kRows; ++row) {
    for (int col = 0; col < match3::kCols; ++col) {
      board[row][col] = gem;
    }
  }
  return board;
}

match3::Board pattern_board() {
  match3::Board board{};
  for (int row = 0; row < match3::kRows; ++row) {
    for (int col = 0; col < match3::kCols; ++col) {
      board[row][col] = (row + col) % match3::kGemTypes + 1;
    }
  }
  return board;
}

}  // namespace

int main() {
  {
    const match3::Board board = pattern_board();
    expect(match3::find_matches(board).empty(),
           "diagonal pattern should have no matches");
  }

  {
    match3::Board board = pattern_board();
    board[0][0] = board[0][1] = board[0][2] = 6;
    const auto matches = match3::find_matches(board);
    expect(matches.size() == 3, "horizontal three-in-a-row marks 3 cells");
    expect(matches.count({0, 0}) && matches.count({0, 1}) && matches.count({0, 2}),
           "horizontal match cells are the first three of row 0");
  }

  {
    match3::Board board = pattern_board();
    board[1][3] = board[2][3] = board[3][3] = board[4][3] = 5;
    const auto matches = match3::find_matches(board);
    expect(matches.size() == 4, "vertical four-in-a-row marks 4 cells");
  }

  {
    match3::Board board = pattern_board();
    expect(!match3::swap_cells(board, 0, 0, 0, 2),
           "non-adjacent swap is rejected");
    expect(!match3::swap_cells(board, 0, 0, -1, 0),
           "out-of-bounds swap is rejected");
    expect(match3::swap_cells(board, 0, 0, 0, 1), "adjacent swap succeeds");
  }

  {
    match3::Board board = pattern_board();
    board[0][0] = 1;
    board[0][1] = 2;
    board[0][2] = 1;
    board[1][1] = 1;
    std::mt19937 rng(1);
    int cleared = 0;
    const bool ok = match3::try_swap(board, 0, 1, 1, 1, rng, &cleared);
    expect(ok, "swap that creates a match is accepted");
    expect(cleared >= 3, "accepted swap clears at least three gems");
    expect(match3::find_matches(board).empty(),
           "board is stable after resolve");
    expect(!match3::has_empty(board), "refill leaves no empty cells");
  }

  {
    match3::Board board = pattern_board();
    std::mt19937 rng(2);
    const match3::Board before = board;
    int cleared = 0;
    const bool ok = match3::try_swap(board, 0, 0, 0, 1, rng, &cleared);
    expect(!ok, "swap that creates no match is rejected");
    expect(cleared == 0, "rejected swap clears nothing");
    expect(board == before, "rejected swap restores the board");
  }

  {
    match3::Board board = filled_board(1);
    board[6][0] = match3::kEmpty;
    board[7][0] = 2;
    match3::apply_gravity(board);
    expect(board[7][0] == 2, "gravity keeps the bottom gem in column 0");
    expect(board[6][0] == 1, "gravity drops the gem above the hole");
    expect(board[0][0] == match3::kEmpty, "gravity leaves an empty cell at the top");
  }

  {
    match3::Board board = pattern_board();
    board[0][0] = board[0][1] = board[0][2] = 6;
    const int cleared = match3::clear_cells(board, match3::find_matches(board));
    expect(cleared == 3, "clear removes the matched gems");
    expect(board[0][0] == match3::kEmpty && board[0][1] == match3::kEmpty &&
               board[0][2] == match3::kEmpty,
           "matched cells become empty");
    match3::apply_gravity(board);
    std::mt19937 rng(3);
    match3::refill(board, rng);
    expect(!match3::has_empty(board), "refill fills every empty cell");
    for (int row = 0; row < match3::kRows; ++row) {
      for (int col = 0; col < match3::kCols; ++col) {
        expect(board[row][col] >= 1 && board[row][col] <= match3::kGemTypes,
               "refilled gems stay in range");
      }
    }
  }

  {
    std::mt19937 rng(42);
    const match3::Board board = match3::make_playable_board(rng);
    expect(match3::find_matches(board).empty(),
           "new boards start with no matches");
    expect(match3::has_valid_move(board), "new boards have at least one move");
  }

  if (g_failures != 0) {
    std::cerr << g_failures << " test(s) failed\n";
    return 1;
  }
  std::cout << "All match-three tests passed\n";
  return 0;
}
