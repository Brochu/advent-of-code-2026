#include <cstdio>

#include "darray.hpp"
#include "day.hpp"
#include "parse.hpp"
#include "timer.hpp"
#include "types.hpp"

const char test_in[] =
"acc = acc + 48 if acc < 460\n"
"acc = 1538 - acc\n"
"acc = 2109 - acc if acc > 1055\n"
"acc = acc + 513\n"
"acc = acc + -8 if acc > 1554\n"
"acc = 3937 - acc\n"
"acc = 4773 - acc if acc > 2385\n"
"acc = acc + 1 if acc > 2380\n"
"acc = 4765 - acc if acc < 2382\n"
"acc = acc + -1 if acc < 2384\n"
"acc = 4769 - acc if acc < 2385\n"
"acc = acc + -359\n";
const char real_in[] = {
    #include "../inputs/day11.inc"
};

enum class inst_type : u8 {
    PLUS,
    MINUS,
};
enum class cond_type : u8 {
    LT,
    GT,
};

struct Instruction {
    i64 ivalue;
    i64 cvalue;

    bool has_condition;
    inst_type itype;
    cond_type ctype;
};

i32 solve(strview input, char p1[ANS_SIZE], char p2[ANS_SIZE]) {
    u64 start = time_get_counter();
    
    strview *lines = arr_init<strview>();
    sv_split(input, sv("\n"), &lines);

    Instruction *program = arr_init<Instruction>(arr_size(lines));
    for (i32 i = 0; i < arr_size(lines); i++) {
        Instruction inst;
        strview left, right;

        inst.has_condition = sv_split_once(lines[i], sv("if"), &left, &right);
        inst.itype = (sv_find(lines[i], sv("+")).ptr == nullptr) ? inst_type::MINUS : inst_type::PLUS;
        sv_next_int(&lines[i], &inst.ivalue);

        if (inst.has_condition) {
            inst.ctype = (sv_find(right, sv("<")).ptr == nullptr) ? cond_type::GT : cond_type::LT;
            sv_next_int(&right, &inst.cvalue);
        }

        arr_push(&program, inst);
    }
    arr_free(lines);
    
    i64 acc = 2026;
    for (i32 i = 0; i < arr_size(program); i++) {
        Instruction &current = program[i];
        printf("[%s] %lld", current.itype == inst_type::PLUS ? "PLUS" : "MINUS", current.ivalue);

        if (current.has_condition) {
            printf(" - [%s] %lld", current.ctype == cond_type::LT ? "LESS THAN" : "GREATER THAN", current.cvalue);
        }
        printf("\n");
        
        if (current.has_condition) {
            if (current.ctype == cond_type::LT && acc >= current.cvalue) {
                continue;
            }
            else if (current.ctype == cond_type::GT && acc <= current.cvalue) {
                continue;
            }
        }

        if (current.itype == inst_type::PLUS) {
            acc = acc + current.ivalue;
        }
        else if (current.itype == inst_type::MINUS) {
            acc = current.ivalue - acc;
        }
    }

    u64 end = time_get_counter();
    f64 secs = time_elapsed_seconds(start, end);
    printf("\nTime spent: %.3lf ms\n", secs * 1000.0);

    print_res(p1, "%lld", acc);
    print_res(p2, "%i", 0);
    return 0;
}
