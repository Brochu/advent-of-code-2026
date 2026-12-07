#include <cstdio>
#include <cassert>

#include "darray.hpp"
#include "day.hpp"
#include "hasht.hpp"
#include "parse.hpp"
#include "timer.hpp"
#include "types.hpp"

const char test_in[] =
"A is at 10606,13707\n"
"B is +17,-161 from A\n"
"C is -91,+60 from D\n"
"E is at 10379,13888\n"
"G is +0,-0 from H\n"
"SHOVEL is between F and C\n"
"F is at 9960,13817\n"
"D is between E and B\n";
const char real_in[] = {
    #include "../inputs/day7.inc"
};

enum class loc_type : u8 {
    ABS,
    REL,
    HALF
};

struct Location {
    strview name;
    strview from;
    strview to;
    i32 x, y;
    i32 res_x, res_y;
    bool is_resolved;

    loc_type type;
    
};
void print_location(const Location &l) {
    printf("LOCATION: " SV_FMT " ", SV_ARG(l.name), l.type);
    if (l.type == loc_type::ABS) {
        printf("[ABS] ");
        printf(" -> (%i, %i)\n", l.res_x, l.res_y);
    }
    else if (l.type == loc_type::REL) {
        printf("[REL] ");
        if (l.is_resolved) {
            printf(" -> (%i, %i)\n", l.res_x, l.res_y);
        } else {
            printf(" -> " SV_FMT " + (%i, %i)\n", SV_ARG(l.from), l.x, l.y);
        }
    }
    else if (l.type == loc_type::HALF) {
        printf("[HALF] ");
        if (l.is_resolved) {
            printf(" -> (%i, %i)\n", l.res_x, l.res_y);
        } else {
            printf(" -> " SV_FMT " / " SV_FMT "\n", SV_ARG(l.from), SV_ARG(l.to));
        }
    }
}

void resolve_location(hash_table<strview, Location> &lut, Location *s) {
    if (s->is_resolved) {
        return;
    }
    
    if (s->type == loc_type::REL) {
        Location *from = lut.get(s->from);
        assert(from && "[REL] Could not find valid FROM in lut");

        resolve_location(lut, from);
        s->res_x = from->res_x + s->x;
        s->res_y = from->res_y + s->y;
        s->is_resolved = true;
    }
    else if (s->type == loc_type::HALF) {
        printf("FETCHING from and to : " SV_FMT ", " SV_FMT"\n", SV_ARG(s->from), SV_ARG(s->to));
        Location *from = lut.get(s->from);
        Location *to = lut.get(s->to);
        assert(from && "[HALF] Could not find valid FROM in lut");
        assert(to && "[HALF] Could not find valid TO in lut");
        
        resolve_location(lut, from);
        resolve_location(lut, to);
        
        s->res_x = (from->res_x + to->res_x) / 2;
        s->res_y = (from->res_y + to->res_y) / 2;
        s->is_resolved = true;
    }

}

i32 solve(strview input, char p1[ANS_SIZE], char p2[ANS_SIZE]) {
    u64 start = time_get_counter();

    strview *lines = arr_init<strview>();
    sv_split(input, sv("\n"), &lines);
    hash_table<strview, Location> location_lut = hash_table<strview, Location>::init(2 * arr_size(lines));
    
    for (i32 i = 0; i < arr_size(lines); i++) {
        Location l = {};

        strview space = sv_find(lines[i], sv(" "));
        l.name = lines[i];
        l.name.len = space.ptr - l.name.ptr;
        
        strview at = sv_find(lines[i], sv("at"));
        if (at.ptr) {
            l.type = loc_type::ABS;
            l.is_resolved = true;

            i64 x, y;
            sv_next_int(&lines[i], &x);
            sv_next_int(&lines[i], &y);
            l.res_x = static_cast<i32>(x);
            l.res_y = static_cast<i32>(y);
        }
        strview from = sv_find(lines[i], sv("from"));
        if (from.ptr) {
            l.type = loc_type::REL;
            l.is_resolved = false;

            i64 x, y;
            sv_next_int(&lines[i], &x);
            sv_next_int(&lines[i], &y);
            l.x = static_cast<i32>(x);
            l.y = static_cast<i32>(y);
            l.from.ptr = lines[i].ptr + 6;
            l.from.len = lines[i].len - 6;

        }
        strview between = sv_find(lines[i], sv("between"));
        if (between.ptr) {
            l.type = loc_type::HALF;
            l.is_resolved = false;
            
            strview rest;
            rest.ptr = lines[i].ptr + (between.ptr - lines[i].ptr) + 8;
            rest.len = lines[i].len - (between.ptr - lines[i].ptr) - 8;
            sv_split_once(rest, sv(" and "), &l.from, &l.to);
        }
        
        location_lut.put(l.name, l);
    }
    
    Location *shovel = location_lut.get(sv("SHOVEL"));
    assert(shovel);
    print_location(*shovel);
    resolve_location(location_lut, shovel);
        
    if (shovel->is_resolved) {
        printf("SUCCESS POG\n");
        printf("(%i, %i)\n", shovel->res_x, shovel->res_y);
    }
    else {
        printf("WOMP WOMP SADGE\n");
    }

    Location source_X;
    source_X.res_x = -1;
    source_X.res_y = -1;
    Location *X = &source_X;
    /*
    Location *X = location_lut.get(sv("X"));
    assert(X);
    print_location(*X);
    resolve_location(location_lut, X);
        
    if (X->is_resolved) {
        printf("SUCCESS POG\n");
        printf("(%i, %i)\n", X->res_x, X->res_y);
    }
    else {
        printf("WOMP WOMP SADGE\n");
    }
    */
    
    u64 end = time_get_counter();
    f64 secs = time_elapsed_seconds(start, end);
    printf("\nTime spent: %.3lf ms\n", secs * 1000.0);

    print_res(p1, "%i,%i", shovel->res_x, shovel->res_y);
    print_res(p2, "%i,%i", X->res_x, X->res_y);
    return 0;
}
