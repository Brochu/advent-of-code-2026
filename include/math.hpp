#pragma once

#include <cassert>
#include "types.hpp"

inline i64 mod_floor(i64 a, i64 m) {
    assert(m > 0);
    return ((a % m) + m) % m;
}
inline i64 gcd(i64 a, i64 b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b != 0) {
        i64 t = a % b;
        a = b;
        b = t;
    }
    return a;
}
inline i64 lcm(i64 a, i64 b) {
    if (a == 0 || b == 0) {
        return 0;
    }
    i64 res = (a / gcd(a, b)) * b;
    return res < 0 ? -res : res;
}
inline i64 ipow(i64 base, i64 exp) {
    assert(exp >= 0);
    i64 res = 1;
    for (u32 i = 0; i < exp; i++) {
        res *= base;
    }
    
    return res;
}
inline i64 mod_pow(i64 base, i64 exp, i64 m) {
    assert(exp >= 0);
    base = mod_floor(base, m);
    i64 res = 1 % m;
    
    while (exp > 0) {
        if (exp & 1) {
            res = res * base % m;
        }
        base = base * base % m;
        exp >>= 1;
    }
    
    return res;
}
inline i32 num_digits(i64 n) {
    i32 num = 0;
    do {
        n /= 10;
        num++;
    } while(n != 0);
    
    return num;
}