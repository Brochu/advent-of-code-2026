#include <cstdio>
#include <cstring>

#include "darray.hpp"
#include "day.hpp"
#include "grid.hpp"
#include "parse.hpp"
#include "timer.hpp"
#include "types.hpp"

#ifdef TEST
const char *in =
"#######\n"
"#######\n"
"#######\n"
"#######\n"
"#######\n"
"#######\n"
"#######\n";
#else
const char in[] = {
    #include "../inputs/day3.inc"
};
#endif
strview input { in, strlen(in) };

i32 solve(char p1[ANS_SIZE], char p2[ANS_SIZE]) {
    u64 start = time_get_counter();

    strview eol = sv_find(input, sv("\n"));
    i32 size = (eol.ptr - input.ptr);
    i8 *map = arr_init<i8>(65535);
    vec2 *trees = arr_init<vec2>();

    for (i32 i = 0; i < input.len; i++) {
        char c = input.ptr[i];
        if (c == '#') {
            i32 idx = arr_size(map);
            arr_push(&map, 1);
            arr_push(&trees, { idx % size, idx / size });
        }
        else if (c == '.') {
            arr_push(&map, 0);
        }
    }
    printf("Found %lld trees in this (%i, %i) map\n", arr_size(trees), size, size);

    i32 sol1 = 0;
    i32 sol2 = 0;
    for (i32 i = 0; i < arr_size(trees); ++i) {
        for (i32 j = i + 1; j < arr_size(trees); ++j) {

            vec2 first = trees[i];
            vec2 second = trees[j];
            
            vec2 v = second - first;
            
            if (v.x <= 0) {
                continue;
            }

            // direction to check for squares in
            vec2 r = { -v.y, v.x };

            vec2 f_o = { first.x + r.x, first.y + r.y };
            bool f_valid = !(f_o.x < 0 || f_o.x >= size || f_o.y < 0 || f_o.y >= size);
            vec2 s_o = { second.x + r.x, second.y + r.y };
            bool s_valid = !(s_o.x < 0 || s_o.x >= size || s_o.y < 0 || s_o.y >= size);
            
            if (f_valid && s_valid && map[(f_o.y * size) + f_o.x] && map[(s_o.y * size) + s_o.x]) {
                if (v.y == 0) {
                    sol1++;
                }
                sol2++;
            }

        }
    }

    u64 end = time_get_counter();
    f64 secs = time_elapsed_seconds(start, end);
    printf("Time spent: %.3lf ms\n", secs * 1000.0);

    print_res(p1, "%i", sol1);
    print_res(p2, "%i", sol2);
    return 0;
}
