#include <stdio.h>

#include "day.hpp"
#include "grid.hpp"
#include "parse.hpp"
#include "timer.hpp"
#include "types.hpp"

#ifdef TEST
const char *in =
"#####\n"
"#####\n"
"#####\n"
"#####\n"
"#####\n";
#else
const char in[] = {
    #include "../inputs/day3.inc"
};
#endif
strview input { in, strlen(in) };

i32 solve(char p1[ANS_SIZE], char p2[ANS_SIZE]) {
    u64 start = time_get_counter();

    strview *lines = arr_init<strview>();
    sv_split(input, sv("\n"), &lines);
    for (i32 i = 0; i < arr_size(lines); i++) {
        printf(" ' " SV_FMT " '\n", SV_ARG(lines[i]));
    }

    i32 size = (i32)arr_size(lines);
    printf("resolution -> %i x %i\n", size, size);

    i32 sol1 = 0;
    for (i32 curr = size; curr > 0; curr--) {

        for (i32 y = 0; y+curr-1 < size-1; y++) {
            for (i32 x = 0; x+curr-1 < size-1; x++) {
                char tl = lines[y].ptr[x];
                char tr = lines[y].ptr[x+curr];
                char br = lines[y+curr].ptr[x+curr];
                char bl = lines[y+curr].ptr[x];
                //printf("[curr = %i] checking (%i, %i) -> ( %c, %c, %c, %c)\n", curr, x, y, tl, tr, br, bl);
                if (tl == '#' && tr == '#' && br == '#' && bl == '#') {
                    sol1++;
                }
            }
        }

    }

    u64 end = time_get_counter();
    f64 secs = time_elapsed_seconds(start, end);
    printf("Time spent: %.3lf ms\n", secs * 1000.0);

    print_res(p1, "%i", sol1);
    print_res(p2, "%i", 0);
    return 0;
}
