#include <bus.hpp>
#include <common.hpp>
#include <cpu.hpp>

void stack_push(u8 data) { bus_write(--(cpu_get_reg()->sp), data); };

void stack_push_16(u16 data) {
  stack_push(static_cast<u8>(data >> 8));
  stack_push(static_cast<u8>(data));
};

u8 stack_pop() { return bus_read(cpu_get_reg()->sp++); };

u16 stack_pop_16() {
  u16 lo = stack_pop();
  u16 hi = stack_pop();

  return (hi << 8) | lo;
};