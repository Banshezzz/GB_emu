#include <format>
#include <iostream>

#include <bus.hpp>
#include <cpu.hpp>
#include <emu.hpp>
#include <instruction.hpp>

cpu_ctx ctx{};

void cpu_init() { ctx.cpu_regs.pc = 0x100; }

static void fetch_instruction() {
  ctx.cur_opcode = bus_read(ctx.cpu_regs.pc++);
  ctx.cur_instr = instruction_by_opcode(ctx.cur_opcode);

  if (ctx.cur_instr == NULL) {
    std::cout << std::format("UNKOWN OPCODE: {:04X}", ctx.cur_opcode);
    exit(-7);
  }
};

static void fetch_data() {
  ctx.mem_dest = 0;
  ctx.dest_is_mem = false;

  switch (ctx.cur_instr->mode) {
  case addr_mode::AM_IMP:
    return;
  case addr_mode::AM_R:
    ctx.fetch_data = cpu_read_reg(ctx.cur_instr->reg_1);
    return;
  case addr_mode::AM_R_D8:
    ctx.fetch_data = bus_read(ctx.cpu_regs.pc);
    emu_cycle(1);
    ctx.cpu_regs.pc++;
    return;
  case addr_mode::AM_D16: {
    u16 lo = bus_read(ctx.cpu_regs.pc);
    emu_cycle(1);
    u16 hi = bus_read(ctx.cpu_regs.pc + 1);
    emu_cycle(1);

    ctx.fetch_data = lo | (hi << 8);
    ctx.cpu_regs.pc += 2;
    return;
  }
  default:
    std::cout << std::format("UNKOWN ADDRESSING MODE: {} ({})",
                             static_cast<int>(ctx.cur_instr->mode),
                             ctx.cur_opcode);
    exit(-7);
  }
};

static void execute() {
  std::cout << std::format("Executing instruct: {:04X} ({:04X})\n",
                           ctx.cur_opcode, ctx.cpu_regs.pc);
  std::cout << "Not executing yet\n";
};

bool cpu_step() {
  if (!ctx.halted) {
    fetch_instruction();
    fetch_data();
    execute();
  }

  return true;
}
