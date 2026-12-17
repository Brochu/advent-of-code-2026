#include <cstdio>

#include "day.hpp"
#include "parse.hpp"
#include "timer.hpp"
#include "types.hpp"

const char test_in[] =
"###################\n"
"#@#...#@....#@....#\n"
"#.#.#.#.###.#.#####\n"
"#...#.#.#.#.#.#...#\n"
"#.#####.#.#.#.#.#.#\n"
"#....S#...#S#...#S#\n"
"###################\n"
"\n"
"#########################\n"
"#@..#.#@....#@..#.#@....#\n"
"#.###.#.#####.#.#.#####.#\n"
"#.....#.#...#.#.#.#.#...#\n"
"#####.#.#.###.###.#.#.###\n"
"#....S#....S#....S#....S#\n"
"#########################\n"
"\n"
"#########################\n"
"#@..#...#@....#.#@......#\n"
"#.#.#.#.#.#####.#.#.#####\n"
"#.#...#.#.#.....#.#.....#\n"
"#.#######.#.###.#.#####.#\n"
"#...#...#.#...#.#.#...#.#\n"
"#.#.#.###.###.#.#.###.#.#\n"
"#.#....S#.....#S#...#..S#\n"
"#########################\n";
const char real_in[] = {
    #include "../inputs/day10.inc"
};

i32 solve(strview input, char p1[ANS_SIZE], char p2[ANS_SIZE]) {
    u64 start = time_get_counter();
    
    printf("'\n" SV_FMT "'\n", SV_ARG(input));

    u64 end = time_get_counter();
    f64 secs = time_elapsed_seconds(start, end);
    printf("\nTime spent: %.3lf ms\n", secs * 1000.0);

    print_res(p1, "%i", 0);
    print_res(p2, "%i", 0);
    return 0;
}
