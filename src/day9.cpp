#include <algorithm>
#include <cassert>
#include <cstdio>

#include "darray.hpp"
#include "day.hpp"
#include "grid.hpp"
#include "hasht.hpp"
#include "parse.hpp"
#include "timer.hpp"
#include "types.hpp"

const char test_in[] =
//"...#..\n"
//"......\n"
//"F...F.\n"
//"L..7..\n"
//"......\n"
//"...#..\n";

"..........\n"
".|.F..|...\n"
"..|....-..\n"
"...L.F-..J\n"
"L...#...-.\n"
".....-...|\n"
"..7#L..|..\n"
"|.........\n"
"..||..-.-.\n"
"..........\n";
const char real_in[] = {
    #include "../inputs/day9.inc"
};

struct Grid {
    char *map;
    vec2 ds;
    
    vec2 *_queue;
    hash_table<vec2, i8> _visited;
    
    Grid(vec2 dims, strview in) : ds(dims) {
        map = arr_init<char>(dims.x * dims.y);
        _queue = arr_init<vec2>(256);
        _visited = hash_table<vec2, i8>::init(1024);
        
        for (i32 i = 0; i < in.len; i++) {
            if (in.ptr[i] == '\n' || in.ptr[i] == NULL) {
                continue;
            }
            arr_push(&map, in.ptr[i]);
        }
    }
    
    void free_grid() {
        _visited.free_hash();
        arr_free(_queue);
        arr_free(map);
    }
    
    bool check_coord(vec2 c) {
        return c.x >= 0 && c.x < ds.x && c.y >= 0 && c.y < ds.y;
    }
    
    char &get(vec2 c) {
        return map[(c.y * ds.x) + c.x];
    }
    
    void _add_visited(vec2 target) {
        if (_visited.get(target) == nullptr) {
            arr_push(&_queue, target);
            _visited.put(target, 1);
        }
    }
    
    bool _can_connect(i32 dir_index, char c) {
        static const char *compares[4] = {
            "|LJ",
            "-7J",
            "|F7",
            "-FL",
        };
        return c == compares[dir_index][0] || c == compares[dir_index][1] || c == compares[dir_index][2];
    }
    
    bool _is_block(i32 dir_index, vec2 pos) {
        static const char *compares[4] = {
            "-F7",
            "|FL",
            "-JL",
            "|7J",
        };
        char &c = get(pos);
        bool blocked_trace =  c == compares[dir_index][0] || c == compares[dir_index][1] || c == compares[dir_index][2];
        return !check_coord(pos) || get(pos) == '#' || blocked_trace;
    }
    
    void eval_traces(vec2 c, i8 *out, i32 &out_len) {
        std::fill(out, out + 4, 0);
        out_len = 0;

        for (i32 i = 0; i < 4; i++) {
            vec2 target = c + DIRS4[i];
            if (!check_coord(target)) {
                continue;
            }
            
            if (_can_connect(i, get(target))) {
                out[i] = 1;
                out_len++;
            }
        }
    }

    void eval_closed(vec2 c, i8 *out, i32 &out_len) {
        std::fill(out, out + 4, 0);
        out_len = 0;

        for (i32 i = 0; i < 4; i++) {
            if(_is_block(i, c + DIRS4[i])) {
                out[i] = 1;
                out_len++;
            }
        }
    }
    
    i32 flood_fill(vec2 from) {
        arr_clear(_queue);
        _visited.clear();
        _add_visited(from);
        i32 current = 0;
        i32 changed = 0;
        
        while(current < arr_size(_queue)) {
            vec2 &c = _queue[current++];
            if (get(c) != '.') {
                continue;
            }
            
            i8 traces[4];
            i32 trace_len = 0;
            eval_traces(c, traces, trace_len);
            if (trace_len == 2) {
                if (traces[0] && traces[2]) {
                    get(c) = '|';
                    changed++;
                    _add_visited(c + vec2::DOWN);
                    _add_visited(c + vec2::UP);
                }
                else if (traces[1] && traces[3]) {
                    get(c) = '-';
                    changed++;
                    _add_visited(c + vec2::RIGHT);
                    _add_visited(c + vec2::LEFT);
                }
                else if (traces[0] && traces[1]) {
                    get(c) = 'F';
                    changed++;
                    _add_visited(c + vec2::DOWN);
                    _add_visited(c + vec2::RIGHT);
                }
                else if (traces[0] && traces[3]) {
                    get(c) = '7';
                    changed++;
                    _add_visited(c + vec2::DOWN);
                    _add_visited(c + vec2::LEFT);
                }
                else if (traces[1] && traces[2]) {
                    get(c) = 'L';
                    changed++;
                    _add_visited(c + vec2::RIGHT);
                    _add_visited(c + vec2::UP);
                }
                else if (traces[2] && traces[3]) {
                    get(c) = 'J';
                    changed++;
                    _add_visited(c + vec2::UP);
                    _add_visited(c + vec2::LEFT);
                }
            }

            i8 closed[4];
            i32 close_len = 0;
            eval_closed(c, closed, close_len);
            if (close_len == 2) {
                if (closed[0] && closed[2]) {
                    get(c) = '-';
                    changed++;
                    _add_visited(c + vec2::LEFT);
                    _add_visited(c + vec2::RIGHT);
                }
                else if (closed[1] && closed[3]) {
                    get(c) = '|';
                    changed++;
                    _add_visited(c + vec2::DOWN);
                    _add_visited(c + vec2::UP);
                }
                else if (closed[0] && closed[1]) {
                    get(c) = 'J';
                    changed++;
                    _add_visited(c + vec2::UP);
                    _add_visited(c + vec2::LEFT);
                }
                else if (closed[0] && closed[3]) {
                    get(c) = 'L';
                    changed++;
                    _add_visited(c + vec2::RIGHT);
                    _add_visited(c + vec2::UP);
                }
                else if (closed[1] && closed[2]) {
                    get(c) = '7';
                    changed++;
                    _add_visited(c + vec2::DOWN);
                    _add_visited(c + vec2::LEFT);
                }
                else if (closed[2] && closed[3]) {
                    get(c) = 'F';
                    changed++;
                    _add_visited(c + vec2::DOWN);
                    _add_visited(c + vec2::RIGHT);
                }
            }
        }
        
        return changed;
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
    else if (tile == '#' || tile == '.') { base = 0; }
    else { assert(false && "Invalid tile sent to calc_print_time(...)!"); }
    
    i64 pos_factor = 1 + (pos.x * 1000) + pos.y;
    return base * pos_factor;
}

i32 solve(strview input, char p1[ANS_SIZE], char p2[ANS_SIZE]) {
    u64 start = time_get_counter();
    
    strview *lines = arr_init<strview>();
    sv_split(input, sv("\n"), &lines);
    vec2 dimensions = { static_cast<i32>(lines[0].len), static_cast<i32>(arr_size(lines)) };
    printf("grid dims: (%i, %i)\n", dimensions.x, dimensions.y);
    Grid g { dimensions, input };

    i32 changed;
    do {
        changed = 0;

        for (i32 y = 0; y < g.ds.y; y++) {
            for (i32 x = 0; x < g.ds.y; x++) {
                vec2 pos = { x , y };

                if (g.get(pos) == '.') {
                    changed += g.flood_fill(pos);
                }
            }
        }
    } while (changed != 0);

    /*
    for (i32 y = 0; y < g.ds.y; y++) {
        for (i32 x = 0; x < g.ds.y; x++) {
            printf("%c", g.get({ x, y }));
        }
        printf("\n");
    }
    */

    i64 sol1 = 0;
    for (i32 y = 0; y < g.ds.y; y++) {
        for (i32 x = 0; x < g.ds.y; x++) {
            vec2 pos = { x , y };
            char c = g.get(pos);
            sol1 += calc_print_time(c, pos);
        }
    }
    
    u64 end = time_get_counter();
    f64 secs = time_elapsed_seconds(start, end);
    printf("\nTime spent: %.3lf ms\n", secs * 1000.0);

    print_res(p1, "%lld", sol1);
    print_res(p2, "%i", 0);

    arr_free(lines);
    return 0;
}
