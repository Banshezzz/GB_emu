#include <cpu.hpp>
#include <interrupts.hpp>
#include <stack.hpp>

void int_handle(cpu_ctx *ctx, u16 address) {
  stack_push_16(ctx->cpu_regs.pc);
  ctx->cpu_regs.pc = address;
}

bool int_check(cpu_ctx *ctx, u16 address, interrupt_type it) {
  if (ctx->int_flags & it && ctx->ie_register & it) {
    int_handle(ctx, address);
    ctx->int_flags &= ~it;
    ctx->halted = false;
    ctx->int_master_enabled = false;

    return true;
  }

  return false;
}

void cpu_handle_interrupts(cpu_ctx *ctx) {
  if (int_check(ctx, 0x40, IT_VBLANK)) {

  } else if (int_check(ctx, 0x48, IT_LCD_STAT)) {

  } else if (int_check(ctx, 0x50, IT_TIMER)) {

  } else if (int_check(ctx, 0x58, IT_SERIAL)) {

  } else if (int_check(ctx, 0x60, IT_JOYPAD)) {
  }
}