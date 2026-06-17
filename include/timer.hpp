#pragma once

#include <common.hpp>

struct timer_cxt {
  u16 div;
  u8 tima;
  u8 tma;
  u8 tac;
};

void timer_init();

void timer_tick();

u8 timer_read(u16 address);

void timer_write(u16 address, u8 value);

timer_cxt *timer_get_context();