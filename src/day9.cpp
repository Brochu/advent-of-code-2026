#include <algorithm>
#include <cassert>
#include <cstdio>

#include "darray.hpp"
#include "day.hpp"
#include "grid.hpp"
#include "parse.hpp"
#include "timer.hpp"
#include "types.hpp"

const char test_in[] =
"...#..\n"
"......\n"
"F...F.\n"
"L..7..\n"
"......\n"
"...#..\n";
const char real_in[] = {
    #include "../inputs/day9.inc"
};

struct Grid {
    char *map;
    vec2 ds;
    
    Grid(vec2 dims, strview in) : ds(dims) {
        map = arr_init<char>(dims.x * dims.y);
        
        for (i32 i = 0; i < in.len; i++) {
            if (in.ptr[i] == '\n' || in.ptr[i] == NULL) {
                continue;
            }
            arr_push(&map, in.ptr[i]);
        }
    }
    
    void free_grid() {
        arr_free(map);
    }
    
    bool check_coord(vec2 c) {
        return c.x >= 0 && c.x < ds.x && c.y >= 0 && c.y < ds.y;
    }
    
    char &get(vec2 c) {
        return map[(c.y * ds.x) + c.x];
    }
    
    void explore_coord(vec2 c, i8 *out) {
        // out MUST be an array of 4 i8s
        // 0 down; 1 right; 2 up; 3 left
        std::fill(out, out + 4, 0);
        
        static const char *valid_conn[4] = {
            ".|LJ",
            ".-7J",
            ".|F7",
            ".-FL",
        };

        for (i32 i = 0; i < 4; i++) {
            vec2 target = c + DIRS4[i];
            if (check_coord(target)) {
                char &e = get(target);
                const char *poss = valid_conn[i];
                i8 open = e == poss[0] || e == poss[1] || e == poss[2];
                
                out[i] = open;
            }
        }
    }
};

i64 calc_print_time(char tile, vec2 pos) {
    i64 base = 0;
    if      (tile == '|') { base = 2; }
    else if (tile == '-') { base = 3; }
    else if (tile == 'F') { base = 5; }
    else if (tile == '7') { base = 7; }
    else if (tile == 'L') { base = 11; }
    else if (tile == 'J') { base = 13; }
    else { assert(false && "Invalid tile sent to calc_print_time(...)!"); }
    
    i64 pos_factor = (pos.x * 1000) + pos.y;
    return base * pos_factor;
}

i32 solve(strview input, char p1[ANS_SIZE], char p2[ANS_SIZE]) {
    u64 start = time_get_counter();
    
    strview *lines = arr_init<strview>();
    sv_split(input, sv("\n"), &lines);
    vec2 dimensions = { static_cast<i32>(lines[0].len), static_cast<i32>(arr_size(lines)) };
    printf("grid dims: (%i, %i)\n", dimensions.x, dimensions.y);
    
    Grid g { dimensions, input };
    i8 is_open[4];
    for (i32 y = 0; y < g.ds.y; y++) {
        for (i32 x = 0; x < g.ds.y; x++) {
            g.explore_coord({ x, y }, is_open);
            printf("(%i, %i) -> [ d %i, r %i, u %i, l %i ]\n", x, y, is_open[0], is_open[1], is_open[2], is_open[3]);
        }
    }

    u64 end = time_get_counter();
    f64 secs = time_elapsed_seconds(start, end);
    printf("\nTime spent: %.3lf ms\n", secs * 1000.0);

    print_res(p1, "%i", 0);
    print_res(p2, "%i", 0);

    arr_free(lines);
    return 0;
}
