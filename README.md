# advent-of-code-2026

My solutions for [Advent of Code](https://adventofcode.com/2026), 2026 edition. Using simple C-style C++ without relying too much on `std::` structures: small hand-rolled helpers (dynamic arrays, hash table, string views, ...) instead.

## Layout

```
src/
  main.cpp      entry point, prints both answers, plus the helper implementations
  dayN.cpp      one file per day, each implements solve()
  day0.cpp      starting template for a new day
include/
  day.hpp       solve() signature, ANS_SIZE, print_res / SV_FMT / SV_ARG macros
  types.hpp     sized types (i32, u64, f64, ...)
  darray.hpp    stretchy-buffer style dynamic array (arr_init, arr_push, arr_size, ...)
  hasht.hpp     open addressing hash table (integer, strview and vec2 keys)
  heap.hpp      binary min-heap built on top of darray
  parse.hpp     strview and parsing helpers (sv_split, sv_next_int, ...)
  grid.hpp      vec2, DIRS4 / DIRS8, manhattan distance
  math.hpp      mod_floor, gcd / lcm, ipow, mod_pow
  timer.hpp     QueryPerformanceCounter based timing
inputs/         puzzle inputs as dayN.inc (git-ignored)
```

## Requirements

- Windows, with the MSVC toolchain (`cl` / `link`) available, e.g. from a *Developer Command Prompt for VS*
- Python 3, only to download inputs

## Getting the inputs

Puzzle inputs are not committed (as requested by the AoC author). To fetch one:

1. Log in on adventofcode.com and copy the value of the `session` cookie.
2. Paste it in a file named `.aoc_session` at the root of the repo (it's git-ignored).
3. Run:

```
python get_input.py <day> [--force]
```

This writes `inputs/day<N>.inc`, the input as a list of bytes ready to be `#include`d directly into the day's source file.

## Building and running

```
build.bat <day> [release]
aoc2026.exe          # real input
aoc2026.exe test     # example input from the puzzle text
```

- `release` builds with `-O2` instead of `-Od`
- each day file defines both `real_in` and `test_in`; the exe picks one at runtime

Only `main.cpp` and the selected day are compiled, into `aoc2026.exe`.

## Adding a new day

1. `python get_input.py <N>`
2. Copy `src/day0.cpp` to `src/day<N>.cpp`, point the `real_in` `#include` at `../inputs/day<N>.inc` and paste the example into `test_in`
3. Implement `solve()`, writing the answers with `print_res(p1, ...)` and `print_res(p2, ...)`
4. `build.bat <N>` and run `aoc2026.exe`
