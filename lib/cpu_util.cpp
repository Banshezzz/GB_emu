#include <cpu.hpp>
#include <instruction.hpp>

extern cpu_ctx ctx;

u16 cpu_read_reg(reg_type rt) {
  switch (rt) {
  case reg_type::RT_A:
    return ctx.cpu_regs.a;
  case reg_type::RT_F:
    return ctx.cpu_regs.f;
  case reg_type::RT_B:
    return ctx.cpu_regs.b;
  case reg_type::RT_C:
    return ctx.cpu_regs.c;
  case reg_type::RT_D:
    return ctx.cpu_regs.d;
  case reg_type::RT_E:
    return ctx.cpu_regs.e;
  case reg_type::RT_H:
    return ctx.cpu_regs.h;
  case reg_type::RT_L:
    return ctx.cpu_regs.l;

  case reg_type::RT_AF:
    return (ctx.cpu_regs.a << 8) | ctx.cpu_regs.f;
  case reg_type::RT_BC:
    return (ctx.cpu_regs.b << 8) | ctx.cpu_regs.c;
  case reg_type::RT_DE:
    return (ctx.cpu_regs.d << 8) | ctx.cpu_regs.e;
  case reg_type::RT_HL:
    return (ctx.cpu_regs.h << 8) | ctx.cpu_regs.l;

  case reg_type::RT_PC:
    return ctx.cpu_regs.pc;
  case reg_type::RT_SP:
    return ctx.cpu_regs.sp;
  default:
    return 0;
  }
}
