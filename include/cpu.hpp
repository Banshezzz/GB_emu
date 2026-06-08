#pragma once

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
  u16 fetch_data;
  u16 mem_dest;
  bool dest_is_mem;
  u8 cur_opcode;
  const instruction *cur_instr;

  bool halted;
  bool stepping;
  bool int_master_enabled;
  u8 ie_register;
};

void cpu_init();

bool cpu_step();

void fetch_data();

cpu_register *cpu_get_reg();

u16 cpu_read_reg(reg_type rt);

u8 cpu_read_ie_reg();

void cpu_set_reg(reg_type rt, u16 val);

void cpu_set_ie_reg(u8 val);

using IN_PROC = void (*)(cpu_ctx *);

IN_PROC inst_get_processor(in_type type);

inline bool CPU_FLAG_Z(cpu_ctx *ctx) { return BIT(ctx->cpu_regs.f, 7); }

inline int CPU_FLAG_C(cpu_ctx *ctx) { return BIT(ctx->cpu_regs.f, 4); };