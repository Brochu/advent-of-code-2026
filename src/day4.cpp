#include <algorithm>
#include <cstdio>
#include <cstring>

#include "darray.hpp"
#include "day.hpp"
#include "hasht.hpp"
#include "parse.hpp"
#include "timer.hpp"
#include "types.hpp"

#ifdef TEST
const char *in =
"rgbrgbrgbr\n"
"?rv\n"
"o??v???y\n"
"??bg?v??\n"
"??b?????\n"
"???\n";
#else
const char in[] = {
    #include "../inputs/day4.inc"
};
#endif
strview input { in, strlen(in) };

struct state {
    strview barcode;
    char printed[64];
    i64 count;
};

inline i64 hash(state s) {
    i64 temp = hash_combine(hash(s.barcode), hash(sv(s.printed)));
    return hash_combine(temp, s.count);
}

inline bool key_eq(state a, state b) {
    return key_eq(a.barcode, b.barcode) && key_eq(a.printed, b.printed);
}

bool can_print(state s) {
    for (i32 i = 0; i < s.barcode.len; i++) {
        char b = s.barcode.ptr[i];
        char p = s.printed[i % s.count];
        if (b != '?' && b != p) {
            return false;
        }
    }
    return true;
}

hash_table<state, i64> cache;

i64 dfs(state current) {
    i64 *cached = cache.get(current);
    if (cached != nullptr) {
        return *cached;
    }
    
    i64 res = INT_MAX;
    char letter = current.barcode.ptr[current.count];
    if (letter == '?') {
        constexpr char const *ORDER = "roygbv";
        constexpr u64 LEN = 6;
        
        for (i32 i = 0; i < LEN; i++) {
            char next = ORDER[i];
            current.printed[current.count] = next;
            current.count++;
            if (can_print(current)) {
                res = std::min(res, current.count);
            }
            else {
                res = std::min(res, dfs(current));
            }
            current.count--;
        }
    }
    else {
        current.printed[current.count] = letter;
        current.count++;
        if (can_print(current)) {
            res = std::min(res, current.count);
        }
        else {
            res = std::min(res, dfs(current));
        }
    }
    
    cache.put(current, res);
    return res;
}

i32 solve(char p1[ANS_SIZE], char p2[ANS_SIZE]) {
    u64 start = time_get_counter();
    
    cache = hash_table<state, i64>::init(65535);
    strview *barcodes = arr_init<strview>();
    sv_split(input, sv("\n"), &barcodes);
    
    i64 sol1 = 0;
    for (i32 i = 0; i < arr_size(barcodes); i++) {
    //for (i32 i = 2; i < 3; i++) {
        //printf("Checking " SV_FMT "...\n", SV_ARG(barcodes[i]));
        state start {};
        start.barcode = barcodes[i];
        start.count = 0;

        i64 out = dfs(start);
        //printf(" -> out = %lld\n", out);
        sol1 += out;
    }
    
    arr_free(barcodes);
    cache.free_hash();

    u64 end = time_get_counter();
    f64 secs = time_elapsed_seconds(start, end);
    printf("\nTime spent: %.3lf ms\n", secs * 1000.0);

    print_res(p1, "%lld", sol1);
    print_res(p2, "%lld", 0LL);
    return 0;
}
