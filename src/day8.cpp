#include <cstdio>

#include "day.hpp"
#include "parse.hpp"
#include "timer.hpp"
#include "types.hpp"

const char test_in[] =
"Seed: abcde\n"
"Password start: 60\n"
"Password length: 8\n";
const char real_in[] = {
    #include "../inputs/day8.inc"
};

i32 solve(strview input, char p1[ANS_SIZE], char p2[ANS_SIZE]) {
    u64 start = time_get_counter();
    
    printf("'" SV_FMT "'\n", SV_ARG(input));

    u64 end = time_get_counter();
    f64 secs = time_elapsed_seconds(start, end);
    printf("\nTime spent: %.3lf ms\n", secs * 1000.0);

    print_res(p1, "%i", 0);
    print_res(p2, "%i", 0);
    return 0;
}
