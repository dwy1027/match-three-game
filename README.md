# match-three-game

Console match-three game written in C++17. The board is an 8×8 grid of six gem types, shown as letters `A`–`F`. Swap two adjacent gems to make a horizontal or vertical line of three or more. Matched gems are cleared, gems above them fall down, empty cells are refilled, and cascades continue until the board is stable.

## Status

Playable in the terminal: swap, match detection, clearing, gravity, refill, scoring, and a simple game loop are implemented.

Unfinished:

- No graphical interface
- No special gems, blockers, or level goals
- No move limit or saved games

## Build and run

Requires a C++17 compiler such as `g++`.

```sh
make
./match3
```

Pass an optional integer seed for a reproducible starting board:

```sh
./match3 42
```

Enter moves as four 0-based indexes:

```text
row1 col1 row2 col2
```

Type `help` to reprint the instructions, or `quit` to exit.

## Tests

```sh
make test
```

The tests cover match detection, legal and illegal swaps, gravity, refill, and starting-board generation.

## License

MIT. See [LICENSE](LICENSE).
