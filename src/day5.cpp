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
constexpr i32 MAX_BUTTON_PRESSED = 3;

struct screen_state {
    i32 value = 0;

    i8 pressed_idx[MAX_BUTTON_PRESSED] = {};
    i8 pressed_len = 0;
};
void print_states(std::span<screen_state> ss) {
    for (const screen_state &s : ss) {
        printf("value = [%i]", s.value);
        printf(" | pressed: '");
        for (i32 i = 0; i < s.pressed_len; i++) {
            printf("%i, ", s.pressed_idx[i]);
        }
        printf("'\n");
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
    state->value = (state->value * 10) + v;
    assert(state->value <= MAX_SCREEN_VALUE);
}
void apply_mult(screen_state *state, i32 v) {
    state->value = state->value * v;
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
    state->value = atoi(temp);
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

    assert(new_state.pressed_len < MAX_BUTTON_PRESSED);
    new_state.pressed_idx[new_state.pressed_len++] = b.index;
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

    hash_table<i32, i32 *> reached = hash_table<i32, i32 *>::init();
    reached.put(0, arr_init<i32>(8));
    arr_push(reached.get(0), 0);
    
    i32 next = 0;
    while(next < arr_size(states)) {
        screen_state current = states[next++];

        if (current.pressed_len >= MAX_BUTTON_PRESSED) {
            continue;
        }
        
        for (i32 i = 0; i < arr_size(btns); i++) {
            i32 new_state_index = arr_size(states);
            screen_state new_state = press_button(current, btns[i]);
            arr_push(&states, new_state);

            i32 **list = reached.get(new_state.value);
            if (list == nullptr) {
                reached.put(new_state.value, arr_init<i32>(8));
                list = reached.get(new_state.value);
            }
            arr_push(list, new_state_index);
        }
    }
    
    printf(" Found %lld different values:\n", reached.size);
    i32 sol1 = 0;
    for (i32 i = 0; i < reached.cap; i++) {
        if (reached.used[i]) {
            sol1 += reached.keys[i];
        }
    }
    
    u64 end = time_get_counter();
    f64 secs = time_elapsed_seconds(start, end);
    printf("\nTime spent: %.3lf ms\n", secs * 1000.0);

    // Cleanup
    for (i32 i = 0; i < reached.cap; i++) {
        if (reached.used[i]) {
            arr_free(reached.values[i]);
        }
    }
    reached.free_hash();
    arr_free(states);
    arr_free(btns);

    print_res(p1, "%i", sol1);
    print_res(p2, "%i", 0);
    return 0;
}
