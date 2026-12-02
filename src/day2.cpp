#include <algorithm>
#include <stdio.h>

#include "darray.hpp"
#include "hasht.hpp"
#include "day.hpp"
#include "parse.hpp"
#include "timer.hpp"
#include "types.hpp"

#ifdef TEST
//const char *in = "obbvb\n";
//const char *in = "roygbv\n";
//const char *in = "vbgyor\n";
//const char *in = "vvvvvv\n";
//const char *in = "rybryb\n";
//const char *in = "vrvbvg\n";
//const char *in = "groovyyoyo\n";
const char *in = "roygbvroygbvroygbv\n";
#else
const char in[] = {
    #include "../inputs/day2.inc"
};
#endif
strview input { in, strlen(in) };

// red (r), orange (o), yellow (y), green (g), blue (b), and violet (v)
constexpr i32 PAT_LEN = 6;
constexpr char const *PAT_ORDER = "ROYGBV";

constexpr char R = 'r' - 'a';
constexpr char O = 'o' - 'a';
constexpr char Y = 'y' - 'a';
constexpr char G = 'g' - 'a';
constexpr char B = 'b' - 'a';
constexpr char V = 'v' - 'a';

i32 solve(char p1[ANS_SIZE], char p2[ANS_SIZE]) {
    u64 start = time_get_counter();
    
    i32 offsets[26];
    offsets[R] = 0;
    offsets[O] = 1;
    offsets[Y] = 2;
    offsets[G] = 3;
    offsets[B] = 4;
    offsets[V] = 5;
    
    i32 counts[PAT_LEN];
    memset(counts, 0, sizeof(i32) * PAT_LEN);

    i32 turns = 0;
    i32 pos = 0;
    for (i32 i = 0; i < input.len - 1; i++) {
        i32 move = offsets[input.ptr[i] - 'a'];
        if (move <= pos) {
            turns++;
        }
        pos = move;

        counts[move]++;
    }
    
    i32 solution1 = (turns * PAT_LEN) + pos;
    i32 solution2 = counts[offsets[R]] * PAT_LEN;
    pos = 0;
    
    for (i32 i = PAT_LEN - 1; i > 0; i--) {
        if (counts[i] <= 0) {
            continue;
        }
        
        i32 first = pos != 0 ? (PAT_LEN - pos) + i : i; // WTF
        i32 second = (counts[i] - 1) * PAT_LEN;
        #if 0
        printf("adding for %i count %i from pos = %i\n", i, counts[i], pos);
        printf("first = %i; second = %i\n", first, second);
        #endif

        solution2 += first;
        solution2 += second;
        pos = i;
    }
    
    u64 end = time_get_counter();
    f64 secs = time_elapsed_seconds(start, end);
    printf("Time spent: %.3lf ms\n", secs * 1000.0);

    print_res(p1, "%i", solution1);
    print_res(p2, "%i", solution2);
    return 0;
}