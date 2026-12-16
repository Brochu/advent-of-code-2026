#pragma once

#include <cstdlib>

#include "types.hpp"

struct vec2 {
    i32 x, y;
    bool operator==(const vec2 &other) const = default;

    // y grows downward (row index), x grows rightward (column index)
    static const vec2 DOWN, RIGHT, UP, LEFT;
    static const vec2 DOWN_RIGHT, DOWN_LEFT, UP_RIGHT, UP_LEFT;
};

inline constexpr vec2 vec2::DOWN       = {  0,  1 };
inline constexpr vec2 vec2::RIGHT      = {  1,  0 };
inline constexpr vec2 vec2::UP         = {  0, -1 };
inline constexpr vec2 vec2::LEFT       = { -1,  0 };
inline constexpr vec2 vec2::DOWN_RIGHT = {  1,  1 };
inline constexpr vec2 vec2::DOWN_LEFT  = { -1,  1 };
inline constexpr vec2 vec2::UP_RIGHT   = {  1, -1 };
inline constexpr vec2 vec2::UP_LEFT    = { -1, -1 };

inline vec2 operator+(vec2 a, vec2 b) {
    return { a.x + b.x, a.y + b.y };
}
inline vec2 operator-(vec2 a, vec2 b) {
    return { a.x - b.x, a.y - b.y };
}
inline vec2 operator*(vec2 a, i32 k) {
    return { a.x * k, a.y * k };
}

inline i32 manhattan(vec2 a, vec2 b) {
    return abs(b.x - a.x) + abs(b.y - a.y);
}

inline constexpr vec2 DIRS4[4] = {
    vec2::DOWN, vec2::RIGHT, vec2::UP, vec2::LEFT,
};
inline constexpr vec2 DIRS8[8] = {
    vec2::DOWN, vec2::DOWN_RIGHT, vec2::RIGHT, vec2::UP_RIGHT,
    vec2::UP,   vec2::UP_LEFT,    vec2::LEFT,  vec2::DOWN_LEFT,
};