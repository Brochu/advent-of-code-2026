#include <algorithm>
#include <cassert>
#include <cstdio>
#include <cstring>

#include "day.hpp"
#include "math.hpp"
#include "parse.hpp"
#include "timer.hpp"
#include "types.hpp"

#ifdef TEST
const char *in = "roygbvroygbvroygbv\n";
#else
const char in[] = {
    #include "../inputs/day2.inc"
};
#endif
strview input { in, strlen(in) };

// red (r), orange (o), yellow (y), green (g), blue (b), and violet (v)
constexpr char const *PAT_ORDER = "roygbv";
constexpr i32 PAT_LEN = 6;

i32 solve(char p1[ANS_SIZE], char p2[ANS_SIZE]) {
    u64 start = time_get_counter();
    
    i32 offsets[256];
    std::fill(offsets, offsets+256, -1);
    for (i32 i = 0; i < PAT_LEN; i++) {
        offsets[PAT_ORDER[i]] = i;
    }
    
    i32 counts[PAT_LEN];
    std::fill(counts, counts+PAT_LEN, 0);

    i32 turns = 0;
    i32 pos = 0;
    for (i32 i = 0; i < input.len - 1; i++) {
        i32 move = offsets[(u8)input.ptr[i]];
        assert(move >= 0);

        if (move <= pos) {
            turns++;
        }
        pos = move;
        counts[move]++;
    }
    
    i32 solution1 = (turns * PAT_LEN) + pos;
    i32 solution2 = counts[offsets['r']] * PAT_LEN;
    pos = 0;
    
    for (i32 i = PAT_LEN - 1; i > 0; i--) {
        if (counts[i] <= 0) {
            continue;
        }
        
        solution2 += mod_floor(i - pos, PAT_LEN);
        solution2 += (counts[i] - 1) * PAT_LEN;
        pos = i;
    }
    
    u64 end = time_get_counter();
    f64 secs = time_elapsed_seconds(start, end);
    printf("Time spent: %.3lf ms\n", secs * 1000.0);

    print_res(p1, "%i", solution1);
    print_res(p2, "%i", solution2);
    return 0;
}