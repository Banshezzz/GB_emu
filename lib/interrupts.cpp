#include <format>

#include <bus.hpp>
#include <cpu.hpp>
#include <emu.hpp>
#include <interrupts.hpp>
#include <stack.hpp>

extern cpu_ctx ctx;

void int_handle(cpu_ctx *ctx, u16 address) {
  emu_cycle(2);
  stack_push_16(ctx->cpu_regs.pc);
  emu_cycle(2);
  ctx->cpu_regs.pc = address;
  emu_cycle(1);
}

bool int_check(cpu_ctx *ctx, u16 address, interrupt_type it) {
  if ((ctx->int_flags & ctx->ie_register) & it) {
    int_handle(ctx, address);
    ctx->int_flags &= ~it;
    ctx->enabling_ime = false;
    ctx->ime = false;

    return true;
  }

  return false;
}

void cpu_request_interrupt(interrupt_type t) { ctx.int_flags |= t; };

void cpu_handle_interrupts(cpu_ctx *ctx) {
  if (int_check(ctx, 0x40, IT_VBLANK)) {
  } else if (int_check(ctx, 0x48, IT_LCD_STAT)) {
  } else if (int_check(ctx, 0x50, IT_TIMER)) {
  } else if (int_check(ctx, 0x58, IT_SERIAL)) {
  } else if (int_check(ctx, 0x60, IT_JOYPAD)) {
  }
}