#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdio>

#include "darray.hpp"
#include "day.hpp"
#include "hasht.hpp"
#include "parse.hpp"
#include "timer.hpp"
#include "types.hpp"

const char test_in[] = 
"7-8\n"
"6-9,8\n"
"1-4,6\n"
"5-7,6,2\n"
"9-2,4\n"
"3-1\n"
"8-3\n";
const char real_in[] = {
    #include "../inputs/day6.inc"
};

struct light {
    i16 conn[4];
    i8 degree = 0;
};

i16 get_next_travel(light *lights, i16 prev, i16 curr) {
    if (prev < 0) {
        return lights[curr].conn[0];
    }

    for (i32 i = 0; i < lights[curr].degree; i++) {
        i16 next = lights[curr].conn[i];
        if (next == prev) {
            continue;
        }

        bool valid = true;
        for (i32 j = 0; j < lights[next].degree; j++) {
            i16 nn = lights[next].conn[j];
            if (nn == curr) {
                continue;
            }

            for (i32 k = 0; k < lights[prev].degree; k++) {
                valid &= nn != lights[prev].conn[k];
            }
        }
        
        if (valid) {
            return next;
        }
    }
    
    assert(false); // Some part of the graph isn't fully connected??
    return -1;
}

i16 get_next_turn(light *lights, i16 curr) {
    for (i32 i = 0; i < lights[curr].degree; i++) {
        i16 next = lights[curr].conn[i];
        if (lights[next].degree == 4) {
            return next;
        }
    }
    
    assert(false); // Some part of the graph isn't fully connected??
    return -1;
}

i32 solve(strview input, char p1[ANS_SIZE], char p2[ANS_SIZE]) {
    u64 start = time_get_counter();
    
    strview quick_scan = input;
    i64 next = 0;
    i16 limit = INT16_MIN;
    while (sv_next_int(&quick_scan, &next)) {
        next = std::abs(next);
        limit = std::max(limit, static_cast<i16>(next + 1));
    }
    
    light *lights = arr_init<light>(limit);
    arr_header(lights)->size = arr_cap(lights);
    for (i32 i = 0; i < arr_size(lights); i++) {
        lights[i].degree = 0;
    }

    strview *lines = arr_init<strview>();
    sv_split(input, sv("\n"), &lines);
    for (i32 i = 0; i < arr_size(lines); i++) {
        i64 from = 0;
        sv_next_int(&lines[i], &from);
        light &f_light = lights[from];

        i64 to = 0;
        lines[i].ptr++;
        lines[i].len--;
        while(sv_next_int(&lines[i], &to)) {
            light &t_light = lights[to];
            f_light.conn[f_light.degree++] = static_cast<i16>(to);
            t_light.conn[t_light.degree++] = static_cast<i16>(from);
        }
    }

    i32 light_count = 0;
    i32 corner_idx = -1;
    for (i32 i = 0; i < arr_size(lights); i++) {
        if (lights[i].degree != 0) {
            light_count++;
        }
        if (corner_idx == -1 && lights[i].degree == 2) {
            printf("Corner found at %i\n", static_cast<i16>(i));
            corner_idx = i;
        }
    }
    i32 travel_dist = sqrt(light_count) / 2;
    printf("Light num = %i; start from %i; travel %i spaces\n", light_count, corner_idx, travel_dist);
   
    i32 prev = -1;
    i32 current_idx = corner_idx;
    for (i32 i = 0; i < 2 * travel_dist; i++) {
        i16 new_idx = 0;
        if (i == travel_dist) {
            new_idx = get_next_turn(lights, current_idx);
        } else {
            new_idx = get_next_travel(lights, prev, current_idx);
        }
        prev = current_idx;
        current_idx = new_idx;
    }

    u64 end = time_get_counter();
    f64 secs = time_elapsed_seconds(start, end);
    printf("\nTime spent: %.3lf ms\n", secs * 1000.0);

    print_res(p1, "%i", current_idx);
    print_res(p2, "%i", 0);
    return 0;
}
