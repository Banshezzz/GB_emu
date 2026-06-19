#pragma once

#include <iostream>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef int8_t s8;
typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

// Test bit
template <typename T, typename U> constexpr bool BIT(T m, U n) {
  return (m & (T(1) << n)) != 0;
}

// Set specific bit for register F
template <typename T, typename U, typename V>
inline void BIT_SET(T &reg_f, U bit, V on) {
  if (on)
    (reg_f) |= (1 << bit);
  else
    (reg_f) &= ~(1 << bit);
}

template <typename T, typename U> constexpr bool BETWEEN(T a, U b, U c) {
  return (a >= b) && (a <= c);
}

[[noreturn]] inline void no_impl() {
  std::cerr << "NOT YET IMPLEMENTED\n";
  std::exit(-5);
}

void delay(u32 ms);
