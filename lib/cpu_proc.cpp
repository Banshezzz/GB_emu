#include <array>
#include <iostream>
#include <vector>

#include <bus.hpp>
#include <common.hpp>
#include <cpu.hpp>
#include <emu.hpp>
#include <format>
#include <instruction.hpp>
#include <stack.hpp>

std::array reg_type_lookup = {reg_type::RT_B,  reg_type::RT_C, reg_type::RT_D,
                              reg_type::RT_E,  reg_type::RT_H, reg_type::RT_L,
                              reg_type::RT_HL, reg_type::RT_A};

reg_type decode_reg(u8 reg) {
  if (reg >= reg_type_lookup.size())
    return reg_type::RT_NONE;
  return reg_type_lookup[reg];
}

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

static void cpu_set_flags(cpu_ctx *ctx, int z, int n, int h, int c) {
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

static void proc_nop(cpu_ctx *ctx) { emu_cycle(1); }

static void proc_cb(cpu_ctx *ctx) {
  u8 opcode = ctx->fetch_data;
  reg_type reg = decode_reg(opcode & 0x7);
  u8 bit = (opcode >> 3) & 0x7;
  u8 operate = opcode >> 6;
  u8 reg_val = cpu_read_reg_8(reg);

  emu_cycle(1);

  if (reg == reg_type::RT_HL)
    emu_cycle(2);

  switch (operate) {
  case 1: { // BIT
    cpu_set_flags(ctx, !BIT(reg_val, bit), 0, 1, -1);
    return;
  }
  case 2: { // RES
    reg_val &= ~(1 << bit);
    cpu_set_reg_8(reg, reg_val);
    return;
  }
  case 3: { // SET
    reg_val |= (1 << bit);
    cpu_set_reg_8(reg, reg_val);
    return;
  }
  }

  switch (bit) {
  case 0: { // RLC
    u8 old_bit_7 = (reg_val >> 7) & 1;
    reg_val = (reg_val << 1) | old_bit_7;

    cpu_set_reg_8(reg, reg_val);
    cpu_set_flags(ctx, reg_val == 0, 0, 0, old_bit_7);
    return;
  }
  case 1: { //  RRC
    u8 old_bit_0 = reg_val & 1;
    reg_val = (reg_val >> 1) | (old_bit_0 << 7);

    cpu_set_reg_8(reg, reg_val);
    cpu_set_flags(ctx, reg_val == 0, 0, 0, old_bit_0);
    return;
  }
  case 2: { // RL
    u8 old_bit_7 = (reg_val >> 7) & 1;
    reg_val = (reg_val << 1) | CPU_FLAG_C(ctx);

    cpu_set_reg_8(reg, reg_val);
    cpu_set_flags(ctx, reg_val == 0, 0, 0, old_bit_7);
    return;
  }
  case 3: { // RR
    u8 old_bit_0 = reg_val & 1;
    reg_val = (reg_val >> 1) | (CPU_FLAG_C(ctx) << 7);

    cpu_set_reg_8(reg, reg_val);
    cpu_set_flags(ctx, reg_val == 0, 0, 0, old_bit_0);
    return;
  }
  case 4: { // SLA
    u8 old_bit_7 = (reg_val >> 7) & 1;
    reg_val <<= 1;

    cpu_set_reg_8(reg, reg_val);
    cpu_set_flags(ctx, reg_val == 0, 0, 0, old_bit_7);
    return;
  }
  case 5: { // SRA
    u8 old_bit_0 = reg_val & 1;
    u8 old_bit_7 = reg_val & 0x80;
    reg_val = (reg_val >> 1) | old_bit_7;

    cpu_set_reg_8(reg, reg_val);
    cpu_set_flags(ctx, reg_val == 0, 0, 0, old_bit_0);
    return;
  }
  case 6: { // SWAP
    reg_val = (reg_val >> 4) | (reg_val << 4);

    cpu_set_reg_8(reg, reg_val);
    cpu_set_flags(ctx, reg_val == 0, 0, 0, 0);
    return;
  }
  case 7: { // SRL
    u8 old_bit_0 = reg_val & 1;
    reg_val >>= 1;

    cpu_set_reg_8(reg, reg_val);
    cpu_set_flags(ctx, reg_val == 0, 0, 0, old_bit_0);
    return;
  }
  }

  std::cout << std::format("ERROR: INVALID CB INSTRUCT: {:02X}", opcode);
  no_impl();
}

static void proc_rlca(cpu_ctx *ctx) {
  u8 old_bit_7 = (ctx->cpu_regs.a >> 7) & 1;
  ctx->cpu_regs.a = (ctx->cpu_regs.a << 1) | old_bit_7;

  cpu_set_flags(ctx, 0, 0, 0, old_bit_7);
}

static void proc_rrca(cpu_ctx *ctx) {
  u8 old_bit_0 = ctx->cpu_regs.a & 1;
  ctx->cpu_regs.a = (ctx->cpu_regs.a >> 1) | (old_bit_0 << 7);

  cpu_set_flags(ctx, 0, 0, 0, old_bit_0);
}

static void proc_rla(cpu_ctx *ctx) {
  u8 old_bit_7 = (ctx->cpu_regs.a >> 7) & 1;
  ctx->cpu_regs.a = (ctx->cpu_regs.a << 1) | CPU_FLAG_C(ctx);

  cpu_set_flags(ctx, 0, 0, 0, old_bit_7);
}

static void proc_rra(cpu_ctx *ctx) {
  u8 old_bit_0 = ctx->cpu_regs.a & 1;
  ctx->cpu_regs.a = (ctx->cpu_regs.a >> 1) | (CPU_FLAG_C(ctx) << 7);

  cpu_set_flags(ctx, 0, 0, 0, old_bit_0);
}

static void proc_di(cpu_ctx *ctx) { ctx->ime = false; }

static void proc_ei(cpu_ctx *ctx) { ctx->enabling_ime = true; }

static void proc_halt(cpu_ctx *ctx) { ctx->halted = true; }

static void proc_stop(cpu_ctx *ctx) {
  // // Temporary implement for stop
  // std::cout << "STOPPING.....\n";
  // no_impl();

  ctx->halted = true;
}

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
    int hflag = ((cpu_read_reg(ctx->cur_instr->reg_2) & 0xF) +
                 (ctx->fetch_data & 0xF)) > 0xF;
    int cflag = ((cpu_read_reg(ctx->cur_instr->reg_2) & 0xFF) +
                 (ctx->fetch_data & 0xFF)) > 0xFF;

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
  ctx->ime = true;
  proc_ret(ctx);
}

static void proc_pop(cpu_ctx *ctx) {
  u16 lo = stack_pop();
  emu_cycle(1);
  u16 hi = stack_pop();
  emu_cycle(1);

  if (ctx->cur_instr->reg_1 == reg_type::RT_AF) {
    cpu_set_reg(ctx->cur_instr->reg_1, ((hi << 8) | lo) & 0xFFF0);
    cpu_set_flags(ctx, !!(lo & 0x80), !!(lo & 0x40), !!(lo & 0x20),
                  !!(lo & 0x10));
  } else
    cpu_set_reg(ctx->cur_instr->reg_1, ((hi << 8) | lo));
}

static void proc_push(cpu_ctx *ctx) {
  u16 hi = cpu_read_reg(ctx->cur_instr->reg_1) >> 8;
  emu_cycle(1);
  stack_push(hi);

  u16 lo = cpu_read_reg(ctx->cur_instr->reg_1);
  emu_cycle(1);
  stack_push(lo);

  emu_cycle(1);
}

static void proc_and(cpu_ctx *ctx) {
  ctx->cpu_regs.a &= ctx->fetch_data;
  cpu_set_flags(ctx, ctx->cpu_regs.a == 0, 0, 1, 0);
}

static void proc_xor(cpu_ctx *ctx) {
  ctx->cpu_regs.a ^= ctx->fetch_data;
  cpu_set_flags(ctx, ctx->cpu_regs.a == 0, 0, 0, 0);
}

static void proc_or(cpu_ctx *ctx) {
  ctx->cpu_regs.a |= ctx->fetch_data;
  cpu_set_flags(ctx, ctx->cpu_regs.a == 0, 0, 0, 0);
}

static void proc_cp(cpu_ctx *ctx) {
  int val = ctx->cpu_regs.a - ctx->fetch_data;
  cpu_set_flags(ctx, val == 0, 1,
                (ctx->cpu_regs.a & 0xF) < (ctx->fetch_data & 0xF),
                ctx->cpu_regs.a < (val & 0xFF));
}

static void proc_inc(cpu_ctx *ctx) {
  u16 value = cpu_read_reg(ctx->cur_instr->reg_1) + 1;

  if (is_16_bit(ctx->cur_instr->reg_1))
    emu_cycle(1);

  // Set value
  if (ctx->cur_instr->reg_1 == reg_type::RT_HL && ctx->dest_is_mem) {
    value = bus_read(cpu_read_reg(ctx->cur_instr->reg_1)) + 1;
    bus_write(cpu_read_reg(ctx->cur_instr->reg_1), value);
  } else
    cpu_set_reg(ctx->cur_instr->reg_1, value);

  // Set flag
  if ((ctx->cur_opcode & 0x3) != 0x3)
    cpu_set_flags(ctx, (value & 0xFF) == 0, 0, ((value - 1) & 0xF) + 1 > 0xF,
                  -1);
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
  if ((ctx->cur_opcode & 0xB) != 0xB)
    cpu_set_flags(ctx, (value & 0xFF) == 0, 1, ((value + 1) & 0xF) == 0, -1);
}

static void proc_add(cpu_ctx *ctx) {
  u32 value = cpu_read_reg(ctx->cur_instr->reg_1) + ctx->fetch_data;
  int z = static_cast<u8>(value) == 0;
  int h =
      (cpu_read_reg(ctx->cur_instr->reg_1) & 0xF) + (ctx->fetch_data & 0xF) >
      0xF;
  int c = value > 0xFF;

  if (is_16_bit(ctx->cur_instr->reg_1)) {
    emu_cycle(1);
    if (ctx->cur_instr->reg_1 == reg_type::RT_SP) {
      // SP reg
      value = cpu_read_reg(ctx->cur_instr->reg_1) +
              static_cast<s8>(ctx->fetch_data);

      z = 0;
      log_file << std::format("SP: {:04X}, fetch data: {:04X}\n",
                              cpu_read_reg(ctx->cur_instr->reg_1),
                              ctx->fetch_data);
      h = ((cpu_read_reg(ctx->cur_instr->reg_1) & 0xF) +
           (ctx->fetch_data & 0xF)) > 0xF;
      c = ((cpu_read_reg(ctx->cur_instr->reg_1) & 0xFF) +
           (ctx->fetch_data & 0xFF)) > 0xFF;
    } else {
      z = -1;
      h = (cpu_read_reg(ctx->cur_instr->reg_1) & 0xFFF) +
              (ctx->fetch_data & 0xFFF) >
          0xFFF;
      c = (cpu_read_reg(ctx->cur_instr->reg_1) & 0xFFFF) +
              (ctx->fetch_data & 0xFFFF) >
          0xFFFF;
    }
  }

  cpu_set_reg(ctx->cur_instr->reg_1, value);
  cpu_set_flags(ctx, z, 0, h, c);
}

static void proc_adc(cpu_ctx *ctx) {
  u16 a = ctx->cpu_regs.a;
  u16 u = ctx->fetch_data;
  u16 c = CPU_FLAG_C(ctx);

  ctx->cpu_regs.a = static_cast<u8>(a + u + c);

  cpu_set_flags(ctx, ctx->cpu_regs.a == 0, 0, (a & 0xF) + (u & 0xF) + c > 0xF,
                a + u + c > 0xFF);
}

static void proc_sub(cpu_ctx *ctx) {
  u8 value =
      cpu_read_reg(ctx->cur_instr->reg_1) - static_cast<s8>(ctx->fetch_data);
  int z = value == 0;
  int h = (cpu_read_reg(ctx->cur_instr->reg_1) & 0xF) < (value & 0xF);
  int c = cpu_read_reg(ctx->cur_instr->reg_1) < value;

  cpu_set_reg(ctx->cur_instr->reg_1, value);
  if (ctx->cur_instr->reg_2 == reg_type::RT_A)
    cpu_set_flags(ctx, 1, 1, 0, 0);
  else
    cpu_set_flags(ctx, z, 1, h, c);
}

static void proc_sbc(cpu_ctx *ctx) {
  u8 value = ctx->fetch_data + CPU_FLAG_C(ctx);

  int z = (cpu_read_reg(ctx->cur_instr->reg_1) - value) == 0;
  int h = (cpu_read_reg(ctx->cur_instr->reg_1) & 0xF) -
              (ctx->fetch_data & 0xF) - CPU_FLAG_C(ctx) <
          0;
  int c = cpu_read_reg(ctx->cur_instr->reg_1) - (ctx->fetch_data & 0xFF) -
              CPU_FLAG_C(ctx) <
          0;

  cpu_set_reg(ctx->cur_instr->reg_1,
              cpu_read_reg(ctx->cur_instr->reg_1) - value);
  cpu_set_flags(ctx, z, 1, h, c);
}

static void proc_daa(cpu_ctx *ctx) {
  u8 u = 0;
  int fc = 0;

  if (CPU_FLAG_H(ctx) || (!CPU_FLAG_N(ctx) && (ctx->cpu_regs.a & 0xF) > 9))
    u = 6;

  if (CPU_FLAG_C(ctx) || (!CPU_FLAG_N(ctx) && ctx->cpu_regs.a > 0x99)) {
    u |= 0x60;
    fc = 1;
  }

  ctx->cpu_regs.a += CPU_FLAG_N(ctx) ? -u : u;
  cpu_set_flags(ctx, ctx->cpu_regs.a == 0, -1, 0, fc);
}

static void proc_cpl(cpu_ctx *ctx) {
  ctx->cpu_regs.a = ~ctx->cpu_regs.a;
  cpu_set_flags(ctx, -1, 1, 1, -1);
}

static void proc_scf(cpu_ctx *ctx) { cpu_set_flags(ctx, -1, 0, 0, 1); }

static void proc_ccf(cpu_ctx *ctx) {
  cpu_set_flags(ctx, -1, 0, 0, CPU_FLAG_C(ctx) ^ 1);
}

// Processes CPU instructions
static constexpr auto processors = [] {
  std::array<IN_PROC, static_cast<int>(in_type::COUNT)> arr{};

  arr[static_cast<int>(in_type::IN_NONE)] = proc_none;
  arr[static_cast<int>(in_type::IN_NOP)] = proc_nop;
  arr[static_cast<int>(in_type::IN_CB)] = proc_cb;
  arr[static_cast<int>(in_type::IN_RLCA)] = proc_rlca;
  arr[static_cast<int>(in_type::IN_RRCA)] = proc_rrca;
  arr[static_cast<int>(in_type::IN_RLA)] = proc_rla;
  arr[static_cast<int>(in_type::IN_RRA)] = proc_rra;
  arr[static_cast<int>(in_type::IN_DI)] = proc_di;
  arr[static_cast<int>(in_type::IN_EI)] = proc_ei;
  arr[static_cast<int>(in_type::IN_HALT)] = proc_halt;
  arr[static_cast<int>(in_type::IN_STOP)] = proc_stop;
  arr[static_cast<int>(in_type::IN_LD)] = proc_ld;
  arr[static_cast<int>(in_type::IN_LDH)] = proc_ldh;
  arr[static_cast<int>(in_type::IN_JP)] = proc_jp;
  arr[static_cast<int>(in_type::IN_JR)] = proc_jr;
  arr[static_cast<int>(in_type::IN_CALL)] = proc_call;
  arr[static_cast<int>(in_type::IN_RST)] = proc_rst;
  arr[static_cast<int>(in_type::IN_RET)] = proc_ret;
  arr[static_cast<int>(in_type::IN_RETI)] = proc_reti;
  arr[static_cast<int>(in_type::IN_POP)] = proc_pop;
  arr[static_cast<int>(in_type::IN_PUSH)] = proc_push;
  arr[static_cast<int>(in_type::IN_AND)] = proc_and;
  arr[static_cast<int>(in_type::IN_XOR)] = proc_xor;
  arr[static_cast<int>(in_type::IN_OR)] = proc_or;
  arr[static_cast<int>(in_type::IN_CP)] = proc_cp;
  arr[static_cast<int>(in_type::IN_INC)] = proc_inc;
  arr[static_cast<int>(in_type::IN_DEC)] = proc_dec;
  arr[static_cast<int>(in_type::IN_ADD)] = proc_add;
  arr[static_cast<int>(in_type::IN_ADC)] = proc_adc;
  arr[static_cast<int>(in_type::IN_SUB)] = proc_sub;
  arr[static_cast<int>(in_type::IN_SBC)] = proc_sbc;
  arr[static_cast<int>(in_type::IN_DAA)] = proc_daa;
  arr[static_cast<int>(in_type::IN_CPL)] = proc_cpl;
  arr[static_cast<int>(in_type::IN_SCF)] = proc_scf;
  arr[static_cast<int>(in_type::IN_CCF)] = proc_ccf;

  return arr;
}();

IN_PROC inst_get_processor(in_type type) {
  return processors[static_cast<int>(type)];
}
