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
    i32 val;

    // SWAP
    i32 from;
    i32 to;
};

void apply_value(screen_state *state, i32 v) {
    if (state->value == 0) {
        state->display_len--;
    }
    state->display[state->display_len++] = (char)('0' + v);
    state->value = (state->value * 10) + v;
}
void apply_mult(screen_state *state, i32 v) {
    state->value = state->value * v;
    itoa(state->value, state->display, 10);
    state->display_len = strlen(state->display);
}
void apply_div(screen_state *state, i32 v) {
    state->value = state->value / v;
    itoa(state->value, state->display, 10);
    state->display_len = strlen(state->display);
}
void apply_swap(screen_state *state, i32 from, i32 to) {
}
void apply_oct(screen_state *state) {
    itoa(state->value, state->display, 8);
    state->value = atoi(state->display);
}
void apply_bksp(screen_state *state) {
    state->value = state->value / 10;
    state->display_len--;
}

screen_state press_button(screen_state *start, button *b, i32 idx) {
    //TODO: Create new state based on start applying button at idx
    return {};
}

i32 solve(strview input, char p1[ANS_SIZE], char p2[ANS_SIZE]) {
    u64 start = time_get_counter();
    
    button *btns = arr_init<button>();
    // PARSE BUTTONS

    screen_state *states = arr_init<screen_state>();
    arr_push(&states, {}); // Starting state
    print_states({ states, states + 1 });
    apply_value(states, 6);
    print_states({ states, states + 1 });
    apply_value(states, 9);
    print_states({ states, states + 1 });
    apply_value(states, 1);
    print_states({ states, states + 1 });
    apply_mult(states, 2);
    print_states({ states, states + 1 });

    hash_table<i32, i32 *> reached = hash_table<i32, i32 *>::init();
    reached.put(0, arr_init<i32>());
    
    i32 *Q = arr_init<i32>();
    arr_push(&Q, 0);
    i32 next = 0;
    while(next < arr_size(Q)) {
        next++;
    }
    
    arr_free(Q);
    for (i32 i = 0; i < reached.cap; i++) {
        if (reached.used[i]) {
            arr_free(reached.values[i]);
        }
    }
    reached.free_hash();
    arr_free(states);
    arr_free(btns);
    u64 end = time_get_counter();
    f64 secs = time_elapsed_seconds(start, end);
    printf("\nTime spent: %.3lf ms\n", secs * 1000.0);

    print_res(p1, "%i", 0);
    print_res(p2, "%i", 0);
    return 0;
}
