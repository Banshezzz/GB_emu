#include <array>
#include <iostream>
#include <vector>

#include <bus.hpp>
#include <common.hpp>
#include <cpu.hpp>
#include <emu.hpp>
#include <instruction.hpp>
#include <stack.hpp>

static bool check_cond(cpu_ctx *ctx) {
  bool flag_c = CPU_FLAG_C(ctx);
  bool flag_z = CPU_FLAG_Z(ctx);

  switch (ctx->cur_instr->cond) {
  case cond_type::CT_NONE:
    return true;
  case cond_type::CT_C:
    return flag_c;
  case cond_type::CT_NC:
    return !flag_c;
  case cond_type::CT_Z:
    return flag_z;
  case cond_type::CT_NZ:
    return !flag_z;
  }

  return false;
}

static void cpu_set_flags(cpu_ctx *ctx, u8 z, u8 n, u8 h, u8 c) {
  if (z != -1)
    BIT_SET(ctx->cpu_regs.f, 7, z);
  if (n != -1)
    BIT_SET(ctx->cpu_regs.f, 6, n);
  if (h != -1)
    BIT_SET(ctx->cpu_regs.f, 5, h);
  if (c != -1)
    BIT_SET(ctx->cpu_regs.f, 4, c);
}

static void go_to_addr(cpu_ctx *ctx, u16 address, bool pushpc) {
  if (check_cond(ctx)) {
    if (pushpc) {
      emu_cycle(2);
      stack_push_16(ctx->cpu_regs.pc);
    }

    ctx->cpu_regs.pc = address;
    emu_cycle(1);
  }
}

static bool is_16_bit(reg_type reg_type) { return reg_type >= reg_type::RT_AF; }

static void proc_none(cpu_ctx *ctx) {
  std::cout << "INVALID INSTRUCTION!\n";
  exit(-7);
}

static void proc_nop(cpu_ctx *ctx) {}

static void proc_ld(cpu_ctx *ctx) {
  // LD (BC), A for instance
  if (ctx->dest_is_mem) {
    // if 16 bit register
    if (is_16_bit(ctx->cur_instr->reg_2))
      bus_write_16(ctx->mem_dest, ctx->fetch_data);
    else
      bus_write(ctx->mem_dest, ctx->fetch_data);
    return;
  }

  if (ctx->cur_instr->mode == addr_mode::AM_HL_SPR) {
    u8 hflag = ((cpu_read_reg(ctx->cur_instr->reg_2) & 0xF) +
                (ctx->fetch_data & 0xF)) >= 0x10;
    u8 cflag = ((cpu_read_reg(ctx->cur_instr->reg_2) & 0xFF) +
                (ctx->fetch_data & 0xFF)) >= 0x100;

    cpu_set_flags(ctx, 0, 0, hflag, cflag);
    cpu_set_reg(ctx->cur_instr->reg_1, cpu_read_reg(ctx->cur_instr->reg_2) +
                                           static_cast<s8>(ctx->fetch_data));
    return;
  }

  cpu_set_reg(ctx->cur_instr->reg_1, ctx->fetch_data);
}

static void proc_ldh(cpu_ctx *ctx) {
  if (ctx->dest_is_mem) {
    bus_write(ctx->mem_dest, ctx->fetch_data);
  } else {
    cpu_set_reg(ctx->cur_instr->reg_1, ctx->fetch_data);
  }

  emu_cycle(1);
}

static void proc_jp(cpu_ctx *ctx) { go_to_addr(ctx, ctx->fetch_data, false); }

static void proc_jr(cpu_ctx *ctx) {
  s8 rel = static_cast<s8>(ctx->fetch_data);
  go_to_addr(ctx, ctx->cpu_regs.pc + rel, false);
}

static void proc_call(cpu_ctx *ctx) { go_to_addr(ctx, ctx->fetch_data, true); }

static void proc_rst(cpu_ctx *ctx) {
  go_to_addr(ctx, ctx->cur_instr->param, true);
}

static void proc_ret(cpu_ctx *ctx) {
  if (ctx->cur_instr->cond != cond_type::CT_NONE)
    emu_cycle(1);

  if (check_cond(ctx)) {
    u16 lo = stack_pop();
    emu_cycle(1);
    u16 hi = stack_pop();
    emu_cycle(1);

    ctx->cpu_regs.pc = ((hi << 8) | lo);
    emu_cycle(1);
  }
}

static void proc_reti(cpu_ctx *ctx) {
  ctx->int_master_enabled = true;
  proc_ret(ctx);
}

static void proc_di(cpu_ctx *ctx) { ctx->int_master_enabled = false; }

static void proc_pop(cpu_ctx *ctx) {
  u16 lo = stack_pop();
  emu_cycle(1);
  u16 hi = stack_pop();
  emu_cycle(1);

  cpu_set_reg(ctx->cur_instr->reg_1, ((hi << 8) | lo));

  if (ctx->cur_instr->reg_1 == reg_type::RT_AF)
    cpu_set_reg(ctx->cur_instr->reg_1, ((hi << 8) | lo) & 0xFFF0);
}

static void proc_push(cpu_ctx *ctx) {
  u16 hi = bus_read(cpu_read_reg(ctx->cur_instr->reg_1) >> 8);
  emu_cycle(1);
  stack_push(hi);

  u16 lo = bus_read(cpu_read_reg(ctx->cur_instr->reg_1));
  emu_cycle(1);
  stack_push(lo);

  emu_cycle(1);
}

static void proc_xor(cpu_ctx *ctx) {
  ctx->cpu_regs.a ^= ctx->fetch_data & 0xFF;
  cpu_set_flags(ctx, ctx->cpu_regs.a == 0, 0, 0, 0);
}

static void proc_inc(cpu_ctx *ctx) {
  u16 value = cpu_read_reg(ctx->cur_instr->reg_1) + 1;

  if (is_16_bit)
    emu_cycle(1);

  // Set value
  if (ctx->cur_instr->reg_1 == reg_type::RT_HL && ctx->dest_is_mem) {
    value = bus_read(cpu_read_reg(ctx->cur_instr->reg_1)) + 1;
    bus_write(cpu_read_reg(ctx->cur_instr->reg_1), value);
  } else
    cpu_set_reg(ctx->cur_instr->reg_1, value);

  // Set flag
  if (ctx->cur_opcode & 0x3 != 0x3) {
    cpu_set_flags(ctx, value == 0, 0, (value & 0xF) == 0xF, -1);
  }
}

static void proc_dec(cpu_ctx *ctx) {
  u16 value = cpu_read_reg(ctx->cur_instr->reg_1) - 1;

  if (is_16_bit)
    emu_cycle(1);

  // Set value
  if (ctx->cur_instr->reg_1 == reg_type::RT_HL && ctx->dest_is_mem) {
    value = bus_read(cpu_read_reg(ctx->cur_instr->reg_1)) - 1;
    bus_write(cpu_read_reg(ctx->cur_instr->reg_1), value);
  } else
    cpu_set_reg(ctx->cur_instr->reg_1, value);

  // Set flag
  if (ctx->cur_opcode & 0xB != 0xB) {
    cpu_set_flags(ctx, value == 0, 1, (value & 0xF) == 0xF, -1);
  }
}

// Processes CPU instructions
static constexpr auto processors = [] {
  std::array<IN_PROC, static_cast<int>(in_type::COUNT)> arr{};

  arr[static_cast<int>(in_type::IN_NONE)] = proc_none;
  arr[static_cast<int>(in_type::IN_NOP)] = proc_nop;
  arr[static_cast<int>(in_type::IN_LD)] = proc_ld;
  arr[static_cast<int>(in_type::IN_LDH)] = proc_ldh;
  arr[static_cast<int>(in_type::IN_JP)] = proc_jp;
  arr[static_cast<int>(in_type::IN_JR)] = proc_jr;
  arr[static_cast<int>(in_type::IN_CALL)] = proc_call;
  arr[static_cast<int>(in_type::IN_RST)] = proc_rst;
  arr[static_cast<int>(in_type::IN_RET)] = proc_ret;
  arr[static_cast<int>(in_type::IN_RETI)] = proc_reti;
  arr[static_cast<int>(in_type::IN_DI)] = proc_di;
  arr[static_cast<int>(in_type::IN_POP)] = proc_pop;
  arr[static_cast<int>(in_type::IN_PUSH)] = proc_push;
  arr[static_cast<int>(in_type::IN_XOR)] = proc_xor;
  arr[static_cast<int>(in_type::IN_INC)] = proc_inc;
  arr[static_cast<int>(in_type::IN_DEC)] = proc_dec;

  return arr;
}();

IN_PROC inst_get_processor(in_type type) {
  return processors[static_cast<int>(type)];
}
