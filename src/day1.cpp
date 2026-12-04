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
const char *in = "57\n57\n55\n57\n76\n78\n57\n45\n43\n78\n43\n76\n43\n78\n57\n45\n57\n76\n43\n43\n76\n";
#else
const char in[] = {
    #include "../inputs/day1.inc"
};
#endif
strview input { in, strlen(in) };

struct entry {
    i32 value;
    i32 count;
    
    bool operator<(const entry &other) const;
};

bool entry::operator<(const entry &other) const{
    return this->count < other.count;
}

i32 solve(char p1[ANS_SIZE], char p2[ANS_SIZE]) {
    u64 start = time_get_counter();
    
    hash_table<i64, u64> mapping = hash_table<i64, u64>::init(64);
    entry *entries = arr_init<entry>();
    i64 value = 0;
    while(sv_next_int(&input, &value)) {
        u64 *pos = mapping.get(value);
        if (pos) {
            entries[*pos].count++;
        } else {
            mapping.put(value, arr_size(entries));
            arr_push(&entries, { (i32)value, 1 });
        }
    }
    
    std::sort(entries, entries + arr_size(entries));
    entry part1[3];
    entry part2[3];
    for (int i = 0; i < 3; i++) {
        part1[i] = entries[arr_size(entries) - i - 1];
        part2[i] = entries[i];
    }
    
    u64 end = time_get_counter();
    f64 secs = time_elapsed_seconds(start, end);
    printf("Time spent: %.3lf ms\n", secs * 1000.0);

    print_res(p1, "%i", part1[0].value * part1[1].value * part1[2].value);
    print_res(p2, "%i", part2[0].value * part2[1].value * part2[2].value);
    return 0;
}