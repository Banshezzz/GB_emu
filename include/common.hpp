#pragma once

#include <iostream>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

template <typename T> inline int BIT(T a, T n) {
  return (a & (1 << n)) ? 1 : 0;
}

template <typename T> inline T BIT_SET(T a, T n, T on) {
  on ? (a) |= (1 << n) : (a) &= ~(1 << n);
}

template <typename T> inline bool BETWEEN(T a, T b, T c) {
  return (a >= b) && (a <= c);
}

[[noreturn]] inline void no_impl() {
  std::cerr << "NOT YET IMPLEMENTED\n";
  std::exit(-5);
}

void delay(u32 ms);
