#pragma once

#include <fstream>
#include <memory>

#include <common.hpp>
#include <instruction.hpp>

struct cpu_register {
  u8 a;
  u8 f;
  u8 b;
  u8 c;
  u8 d;
  u8 e;
  u8 h;
  u8 l;
  u16 sp;
  u16 pc;
};

struct cpu_ctx {
  cpu_register cpu_regs;

  // Current fetch
  const instruction *cur_instr;
  u8 cur_opcode;
  u16 fetch_data;
  u16 mem_dest;
  bool dest_is_mem;

  bool halted;
  bool stepping;

  // --- IE --- //
  bool ime;
  // Used to stimulate ime delaying to match real iem timing
  bool enabling_ime;
  // A flag just for logging gameboy doctor
  // bool starting_iterrupt;

  u8 int_flags;
  u8 ie_register;
  // ---    --- //
};

void cpu_init();

bool cpu_step();

void fetch_data();

cpu_register *cpu_get_reg();

u8 cpu_get_int_flags();

u8 cpu_read_ie_reg();

u8 cpu_read_reg_8(reg_type rt);

u16 cpu_read_reg(reg_type rt);

void cpu_set_int_flags(u8 value);

void cpu_set_ie_reg(u8 val);

void cpu_set_reg_8(reg_type rt, u16 val);

void cpu_set_reg(reg_type rt, u16 val);

using IN_PROC = void (*)(cpu_ctx *);

IN_PROC inst_get_processor(in_type type);

inline bool CPU_FLAG_Z(cpu_ctx *ctx) { return BIT(ctx->cpu_regs.f, 7); }

inline bool CPU_FLAG_N(cpu_ctx *ctx) { return BIT(ctx->cpu_regs.f, 6); };

inline bool CPU_FLAG_H(cpu_ctx *ctx) { return BIT(ctx->cpu_regs.f, 5); };

inline bool CPU_FLAG_C(cpu_ctx *ctx) { return BIT(ctx->cpu_regs.f, 4); };

inline std::ofstream log_file("cpu.log");

inline std::ofstream log_file_test("cpu_test.log");