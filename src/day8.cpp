#include <cstdio>

#include "darray.hpp"
#include "day.hpp"
#include "parse.hpp"
#include "timer.hpp"
#include "types.hpp"

const char test_in[] =
"Seed: abcde\n"
"Password start: 60\n"
"Password length: 8\n";
const char real_in[] = {
    #include "../inputs/day8.inc"
};

void get_password(strview seed, i64 start, i64 len, char **out_pass) {
    char *password = *out_pass;

    i64 steps = 0;
    while (seed.len + (steps * (steps + 1) / 2) < start + len) {
        steps++;
    }
    printf("# of steps = %lld\n", steps);

    char *read_from = arr_init<char>(steps * 2);
    arr_header(read_from)->size = seed.len;
    memcpy(read_from, seed.ptr, seed.len);
    
    i64 fill_size = seed.len;
    i64 i = 0;
    while (fill_size < steps * 2) {
        for (i64 j = i + i; j >= i; j--) {
            arr_push(&read_from, read_from[j]);
            
            fill_size++;
        }
        i++;
    }
    
    // Skip to correct step
    fill_size = seed.len;
    i64 N = 0;
    while (fill_size + N < start) {
        fill_size = fill_size + N;
        N++;
    }
    printf("At step no. %lld; fill_size = %lld\n", N, fill_size);
    
    i64 k = start - (fill_size + 1);
    for (i64 i = 0; i < len; i++) {
        i64 idx =  2*N - 2 - k;
        printf("i %lld | N %lld | k %lld | index %lld | letter %c\n", i, N, k, idx, read_from[idx]);
        password[i] = read_from[idx];
        k++;

        if (k == N) {
            fill_size += N;
            N++;
            k = 0;
        }
    }
    
    arr_free(read_from);
}

i32 solve(strview input, char p1[ANS_SIZE], char p2[ANS_SIZE]) {
    u64 start = time_get_counter();
    
    strview seed_line, rest, seed;
    sv_split_once(input, sv("\n"), &seed_line, &rest);
    sv_split_once(seed_line, sv(": "), nullptr, &seed);

    strview pass_start_line, pass_len_line;
    i64 pass_start = 0;
    i64 pass_len = 0;
    sv_split_once(rest, sv("\n"), &pass_start_line, &pass_len_line);
    sv_next_int(&pass_start_line, &pass_start);
    sv_next_int(&pass_len_line, &pass_len);
    printf("seed = '" SV_FMT "'; start = %lld; len = %lld\n", SV_ARG(seed), pass_start, pass_len);
    
    char *pass1 = arr_init<char>(pass_len);
    arr_header(pass1)->size = arr_cap(pass1);
    arr_push(&pass1, NULL);
    get_password(seed, pass_start, pass_len, &pass1);

    char *pass2 = arr_init<char>(pass_len);
    arr_header(pass2)->size = arr_cap(pass2);
    arr_push(&pass2, NULL);
    get_password(seed, pass_start + 100000000000000, pass_len, &pass2);
    
    u64 end = time_get_counter();
    f64 secs = time_elapsed_seconds(start, end);
    printf("\nTime spent: %.3lf ms\n", secs * 1000.0);

    print_res(p1, "%s", pass1);
    print_res(p2, "%s", pass2);

    arr_free(pass2);
    arr_free(pass1);
    return 0;
}
