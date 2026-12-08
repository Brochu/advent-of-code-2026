#include <cstdio>
#include <cassert>

#include "darray.hpp"
#include "day.hpp"
#include "hasht.hpp"
#include "parse.hpp"
#include "timer.hpp"
#include "types.hpp"

const char test_in[] =
"A is at 100,200\n"
"K is +4,+6 from B\n"
"R is between P and Q\n"
"M is +1,+1 from N\n"
"B is +10,-20 from A\n"
"G is +0,-0 from H\n"
"SHOVEL is between K and M\n"
"N is -1,-1 from M\n"
"W is +7,+3 from B\n"
"X is between P and Q\n"
"M is at 50,60\n"
"R is -21,-4 from W\n"
"K is between Z1 and Z2\n";
const char real_in[] = {
    #include "../inputs/day7.inc"
};

enum class loc_type : u8 {
    ABS,
    REL,
    HALF
};
enum class loc_state : u8 {
    UNKNOWN,
    IN_PROGRESS,
    RESOLVED
};

struct Definition {
    strview from;
    strview to;
    i32 x, y;

    loc_type type;
};

struct Location {
    Definition defs[8];
    i32 defs_count;

    strview name;
    i32 res_x, res_y;
    loc_state state;
};
void print_location(const Location &l) {
    if (l.state == loc_state::RESOLVED) {
        printf("LOCATION: " SV_FMT " : (%i, %i)\n", SV_ARG(l.name), l.res_x, l.res_y);
    } else {
        printf("LOCATION: " SV_FMT " : (X, X)\n", SV_ARG(l.name));
    }

    for (i32 i = 0; i < l.defs_count; i++) {
        if (l.defs[i].type == loc_type::REL) {
            printf("[REL] -> " SV_FMT " + (%i, %i)\n", SV_ARG(l.defs[i].from), l.defs[i].x, l.defs[i].y);
        }
        else if (l.defs[i].type == loc_type::HALF) {
            printf("[HALF] -> " SV_FMT " / " SV_FMT "\n", SV_ARG(l.defs[i].from), SV_ARG(l.defs[i].to));
        }
    }
}

bool resolve_location(hash_table<strview, Location> &lut, Location *s) {
    if (s->state == loc_state::RESOLVED) {
        return true;
    }
    if (s->state == loc_state::IN_PROGRESS) {
        return false;
    }
    
    for (i32 i = 0; i < s->defs_count; i++) {
        if (s->defs[i].type == loc_type::REL) {
            Location *from = lut.get(s->defs[i].from);
            if (from == nullptr) {
                printf("[ERR] Could not find " SV_FMT " in lut\n", SV_ARG(s->defs[i].from));
                continue;
            }

            s->state = loc_state::IN_PROGRESS;
            if (resolve_location(lut, from)) {
                s->res_x = from->res_x + s->defs[i].x;
                s->res_y = from->res_y + s->defs[i].y;
                s->state = loc_state::RESOLVED;
                return true;
            }
        }
        else if (s->defs[i].type == loc_type::HALF) {
            Location *from = lut.get(s->defs[i].from);
            if (from == nullptr) {
                printf("[ERR] Could not find " SV_FMT " in lut\n", SV_ARG(s->defs[i].from));
                continue;
            }
            Location *to = lut.get(s->defs[i].to);
            if (to == nullptr) {
                printf("[ERR] Could not find " SV_FMT " in lut\n", SV_ARG(s->defs[i].to));
                continue;
            }
            
            s->state = loc_state::IN_PROGRESS;
            bool from_ok = resolve_location(lut, from);
            bool to_ok = resolve_location(lut, to);
            
            if (from_ok && to_ok) {
                s->res_x = (from->res_x + to->res_x) / 2;
                s->res_y = (from->res_y + to->res_y) / 2;
                s->state = loc_state::RESOLVED;
                return true;
            }
        }
    }
    
    s->state = loc_state::UNKNOWN;
    return false; // No way to resolve this location
}

i32 solve(strview input, char p1[ANS_SIZE], char p2[ANS_SIZE]) {
    u64 start = time_get_counter();

    strview *lines = arr_init<strview>();
    sv_split(input, sv("\n"), &lines);
    hash_table<strview, Location> location_lut = hash_table<strview, Location>::init(2 * arr_size(lines));
    
    for (i32 i = 0; i < arr_size(lines); i++) {
        strview name;
        strview space = sv_find(lines[i], sv(" "));
        name= lines[i];
        name.len = space.ptr - name.ptr;
        
        Location *loc = location_lut.get(name);
        if (loc == nullptr) {
            location_lut.put(name, {});
            loc = location_lut.get(name);
            loc->name = name;
        }
        
        Definition d {};
        strview at = sv_find(lines[i], sv("at"));
        if (at.ptr) {
            d.type = loc_type::ABS;
            i64 x, y;
            sv_next_int(&lines[i], &x);
            sv_next_int(&lines[i], &y);
            d.x = static_cast<i32>(x);
            d.y = static_cast<i32>(y);

            loc->state = loc_state::RESOLVED;
            loc->res_x = d.x;
            loc->res_y = d.y;
        }
        strview from = sv_find(lines[i], sv("from"));
        if (from.ptr) {
            d.type = loc_type::REL;

            i64 x, y;
            sv_next_int(&lines[i], &x);
            sv_next_int(&lines[i], &y);
            d.x = static_cast<i32>(x);
            d.y = static_cast<i32>(y);
            d.from.ptr = lines[i].ptr + 6;
            d.from.len = lines[i].len - 6;
        }
        strview between = sv_find(lines[i], sv("between"));
        if (between.ptr) {
            d.type = loc_type::HALF;
            
            strview rest;
            rest.ptr = lines[i].ptr + (between.ptr - lines[i].ptr) + 8;
            rest.len = lines[i].len - (between.ptr - lines[i].ptr) - 8;
            sv_split_once(rest, sv(" and "), &d.from, &d.to);
        }
        
        assert(loc->defs_count < 8);
        loc->defs[loc->defs_count++] = d;
    }
    
    for (i32 i = 0; i < location_lut.cap; i++) {
        if (location_lut.used[i]) {
            print_location(location_lut.values[i]);
        }
    }
    
    printf(" --- \n");
    Location *shovel = location_lut.get(sv("SHOVEL"));
    assert(shovel);
    print_location(*shovel);
    if (resolve_location(location_lut, shovel)) {
        printf("Resolved SHOVEL!\n");
    }

    printf(" --- \n");
    Location *X = location_lut.get(sv("X"));
    assert(X);
    print_location(*X);
    if (!resolve_location(location_lut, X)) {
        printf("Missed X!\n");
    }
    printf(" --- \n");
    Location *rqv = location_lut.get(sv("RQV"));
    assert(rqv);
    print_location(*rqv);
    if (!resolve_location(location_lut, rqv)) {
        printf("Missed rqv\n");
    }
    printf(" --- \n");
    Location *QMRS = location_lut.get(sv("QMRS"));
    assert(QMRS);
    print_location(*QMRS);
    if (!resolve_location(location_lut, QMRS)) {
        printf("Missed rqv\n");
    }
    /*
        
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
