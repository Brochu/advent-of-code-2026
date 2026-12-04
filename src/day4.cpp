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
/*
"rgbrgbrgbr\n"
"?rv\n"
"o??v???y\n"
"??bg?v??\n"
"??b?????\n"
"???\n";
*/
"rro??\n"
"?g\n"
"?g???\n"
"??r?????\n"
"??g?\n"
"??\n"
"yy?v?o\n"
"???v\n"
"b?g??\n"
"?y??v?or\n"
"????r?o\n"
"??\n"
"?????\n"
"?r??v?r\n";
#else
const char in[] = {
    #include "../inputs/day4.inc"
};
#endif
strview input { in, strlen(in) };

bool can_print(strview barcode, i32 period) {
    for (i32 i = 0; i < period; i++) {
        char f = barcode.ptr[i];
        
        for (i32 j = i + period; j < barcode.len; j += period) {
            char s = barcode.ptr[j];
            if (f != '?' && s != '?' && f != barcode.ptr[j]) {
                return false;
            }
            if (f == '?') {
                f = s;
            }
        }
    }

    return true;
}

i32 solve(char p1[ANS_SIZE], char p2[ANS_SIZE]) {
    u64 start = time_get_counter();
    
    strview *barcodes = arr_init<strview>();
    sv_split(input, sv("\n"), &barcodes);
    
    i64 sol1 = 0;
    for (i32 i = 0; i < arr_size(barcodes); i++) {
        //printf("Checking " SV_FMT "...\n", SV_ARG(barcodes[i]));

        for (i32 k = 1; k <= barcodes[i].len; k++) {
            if (can_print(barcodes[i], k)) {
                //printf(" -> out = %i\n", k);
                sol1 += k;
                break;
            }
        }
    }
    
    arr_free(barcodes);
    
    char *whole = arr_init<char>(input.len);
    for (i32 i = 0; i < input.len; i++) {
        if (input.ptr[i] == '\n') {
            continue;
        }
        arr_push(&whole, input.ptr[i]);
    }
    strview whole_view = { whole, arr_size(whole) };

    i64 sol2 = 0;
    for (i32 k = 1; k <= whole_view.len; k++) {
        if (can_print(whole_view, k)) {
            //printf(" -> out = %i\n", k);
            sol2 = k;
            break;
        }
    }
    
    u64 end = time_get_counter();
    f64 secs = time_elapsed_seconds(start, end);
    printf("\nTime spent: %.3lf ms\n", secs * 1000.0);

    print_res(p1, "%lld", sol1);
    print_res(p2, "%lld", sol2);
    return 0;
}
