#include <stdio.h>

#include "darray.hpp"
#include "hasht.hpp"
#include "heap.hpp"
#include "day.hpp"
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

struct heap_entry {
    int value;
    int count;
    
    bool operator<(const heap_entry &other);
};

bool heap_entry::operator<(const heap_entry &other) {
    return this->count < other.count;
}

i32 solve(char p1[ANS_SIZE], char p2[ANS_SIZE]) {
    u64 start = time_get_counter();
    
    hash_table<int, int> counts = hash_table<int, int>::init(64);
    strview *list = arr_init<strview>();
    sv_split(input, sv("\n"), &list);
    
    for (int i = 0; i < arr_size(list); i++) {
        int value = atoi(list[i].ptr); // This ONLY works because the input is one int per line, should have a way to copy a string out of a view for c-style calls

        int count = 1;
        if (counts.has(value)) {
            count = *counts.get(value);
        }
        counts.put(value, ++count);
    }
    
    heap_entry *h1 = arr_init<heap_entry>();
    heap_entry *h2 = arr_init<heap_entry>();
    for (int i = 0; i < counts.cap; i++) {
        if (counts.used[i]) {
            int value = counts.keys[i];
            int count = counts.values[i];
            heap_push(&h1, { value, -1 * count });
            heap_push(&h2, { value, count });
        }
    }
    
    heap_entry f1 = heap_pop(h1);
    heap_entry s1 = heap_pop(h1);
    heap_entry t1 = heap_pop(h1);

    heap_entry f2 = heap_pop(h2);
    heap_entry s2 = heap_pop(h2);
    heap_entry t2 = heap_pop(h2);
    
    u64 end = time_get_counter();
    f64 secs = time_elapsed_seconds(start, end);
    printf("Time spent: %.3lf ms\n", secs * 1000.0);

    print_res(p1, "%i", f1.value * s1.value * t1.value);
    print_res(p2, "%i", f2.value * s2.value * t2.value);
    return 0;
}