#include <format>

#include <bus.hpp>
#include <cpu.hpp>
#include <interrupts.hpp>
#include <stack.hpp>

extern cpu_ctx ctx;

void int_handle(cpu_ctx *ctx, u16 address) {
  // ctx->starting_iterrupt = true;
  // log_file_test << std::format(
  //     "A:{:02X} F:{:02X} B:{:02X} C:{:02X} D:{:02X} "
  //     "E:{:02X} H:{:02X} L:{:02X} SP:{:04X} "
  //     "PC:{:04X} PCMEM:{:02X},{:02X},{:02X},{:02X}\n",
  //     ctx->cpu_regs.a, ctx->cpu_regs.f, ctx->cpu_regs.b, ctx->cpu_regs.c,
  //     ctx->cpu_regs.d, ctx->cpu_regs.e, ctx->cpu_regs.h, ctx->cpu_regs.l,
  //     ctx->cpu_regs.sp, ctx->cpu_regs.pc, bus_read(ctx->cpu_regs.pc),
  //     bus_read(ctx->cpu_regs.pc + 1), bus_read(ctx->cpu_regs.pc + 2),
  //     bus_read(ctx->cpu_regs.pc + 3));

  stack_push_16(ctx->cpu_regs.pc);
  ctx->cpu_regs.pc = address;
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