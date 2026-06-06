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

template <typename T, typename U> inline bool BIT(T a, U n) {
  return (a & (1 << n)) ? 1 : 0;
}

template <typename T, typename U> inline void BIT_SET(T a, U n, T on) {
  if (on)
    (a) |= (1 << n);
  else
    (a) &= ~(1 << n);
}

template <typename T> inline bool BETWEEN(T a, T b, T c) {
  return (a >= b) && (a <= c);
}

[[noreturn]] inline void no_impl() {
  std::cerr << "NOT YET IMPLEMENTED\n";
  std::exit(-5);
}

void delay(u32 ms);
