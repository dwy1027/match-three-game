#pragma once

#include <array>
#include <random>
#include <set>
#include <utility>

namespace match3 {

constexpr int kRows = 8;
constexpr int kCols = 8;
constexpr int kGemTypes = 6;
constexpr int kEmpty = 0;

using Board = std::array<std::array<int, kCols>, kRows>;
using Cell = std::pair<int, int>;

bool in_bounds(int row, int col);
bool adjacent(int row1, int col1, int row2, int col2);

Board make_empty_board();
Board make_random_board(std::mt19937& rng);
Board make_playable_board(std::mt19937& rng);

std::set<Cell> find_matches(const Board& board);
bool swap_cells(Board& board, int row1, int col1, int row2, int col2);
int clear_cells(Board& board, const std::set<Cell>& cells);
void apply_gravity(Board& board);
void refill(Board& board, std::mt19937& rng);
int resolve(Board& board, std::mt19937& rng);
bool try_swap(Board& board, int row1, int col1, int row2, int col2,
              std::mt19937& rng, int* cleared = nullptr);
bool has_empty(const Board& board);
bool has_valid_move(const Board& board);
void print_board(const Board& board);

}  // namespace match3
