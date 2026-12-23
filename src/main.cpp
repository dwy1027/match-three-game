#include "match3.hpp"

#include <cstdint>
#include <iostream>
#include <random>
#include <string>

namespace {

void print_help() {
  std::cout
      << "Match-three console game\n"
      << "Swap two adjacent gems to make a line of three or more.\n"
      << "Enter: row1 col1 row2 col2   (0-based indexes)\n"
      << "Commands: help, quit\n";
}

}  // namespace

int main(int argc, char** argv) {
  std::uint32_t seed = std::random_device{}();
  if (argc >= 2) {
    try {
      seed = static_cast<std::uint32_t>(std::stoul(argv[1]));
    } catch (const std::exception&) {
      std::cerr << "Usage: " << argv[0] << " [seed]\n";
      return 1;
    }
  }

  std::mt19937 rng(seed);
  match3::Board board = match3::make_playable_board(rng);
  int score = 0;

  print_help();
  std::cout << "Seed: " << seed << "\n\n";

  while (true) {
    match3::print_board(board);
    std::cout << "Score: " << score << "\n> ";

    std::string token;
    if (!(std::cin >> token)) {
      std::cout << '\n';
      break;
    }
    if (token == "quit" || token == "q") {
      break;
    }
    if (token == "help") {
      print_help();
      continue;
    }

    int row1 = 0;
    int col1 = 0;
    int row2 = 0;
    int col2 = 0;
    try {
      row1 = std::stoi(token);
    } catch (const std::exception&) {
      std::cout << "Expected four indexes, or help/quit.\n";
      std::string rest;
      std::getline(std::cin, rest);
      continue;
    }
    if (!(std::cin >> col1 >> row2 >> col2)) {
      std::cout << '\n';
      break;
    }

    int cleared = 0;
    if (!match3::try_swap(board, row1, col1, row2, col2, rng, &cleared)) {
      std::cout << "That swap is not allowed. Choose two adjacent gems that "
                   "create a match.\n\n";
      continue;
    }
    score += cleared;
    std::cout << "Cleared " << cleared << " gems.\n\n";

    if (!match3::has_valid_move(board)) {
      std::cout << "No remaining moves. Starting a new board.\n\n";
      board = match3::make_playable_board(rng);
    }
  }

  std::cout << "Final score: " << score << '\n';
  return 0;
}
