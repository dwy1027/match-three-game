# Validation

Commands run in this workspace:

```sh
make
make test
printf '0 2 1 2\nquit\n' | ./match3 42
```

Results:

- `make` built `match3` with `g++ -std=c++17 -Wall -Wextra -Werror -O2`.
- `make test` printed `All match-three tests passed`.
- `./match3 42` accepted the swap `0 2 1 2`, printed `Cleared 3 gems.`, and exited after `quit`.
