#include <cstdio>

#include "darray.hpp"
#include "day.hpp"
#include "hasht.hpp"
#include "parse.hpp"
#include "timer.hpp"
#include "types.hpp"

const char test_in[] =
"Room \"T\":\n"
"\n"
"92tt9\n"
"2929t\n"
"TTt2T\n"
"ttt29\n"
"99t9t\n"
"\n"
"##.##\n"
"##..#\n"
"..#..\n"
"#...#\n"
"##.##\n"
"\n"
"\n"
"Room \"t\":\n"
"\n"
"t9tt9\n"
"9t2tt\n"
"t9t9t\n"
"tt22t\n"
"9tt29\n"
"\n"
"##.##\n"
"##..#\n"
"..#..\n"
"#..##\n"
"##.##\n"
"\n"
"\n"
"Room \"9\":\n"
"\n"
"92229\n"
"ttt9t\n"
"t2ttt\n"
"t9t29\n"
"9tt9t\n"
"\n"
"##.##\n"
"###.#\n"
"..#..\n"
"#.###\n"
"##.##\n"
"\n"
"\n"
"Room \"2\":\n"
"\n"
"92299\n"
"222t2\n"
"222t2\n"
"9t222\n"
"29229\n"
"\n"
"##.##\n"
"#..##\n"
"..#..\n"
"##..#\n"
"##.##\n";
const char real_in[] = {
    #include "../inputs/day12.inc"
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
};

struct Room {
    char name;
    Grid recursive;
    Grid mundane;
};

i32 solve(strview input, char p1[ANS_SIZE], char p2[ANS_SIZE]) {
    u64 start = time_get_counter();
    
    Room *rooms = arr_init<Room>();
    hash_table<char, i64> room_lut = hash_table<char, i64>::init();

    strview *rooms_in = arr_init<strview>();
    strview *grid_lines = arr_init<strview>();
    sv_split(input, sv("\n\n"), &rooms_in);
    for (i32 i = 0; i < arr_size(rooms_in); i += 3) {
        strview title = sv_trim(rooms_in[i + 0]);
        strview rec_mode = sv_trim(rooms_in[i + 1]);
        strview mun_mode = sv_trim(rooms_in[i + 2]);
        //printf("'" SV_FMT "'\n", SV_ARG(title));
        //printf("'" SV_FMT "'\n", SV_ARG(rec_mode));
        //printf("'" SV_FMT "'\n", SV_ARG(mun_mode));
        //printf("---\n");
        
        arr_clear(grid_lines);
        sv_split(rec_mode, sv("\n"), &grid_lines);
        vec2 dims = { (i32)grid_lines[0].len, (i32)arr_size(grid_lines) };

        Room r { title.ptr[6], { dims, rec_mode }, {dims, mun_mode }};
        room_lut.put(r.name, arr_size(rooms));
        arr_push(&rooms, r);
    }
    arr_free(grid_lines);
    arr_free(rooms_in);
    
    for (i32 i = 0; i < arr_size(rooms); i++) {
        printf("ROOM w/ name = %c\n", rooms[i].name);
    }
    
    Room &main = rooms[*room_lut.get('T')];
    for (i32 y = 0; y < main.recursive.ds.y; y++) {
        for (i32 x = 0; x < main.recursive.ds.x; x++) {
            vec2 pos = { x, y };
            printf("%c", main.recursive.get(pos));
        }
        printf("\n");
    }
    printf("---\n\n");
    for (i32 y = 0; y < main.mundane.ds.y; y++) {
        for (i32 x = 0; x < main.mundane.ds.x; x++) {
            vec2 pos = { x, y };
            printf("%c", main.mundane.get(pos));
        }
        printf("\n");
    }

    u64 end = time_get_counter();
    f64 secs = time_elapsed_seconds(start, end);
    printf("\nTime spent: %.3lf ms\n", secs * 1000.0);

    arr_free(rooms);
    print_res(p1, "%i", 0);
    print_res(p2, "%i", 0);
    return 0;
}
