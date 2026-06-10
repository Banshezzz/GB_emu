#include <bus.hpp>
#include <cpu.hpp>
#include <instruction.hpp>

#include <format>
#include <iostream>

extern cpu_ctx ctx;

cpu_register *cpu_get_reg() { return &ctx.cpu_regs; }

u8 cpu_read_reg_8(reg_type rt) {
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
  case reg_type::RT_HL:
    return bus_read(cpu_read_reg(reg_type::RT_HL));
  default: {
    std::cout << std::format("ERROR: INVALID REG_8 {}", static_cast<int>(rt));
    no_impl();
  }
  }
}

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

void cpu_set_reg_8(reg_type rt, u16 val) {
  switch (rt) {
  case reg_type::RT_A:
    ctx.cpu_regs.a = val;
    break;
  case reg_type::RT_F:
    ctx.cpu_regs.f = val;
    break;
  case reg_type::RT_B:
    ctx.cpu_regs.b = val;
    break;
  case reg_type::RT_C:
    ctx.cpu_regs.c = val;
    break;
  case reg_type::RT_D:
    ctx.cpu_regs.d = val;
    break;
  case reg_type::RT_E:
    ctx.cpu_regs.e = val;
    break;
  case reg_type::RT_H:
    ctx.cpu_regs.h = val;
    break;
  case reg_type::RT_L:
    ctx.cpu_regs.l = val;
    break;
  case reg_type::RT_HL:
    bus_write(cpu_read_reg(reg_type::RT_HL), val);
    break;
  default:
    std::cout << std::format("ERROR: INVALID REG_8 {}", static_cast<int>(rt));
    no_impl();
  }
}

void cpu_set_reg(reg_type rt, u16 val) {
  switch (rt) {
  case reg_type::RT_A:
    ctx.cpu_regs.a = val;
    break;
  case reg_type::RT_F:
    ctx.cpu_regs.f = val;
    break;
  case reg_type::RT_B:
    ctx.cpu_regs.b = val;
    break;
  case reg_type::RT_C:
    ctx.cpu_regs.c = val;
    break;
  case reg_type::RT_D:
    ctx.cpu_regs.d = val;
    break;
  case reg_type::RT_E:
    ctx.cpu_regs.e = val;
    break;
  case reg_type::RT_H:
    ctx.cpu_regs.h = val;
    break;
  case reg_type::RT_L:
    ctx.cpu_regs.l = val;
    break;

  case reg_type::RT_AF:
    ctx.cpu_regs.a = val >> 8;
    ctx.cpu_regs.f = val;
    break;
  case reg_type::RT_BC:
    ctx.cpu_regs.b = val >> 8;
    ctx.cpu_regs.c = val;
    break;
  case reg_type::RT_DE:
    ctx.cpu_regs.d = val >> 8;
    ctx.cpu_regs.e = val;
    break;
  case reg_type::RT_HL:
    ctx.cpu_regs.h = val >> 8;
    ctx.cpu_regs.l = val;
    break;

  case reg_type::RT_PC:
    ctx.cpu_regs.pc = val;
    break;
  case reg_type::RT_SP:
    ctx.cpu_regs.sp = val;
    break;
  case reg_type::RT_NONE:
    break;
  }
}
