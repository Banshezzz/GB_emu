#include <array>
#include <iostream>
#include <vector>

#include <bus.hpp>
#include <common.hpp>
#include <cpu.hpp>
#include <emu.hpp>
#include <instruction.hpp>

bool check_cond(cpu_ctx *ctx) {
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

void cpu_set_flags(cpu_ctx *ctx, u8 z, u8 n, u8 h, u8 c) {
  if (z != -1)
    BIT_SET(ctx->cpu_regs.f, 7, z);
  if (n != -1)
    BIT_SET(ctx->cpu_regs.f, 6, n);
  if (h != -1)
    BIT_SET(ctx->cpu_regs.f, 5, h);
  if (c != -1)
    BIT_SET(ctx->cpu_regs.f, 4, c);
}

void proc_none(cpu_ctx *ctx) {
  std::cout << "INVALID INSTRUCTION!\n";
  exit(-7);
}

void proc_nop(cpu_ctx *ctx) {}

void proc_ld(cpu_ctx *ctx) {
  // LD (BC), A for instance
  if (ctx->dest_is_mem) {
    // if 16 bit register
    if (ctx->cur_instr->reg_2 >= reg_type::RT_AF)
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

void proc_jp(cpu_ctx *ctx) {
  if (check_cond(ctx)) {
    ctx->cpu_regs.pc = ctx->fetch_data;
    emu_cycle(1);
  }
}

void proc_di(cpu_ctx *ctx) { ctx->int_master_enabled = false; }

void proc_xor(cpu_ctx *ctx) {
  ctx->cpu_regs.a ^= ctx->fetch_data & 0xFF;
  cpu_set_flags(ctx, ctx->cpu_regs.a == 0, 0, 0, 0);
}

// Processes CPU instructions
static constexpr auto processors = [] {
  std::array<IN_PROC, static_cast<int>(in_type::COUNT)> arr{};

  arr[static_cast<int>(in_type::IN_NONE)] = proc_none;
  arr[static_cast<int>(in_type::IN_NOP)] = proc_nop;
  arr[static_cast<int>(in_type::IN_LD)] = proc_ld;
  arr[static_cast<int>(in_type::IN_JP)] = proc_jp;
  arr[static_cast<int>(in_type::IN_DI)] = proc_di;
  arr[static_cast<int>(in_type::IN_XOR)] = proc_xor;

  return arr;
}();

IN_PROC inst_get_processor(in_type type) {
  return processors[static_cast<int>(type)];
}
