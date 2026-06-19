#include <common.hpp>
#include <cpu.hpp>
#include <interrupts.hpp>
#include <timer.hpp>

timer_cxt timer_ctx{0};

void timer_init() { timer_ctx.div = 0xAC00; }

void timer_tick() {
  u16 pre_div = timer_ctx.div;
  timer_ctx.div++;
  bool timer_update = false;

  switch (timer_ctx.tac & 0b11) {
  case 0b00: {
    timer_update = BIT(pre_div, 9) && !BIT(timer_ctx.div, 9);
    break;
  }
  case 0b01: {
    timer_update = BIT(pre_div, 3) && !BIT(timer_ctx.div, 3);
    break;
  }
  case 0b10: {
    timer_update = BIT(pre_div, 5) && !BIT(timer_ctx.div, 5);
    break;
  }
  case 0b11: {
    timer_update = BIT(pre_div, 7) && !BIT(timer_ctx.div, 7);
    break;
  }
  default:
    break;
  }

  if (timer_update && BIT(timer_ctx.tac, 2)) {
    timer_ctx.tima++;

    // Reset tima
    if (timer_ctx.tima == 0x00) {
      timer_ctx.tima = timer_ctx.tma;
      cpu_request_interrupt(interrupt_type::IT_TIMER);
    }
  }
}

u8 timer_read(u16 address) {
  switch (address) {
  case 0xFF04: {
    return timer_ctx.div >> 8;
  }
  case 0xFF05: {
    return timer_ctx.tima;
  }
  case 0xFF06: {
    return timer_ctx.tma;
  }
  case 0xFF07: {
    return timer_ctx.tac;
  }
  default:
    return 0;
  }
}

void timer_write(u16 address, u8 value) {
  switch (address) {
  case 0xFF04: {
    timer_ctx.div = 0;
    break;
  }
  case 0xFF05: {
    timer_ctx.tima = value;
    break;
  }
  case 0xFF06: {
    timer_ctx.tma = value;
    break;
  }
  case 0xFF07: {
    timer_ctx.tac = value;
    break;
  }

  default:
    break;
  }
}

timer_cxt *timer_get_context() { return &timer_ctx; }
