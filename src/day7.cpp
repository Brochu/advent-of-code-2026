#include <algorithm>
#include <cstdio>
#include <cassert>
#include <cmath>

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

constexpr double EPS = 1e-9;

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

// rows = one per equation (input line)
// cols = one per label, plus 2 right-hand-side columns: x at col var_count, y at col var_count + 1
struct Matrix {
    double *vals;
    i32 rows = 0;
    i32 cols = 0;
    i32 var_count = 0;
    
    static Matrix mat_init(i32 eq_count, i32 var_count) {
        Matrix m;
        m.rows = eq_count;
        m.cols = var_count + 2;
        m.var_count = var_count;

        u64 size = static_cast<u64>(m.rows) * m.cols;
        m.vals = arr_init<double>(size);
        std::fill(m.vals, m.vals + size, 0.0);
        return m;
    }
    
    void mat_free() {
        arr_free(this->vals);
    }
    
    double &get(i32 r, i32 c) {
        assert(r >= 0 && r < rows && "r outside of matrix row count");
        assert(c >= 0 && c < cols && "c outside of matrix column count");
        return vals[(r * cols) + c];
    }
};
void gauss_jordan_elim(Matrix &m, i32 **row_pivots) {
    i32 *out_pivots = *row_pivots;
    // Array is already init'ed to the right size & with -1's
    
    i32 r = 0;
    // Only label columns can hold a pivot, never the two right-hand-side columns
    for (i32 c = 0; c < m.var_count && r < m.rows; c++) {
        i32 best = r;
        for (i32 i = r + 1; i < m.rows; i++) {
            if (std::fabs(m.get(i, c)) > std::fabs(m.get(best, c))) {
                best = i;
            } 
        }
        
        if (std::fabs(m.get(best, c)) < EPS) {
            continue;
        }
        
        // Swaps and row operations cover every column, right-hand sides included
        for (i32 j = 0; j < m.cols; j++) {
            std::swap(m.get(r, j), m.get(best,j));
        }
        double p = m.get(r, c);
        for (i32 j = c; j < m.cols; j++) {
            m.get(r, j) /= p;
        }
        
        for (i32 i = 0; i < m.rows; i++) {
            if (i == r) { continue; }
            double f = m.get(i, c);
            if (std::fabs(f) < EPS) { continue; }
            for (i32 j = c; j < m.cols; j++) {
                m.get(i, j) -= f * m.get(r, j);
            }
        }
        out_pivots[c] = r++;
    }
}

i32 solve(strview input, char p1[ANS_SIZE], char p2[ANS_SIZE]) {
    u64 start = time_get_counter();

    strview *lines = arr_init<strview>();
    sv_split(input, sv("\n"), &lines);
    hash_table<strview, Location> location_lut = hash_table<strview, Location>::init(2 * arr_size(lines));
    hash_table<strview, i32> label_lut = hash_table<strview, i32>::init(2 * arr_size(lines));
    i32 label_count = 0;
    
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
        
        if (!label_lut.get(loc->name)) {
            label_lut.put(loc->name, label_count++);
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

            if (!label_lut.get(d.from)) {
                label_lut.put(d.from, label_count++);
            }
        }
        strview between = sv_find(lines[i], sv("between"));
        if (between.ptr) {
            d.type = loc_type::HALF;
            
            strview rest;
            rest.ptr = lines[i].ptr + (between.ptr - lines[i].ptr) + 8;
            rest.len = lines[i].len - (between.ptr - lines[i].ptr) - 8;
            sv_split_once(rest, sv(" and "), &d.from, &d.to);

            if (!label_lut.get(d.from)) {
                label_lut.put(d.from, label_count++);
            }
            if (!label_lut.get(d.to)) {
                label_lut.put(d.to, label_count++);
            }
        }
        
        assert(loc->defs_count < 8);
        loc->defs[loc->defs_count++] = d;
    }
    
    printf("Found %i unique labels, we have %lld lines\n", label_count, arr_size(lines));
    // One row per definition (= per input line), one column per label, plus x/y right-hand sides
    Matrix m = Matrix::mat_init(static_cast<i32>(arr_size(lines)), label_count);
    i32 row = 0;
    for (i32 i = 0; i < location_lut.cap; i++) {
        if (!location_lut.used[i]) {
            continue;
        }

        Location &l = location_lut.values[i];
        i32 name_col = *label_lut.get(l.name);
        for (i32 j = 0; j < l.defs_count; j++) {
            Definition &d = l.defs[j];

            if (d.type == loc_type::ABS) {
                // Z = (dx, dy)
                m.get(row, name_col) += 1.0;
                m.get(row, label_count + 0) = d.x;
                m.get(row, label_count + 1) = d.y;
            }
            else if (d.type == loc_type::REL) {
                // Z - FROM = (dx, dy)
                m.get(row, name_col) += 1.0;
                m.get(row, *label_lut.get(d.from)) -= 1.0;
                m.get(row, label_count + 0) = d.x;
                m.get(row, label_count + 1) = d.y;
            }
            else if (d.type == loc_type::HALF) {
                // 2Z - FROM - TO = (0, 0)
                m.get(row, name_col) += 2.0;
                m.get(row, *label_lut.get(d.from)) -= 1.0;
                m.get(row, *label_lut.get(d.to)) -= 1.0;
                m.get(row, label_count + 0) = 0.0;
                m.get(row, label_count + 1) = 0.0;
            }
            row++;
        }
    }
    assert(row <= m.rows);
    
    i32 *row_pivots = arr_init<i32>(label_count);
    arr_header(row_pivots)->size = arr_cap(row_pivots);
    std::fill(row_pivots, row_pivots + arr_size(row_pivots), -1);
    gauss_jordan_elim(m, &row_pivots);
    
    i32 *shovel_idx = label_lut.get(sv("SHOVEL"));
    assert(shovel_idx);
    i32 shovel_row = row_pivots[*shovel_idx];
    i32 shovel_x = std::llround(m.get(shovel_row, label_count + 0));
    i32 shovel_y = std::llround(m.get(shovel_row, label_count + 1));

    i32 *x_idx = label_lut.get(sv("X"));
    assert(x_idx);
    i32 x_row = row_pivots[*x_idx];
    i32 x_x = std::llround(m.get(x_row, label_count + 0));
    i32 x_y = std::llround(m.get(x_row, label_count + 1));
    
    u64 end = time_get_counter();
    f64 secs = time_elapsed_seconds(start, end);
    printf("\nTime spent: %.3lf ms\n", secs * 1000.0);
    
    arr_free(row_pivots);
    m.mat_free();
    label_lut.free_hash();
    location_lut.free_hash();
    arr_free(lines);

    print_res(p1, "%i,%i", shovel_x, shovel_y);
    print_res(p2, "%i,%i", x_x, x_y);
    return 0;
}
