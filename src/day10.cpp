#include <algorithm>
#include <cstdio>

#include "darray.hpp"
#include "day.hpp"
#include "grid.hpp"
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

struct Grid {
    char *map;
    vec2 ds;
    
    vec2 *robots;
    vec2 *shelters;
    
    Grid(vec2 dims, strview in) : ds(dims) {
        map = arr_init<char>(dims.x * dims.y);
        robots = arr_init<vec2>();
        shelters = arr_init<vec2>();
        
        for (i32 i = 0; i < in.len; i++) {
            if (in.ptr[i] == '\n' || in.ptr[i] == NULL) {
                continue;
            }
            arr_push(&map, in.ptr[i]);
            i32 map_index = static_cast<i32>(arr_size(map) - 1);

            vec2 pos = { map_index % ds.x, map_index / ds.x };
            if (in.ptr[i] == '@') {
                arr_push(&robots, pos);
            }
            else if (in.ptr[i] == 'S') {
                arr_push(&shelters, pos);
            }
        }
    }
    
    void free_grid() {
        arr_free(shelters);
        arr_free(robots);
        arr_free(map);
    }
    
    bool check_coord(vec2 c) {
        return c.x >= 0 && c.x < ds.x && c.y >= 0 && c.y < ds.y;
    }
    
    char &get(vec2 c) {
        return map[(c.y * ds.x) + c.x];
    }
};

i32 solve(strview input, char p1[ANS_SIZE], char p2[ANS_SIZE]) {
    u64 start = time_get_counter();
    
    strview *raw_regions = arr_init<strview>();
    sv_split(input, sv("\n\n"), &raw_regions);

    strview *lines = arr_init<strview>();
    Grid *grids = arr_init<Grid>(arr_size(raw_regions));
    for (i32 i = 0; i < arr_size(raw_regions); i++) {
        arr_clear(lines);
        sv_split(raw_regions[i], sv("\n"), &lines);

        i32 width = static_cast<i32>(lines[0].len);
        i32 height = static_cast<i32>(arr_size(lines));
        arr_push(&grids, { { width, height }, raw_regions[i] });
    }
    arr_free(lines);
    
    for (i32 i = 0; i < arr_size(grids); i++) {
        Grid &g = grids[i];
        printf("(%i, %i)\n", grids[i].ds.x, grids[i].ds.y);
        for (i32 j = 0; j < arr_size(grids[i].shelters); j++) {
            vec2 s = g.shelters[j];
            printf("SHELTER: (%i, %i)\n", s.x, s.y);
        }
        for (i32 j = 0; j < arr_size(grids[i].robots); j++) {
            vec2 r = g.robots[j];
            printf("ROBOT: (%i, %i)\n", r.x, r.y);
        }

        for (i32 y = 0; y < grids[i].ds.y; y++) {
            for (i32 x = 0; x < grids[i].ds.x; x++) {
                vec2 pos = { x, y };
                printf("%c", grids[i].get(pos));
            }
            printf("\n");
        }
        printf("\n");
    }
    
    i64 sol1 = 1;
    for (i32 i = 0; i < arr_size(grids); i++) {
        Grid &current = grids[i];
        i32 *dists = arr_init_fill<i32>(current.ds.x * current.ds.y, INT32_MAX);
        vec2 *nexts = arr_init_fill<vec2>(current.ds.x * current.ds.y, { -1, -1 });
        i8 *visited = arr_init_fill<i8>(current.ds.x * current.ds.y, 0);
        
        vec2 *Q = arr_init<vec2>();
        for (i32 i = 0; i < arr_size(current.shelters); i++) {
            i32 index = (current.shelters[i].y * current.ds.x) + current.shelters[i].x;
            dists[index] = 0;
            arr_push(&Q, current.shelters[i]);
        }
        i32 idx = 0;
        
        while (idx < arr_size(Q)) {
            vec2 pos = Q[idx++];
            i32 index = (pos.y * current.ds.x) + pos.x;
            
            if (visited[index]) {
                continue;
            }
            visited[index] = 1;
            
            for (i32 i = 0; i < 4; i++) {
                vec2 target = pos + DIRS4[i];
                i32 n = (target.y * current.ds.x) + target.x;
                if (current.check_coord(target) && (current.get(target) == '.' || current.get(target) == '@') && dists[n] > dists[index]) {
                    dists[n] = dists[index] + 1;
                    nexts[n] = pos;
                    arr_push(&Q, target);
                }
            }
        }
        
        i64 grid_result = 0;
        for (i32 j = 0; j < arr_size(current.robots); j++) {
            vec2 rob = current.robots[j];
            i32 irob = (rob.y * current.ds.x) + rob.x;
            printf("[Robot #%i] dist = %i\n", j, dists[irob]);
            
            grid_result += (i64)dists[irob];
        }
        printf("Total for grid #%i -> %lld\n", i, grid_result);
        printf("---\n");
        
        sol1 *= grid_result;

        arr_free(visited);
        arr_free(nexts);
        arr_free(dists);
    }

    u64 end = time_get_counter();
    f64 secs = time_elapsed_seconds(start, end);
    printf("\nTime spent: %.3lf ms\n", secs * 1000.0);

    arr_free(grids);
    arr_free(raw_regions);

    print_res(p1, "%lld", sol1);
    print_res(p2, "%i", 0);
    return 0;
}
