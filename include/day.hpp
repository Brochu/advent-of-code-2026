#pragma once

#include <cstdio>

#include "parse.hpp"
#include "types.hpp"

#define ANS_SIZE 256

#define SV_FMT "%.*s"
#define SV_ARG(sv) (int)(sv).len, (sv).ptr
#define print_res(out, fmt, ...) sprintf_s(out, ANS_SIZE, fmt, __VA_ARGS__)

// Each day file defines both inputs (null-terminated) and solve().
// main picks the input at runtime: `aoc2026.exe test` uses test_in.
extern const char test_in[];
extern const char real_in[];

i32 solve(strview input, char p1[ANS_SIZE], char p2[ANS_SIZE]);
