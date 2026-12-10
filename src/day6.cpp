#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdio>

#include "darray.hpp"
#include "day.hpp"
#include "hasht.hpp"
#include "grid.hpp"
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

i16 get_nonplaced_conn(vec2 *embeds, light &e) {
    for (int i = 0; i < e.degree; i++) {
        vec2 test = embeds[e.conn[i]];

        if (test.x == -1 && test.y == -1) {
            return e.conn[i];
        }
    }
    
    assert(false);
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
    i32 side_len = sqrt(light_count);
    printf("Light num = %i; start corner %i\n", light_count, corner_idx);
   
    vec2 *embeds = arr_init<vec2>(limit);
    arr_header(embeds)->size = arr_cap(embeds);
    std::fill(embeds, embeds + arr_size(embeds), vec2(-1, -1));
    
    hash_table<vec2, i32> pos2idx = hash_table<vec2, i32>::init();
    
    i32 *edge = arr_init<i32>(side_len);
    i32 cur = corner_idx;
    i32 prev = -1;
    for (i32 i = 0; i < side_len; i++) {
        if (i != 0) {
            i32 n = get_next_travel(lights, prev, cur);
            prev = cur;
            cur = n;
        }
        embeds[cur].x = 0;
        embeds[cur].y = i;
        pos2idx.put(embeds[cur], cur);
        arr_push(&edge, cur);
    }
    
    for (i32 j = 0; j < side_len-1; j++) {
        for (i32 i = 0; i < arr_size(edge); i++) {
            i32 from = edge[i];
            edge[i] = get_nonplaced_conn(embeds, lights[from]);
            
            embeds[edge[i]].x = embeds[from].x + 1;
            embeds[edge[i]].y = embeds[from].y;
            pos2idx.put(embeds[edge[i]], edge[i]);
        }
    }

    i32 sol1 = *pos2idx.get({ side_len/2, side_len/2 });
    
    #if 0
    vec2 t1 = { 11, 20 };
    vec2 t2 = { 10, 22 };
    vec2 t3 = { 12, 20 };
    vec2 gsol2 = embeds[7];
    #else
    vec2 t1 = { 47, 30 };
    vec2 t2 = { 29, 59 };
    vec2 t3 = { 56, 35 };
    vec2 gsol2 = embeds[2026];
    #endif
    vec2 g1 = embeds[1];
    vec2 g2 = embeds[2];
    vec2 g3 = embeds[3];
    
    double dr21x = g2.x - g1.x;
    double dr21y = g2.y - g1.y;
    double dr31x = g3.x - g1.x;
    double dr31y = g3.y - g1.y;
    double D = dr21x * dr31y - dr21y * dr31x;
    printf("found left side determinent = %lf\n", D);

    double dt21x = t2.x - t1.x;
    double dt21y = t2.y - t1.y;
    double dt31x = t3.x - t1.x;
    double dt31y = t3.y - t1.y;
    double Da = dt21x * dr31y - dr21y * dt31x;
    printf("a = %lf\n", Da / D);
    double Db = dr21x * dt31x - dt21x * dr31x;
    printf("b = %lf\n", Db / D);

    double Dc = dt21y * dr31y - dr21y * dt31y;
    printf("c = %lf\n", Dc / D);
    double Dd = dr21x * dt31y - dt21y * dr31x;
    printf("d = %lf\n", Dd / D);
    
    double drx = gsol2.x - g1.x;
    double dry = gsol2.y - g1.y;
    
    vec2 res;
    res.x = static_cast<i32>(lround((Da / D) * drx + ( Db / D) * dry));
    res.y =  static_cast<i32>(lround((Dc / D) * drx + ( Dd / D) * dry));
    res = res + t1;

    u64 end = time_get_counter();
    f64 secs = time_elapsed_seconds(start, end);
    printf("\nTime spent: %.3lf ms\n", secs * 1000.0);

    arr_free(edge);
    pos2idx.free_hash();
    arr_free(embeds);
    arr_free(lines);
    arr_free(lights);

    print_res(p1, "%i", sol1);
    print_res(p2, "%i,%i", res.x, res.y);
    return 0;
}
