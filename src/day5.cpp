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

constexpr i32 DISPLAY_SIZE = 8;
constexpr i32 MAX_BUTTON_PRESSED = 3;

struct screen_state {
    i32 value = 0;
    char display[DISPLAY_SIZE] = "0";
    i32 display_len = 1;

    i32 pressed_idx[MAX_BUTTON_PRESSED] = {};
    i32 pressed_len = 0;
};
void print_states(std::span<screen_state> ss) {
    for (const screen_state &s : ss) {
        printf("[%i] '", s.value);
        for (i32 i = 0; i < DISPLAY_SIZE; i++) {
            printf("%c", i < s.display_len ? s.display[i] : ' ');
        }
        printf("' | pressed: '");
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
    i32 index;
    i32 val;
    // SWAP
    i32 from;
    i32 to;
};

void apply_value(screen_state *state, i32 v) {
    assert(state->display_len < 8);

    if (state->value == 0) {
        state->display_len--;
    }
    state->display[state->display_len++] = (char)('0' + v);
    state->value = (state->value * 10) + v;
}
void apply_mult(screen_state *state, i32 v) {
    state->value = state->value * v;
    assert(state->value < 99999999);

    itoa(state->value, state->display, 10);
    state->display_len = strlen(state->display);
}
void apply_div(screen_state *state, i32 v) {
    state->value = state->value / v;
    itoa(state->value, state->display, 10);
    state->display_len = strlen(state->display);
}
void apply_swap(screen_state *state, i32 from, i32 to) {
    for (i32 i = 0; i < state->display_len; i++) {
        if (state->display[i] == (char)('0' + from)) {
            state->display[i] = (char)('0' + to);
        }
        state->value = atoi(state->display);
    }
}
void apply_oct(screen_state *state) {
    itoa(state->value, state->display, 8);
    state->value = atoi(state->display);
    assert(state->value < 99999999);
    state->display_len = strlen(state->display);
}
void apply_bksp(screen_state *state) {
    state->value = state->value / 10;
    if (state->display_len != 1) {
        state->display_len--;
    }
    else {
        state->display[0] = '0';
    }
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

    assert(new_state.pressed_len < 3);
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
            arr_push(&btns, { OP::BKSP, i });
        }
        else if (s.ptr[1] == 'o') {
            arr_push(&btns, { OP::OCT, i });
        }
        else if (s.ptr[1] == '/' || s.ptr[1] == '*') {
            arr_push(&btns, { s.ptr[1] == '/' ? OP::DIV : OP::MULT, i, (i32)(s.ptr[2] - '0') });
        }
        else if (s.ptr[2] == ']') {
            arr_push(&btns, { OP::VALUE, i, (i32)(s.ptr[1] - '0') });
        }
        else {
            i32 f = (i32)(s.ptr[1] - '0');
            i32 t = (i32)(s.ptr[4] - '0');
            arr_push(&btns, { OP::SWAP, i, -1, f, t });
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
    reached.put(0, arr_init<i32>());
    arr_push(reached.get(0), 0);
    
    i32 *Q = arr_init<i32>();
    arr_push(&Q, 0);
    i32 next = 0;
    while(next < arr_size(Q)) {
        screen_state current = states[Q[next++]];

        if (current.pressed_len >= MAX_BUTTON_PRESSED) {
            continue;
        }
        
        for (i32 i = 0; i < arr_size(btns); i++) {
            i32 new_state_index = arr_size(states);
            screen_state new_state = press_button(current, btns[i]);
            arr_push(&states, new_state);

            i32 **list = reached.get(new_state.value);
            if (list == nullptr) {
                i32 *new_list = arr_init<i32>();
                reached.put(new_state.value, new_list);
                list = &new_list;
            }
            arr_push(list, new_state_index);
            arr_push(&Q, new_state_index);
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
    arr_free(Q);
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
