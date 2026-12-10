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

    char *expanded = arr_init<char>(pass_start + pass_len);
    arr_header(expanded)->size = seed.len;
    memcpy(expanded, seed.ptr, seed.len);
    
    i32 step = 1;
    strview view = { expanded, 0 };
    while (arr_size(expanded) < pass_start + pass_len) {
        view.len = arr_size(expanded);
        //printf("[%i] Start -> " SV_FMT "\n", step, SV_ARG(view));

        strview part = sv_substr(view, step - 1, step);
        //printf("[%i] Section -> " SV_FMT "\n", step, SV_ARG(part));
        
        for (i32 i = part.len - 1; i >= 0; i--) {
            arr_push(&expanded, part.ptr[i]);
        }
        step++;
    }
    
    strview password1 = { expanded + pass_start-1, static_cast<u64>(pass_len) };
    
    arr_free(expanded);
    u64 end = time_get_counter();
    f64 secs = time_elapsed_seconds(start, end);
    printf("\nTime spent: %.3lf ms\n", secs * 1000.0);

    print_res(p1, SV_FMT, SV_ARG(password1));
    print_res(p2, SV_FMT, SV_ARG(password1));
    return 0;
}
