#include <cassert>
#include <cstdio>
#include <span>

#include <darray.hpp>
#include "day.hpp"
#include "hasht.hpp"
#include "parse.hpp"
#include "timer.hpp"
#include "types.hpp"

const char test_in[] = "[9] [*9] [/2] [1->9] [oct] [bksp]\n";
const char real_in[] = {
    #include "../inputs/day5.inc"
};

constexpr i32 TEMP_BUFFER_SIZE = 16;
constexpr i32 MAX_SCREEN_VALUE = 99999999;
constexpr i32 MAX_SCREEN_VALUE_P2 = 9999;
constexpr i32 MAX_BUTTON_PRESSED_P1 = 3;

struct screen_state {
    i32 value = 0;
    i8 buttons_pressed = 0;
};
void print_states(std::span<screen_state> ss) {
    for (const screen_state &s : ss) {
        printf("value = [%i] | %i button presses\n", s.value, s.buttons_pressed);
    }
}

enum class OP {
    VALUE = 0,
    MULT,
    DIV,
    SWAP,
    OCT,
    BKSP
};
struct button {
    OP type;
    i8 index;
    i8 val;
    // SWAP
    i8 from;
    i8 to;
};

void apply_value(screen_state *state, i32 v) {
    i32 new_value = (state->value * 10) + v;

    if (new_value <= MAX_SCREEN_VALUE_P2) {
        state->value = new_value;
    }
    assert(state->value <= MAX_SCREEN_VALUE);
}
void apply_mult(screen_state *state, i32 v) {
    i32 new_value = state->value * v;

    if (new_value <= MAX_SCREEN_VALUE_P2) {
        state->value = new_value;
    }
    assert(state->value <= MAX_SCREEN_VALUE);
}
void apply_div(screen_state *state, i32 v) {
    state->value = state->value / v;
}
void apply_swap(screen_state *state, i32 from, i32 to) {
    char temp[TEMP_BUFFER_SIZE];
    itoa(state->value, temp, 10);
    for (i32 i = 0; temp[i]; i++) {
        if (temp[i] == (char)('0' + from)) {
            temp[i] = (char)('0' + to);
        }
    }
    state->value = atoi(temp);
}
void apply_oct(screen_state *state) {
    char temp[TEMP_BUFFER_SIZE];
    itoa(state->value, temp, 8);

    i32 new_value = atoi(temp);
    if (new_value <= MAX_SCREEN_VALUE_P2) {
        state->value = new_value;
    }
    assert(state->value <= MAX_SCREEN_VALUE);
}
void apply_bksp(screen_state *state) {
    state->value = state->value / 10;
}

screen_state press_button(const screen_state &start, const button &b) {
    screen_state new_state = start;
    
    switch (b.type)
    {
    case OP::VALUE:
        apply_value(&new_state, b.val);
        break;
    case OP::MULT:
        apply_mult(&new_state, b.val);
        break;
    case OP::DIV:
        apply_div(&new_state, b.val);
        break;
    case OP::SWAP:
        apply_swap(&new_state, b.from, b.to);
        break;
    case OP::OCT:
        apply_oct(&new_state);
        break;
    case OP::BKSP:
        apply_bksp(&new_state);
        break;
    
    default:
        assert(false);
        break;
    }

    new_state.buttons_pressed++;
    return new_state;
}

i32 solve(strview input, char p1[ANS_SIZE], char p2[ANS_SIZE]) {
    u64 start = time_get_counter();
    
    button *btns = arr_init<button>();
    strview *button_strs = arr_init<strview>();
    sv_split(input, sv(" "), &button_strs);
    for (i32 i = 0; i < arr_size(button_strs); i++) {
        strview &s = button_strs[i];
        if (s.ptr[1] == 'b') {
            arr_push(&btns, { OP::BKSP, (i8)i });
        }
        else if (s.ptr[1] == 'o') {
            arr_push(&btns, { OP::OCT, (i8)i });
        }
        else if (s.ptr[1] == '/' || s.ptr[1] == '*') {
            arr_push(&btns, { s.ptr[1] == '/' ? OP::DIV : OP::MULT, (i8)i, (i8)(s.ptr[2] - '0') });
        }
        else if (s.ptr[2] == ']') {
            arr_push(&btns, { OP::VALUE, (i8)i, (i8)(s.ptr[1] - '0') });
        }
        else {
            i8 f = (i8)(s.ptr[1] - '0');
            i8 t = (i8)(s.ptr[4] - '0');
            arr_push(&btns, { OP::SWAP, (i8)i, -1, f, t });
        }
    }
    arr_free(button_strs);

    for (i32 i = 0; i < arr_size(btns); i++) {
        printf(" - [%i]{%i} value = %i; (%i, %i)\n", btns[i].type, i, btns[i].val, btns[i].from, btns[i].to);
    }
    printf(" ---\n");

    screen_state *states = arr_init<screen_state>();
    arr_push(&states, {}); // Starting state

    hash_table<i32, i32> reached = hash_table<i32, i32>::init();
    reached.put(0, 1);
    
    i32 next = 0;
    while(next < arr_size(states)) {
        screen_state current = states[next++];

        if (current.buttons_pressed >= MAX_BUTTON_PRESSED_P1) {
            break;
        }
        
        for (i32 i = 0; i < arr_size(btns); i++) {
            screen_state new_state = press_button(current, btns[i]);

            i32 *count = reached.get(new_state.value);
            if (count == nullptr) {
                reached.put(new_state.value, 1);
                arr_push(&states, new_state);
            }
            else{
                reached.put(new_state.value, (*count) + 1);
            }
        }
    }
    
    printf(" Found %lld different values:\n", reached.size);
    i32 sol1 = 0;
    for (i32 i = 0; i < reached.cap; i++) {
        if (reached.used[i]) {
            sol1 += reached.keys[i];
        }
    }
    
    next--;
    u64 prev_size = reached.size;
    u64 next_size = prev_size;
    i32 target_presses = 4;
    do {
        while (next < arr_size(states)) {
            screen_state current = states[next++];
            
            for (i32 i = 0; i < arr_size(btns); i++) {
                screen_state new_state = press_button(current, btns[i]);

                i32 *count = reached.get(new_state.value);
                if (count == nullptr) {
                    reached.put(new_state.value, 1);
                    arr_push(&states, new_state);
                }
                else{
                    reached.put(new_state.value, (*count) + 1);
                }
            }
        }

        next--;
        prev_size = next_size;
        next_size = reached.size;
        target_presses++;
    } while(prev_size != next_size);

    printf(" Found %lld different values:\n", reached.size);
    i64 sol2 = 0;
    for (i32 i = 0; i < reached.cap; i++) {
        if (reached.used[i]) {
            sol2 += (i64)reached.keys[i];
        }
    }
    
    u64 end = time_get_counter();
    f64 secs = time_elapsed_seconds(start, end);
    printf("\nTime spent: %.3lf ms\n", secs * 1000.0);

    // Cleanup
    reached.free_hash();
    arr_free(states);
    arr_free(btns);

    print_res(p1, "%i", sol1);
    print_res(p2, "%lld", sol2);
    return 0;
}
