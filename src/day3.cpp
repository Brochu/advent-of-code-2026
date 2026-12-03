#include <stdio.h>

#include "day.hpp"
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

    i8 *map = arr_init<i8>(65535);
    char *display = arr_init<char>(65535);
    i32 size = 0;
    for (i32 i = 0; i < input.len; i++) {
        char c = input.ptr[i];
        if (size == 0 && c == '\n') {
            size = i;
        }
        if (c != '\n') {
            arr_push(&map, c == '#' ? 1 : 0);
        }
        arr_push(&display, c);
    }
    arr_push(&display, '\0');
    printf("resolution -> %i x %i; map length = %lld\n", size, size, arr_size(map));
    printf("%s", display);

    i32 sol1 = 0;
    for (i32 curr = size; curr > 0; curr--) {

        for (i32 y = 0; y+curr-1 < size-1; y++) {
            for (i32 x = 0; x+curr-1 < size-1; x++) {
                i32 tl = (y*size) + x;
                i32 tr = (y*size) + (x+curr);
                i32 br = ((y+curr)*size) + (x+curr);
                i32 bl = ((y+curr)*size) + (x);
                if (map[tl] && map[tr] && map[br] && map[bl]) {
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
