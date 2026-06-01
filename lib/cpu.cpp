#include <format>
#include <iostream>

#include <bus.hpp>
#include <cpu.hpp>
#include <emu.hpp>
#include <instruction.hpp>

cpu_ctx ctx{};

void cpu_init() {
  ctx.cpu_regs.pc = 0x100;
  ctx.cpu_regs.a = 0x01;
}

static void fetch_instruction() {
  ctx.cur_opcode = bus_read(ctx.cpu_regs.pc++);
  ctx.cur_instr = instruction_by_opcode(ctx.cur_opcode);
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
    std::cout << std::format("UNKOWN ADDRESSING MODE: {} ({:02X})",
                             static_cast<int>(ctx.cur_instr->mode),
                             ctx.cur_opcode);
    exit(-7);
  }
};

static void execute() {
  IN_PROC proc = inst_get_processor(ctx.cur_instr->type);

  if (!proc)
    no_impl();
  proc(&ctx);
};

bool cpu_step() {
  if (!ctx.halted) {
    fetch_instruction();

    // if (ctx.cur_instr == NULL) {
    //   std::cout << std::format("UNKOWN OPCODE: {:02X}", ctx.cur_opcode);
    //   exit(-7);
    // }

    std::cout << std::format(
        "{:04X}: {:<7s} ({:02X} {:02X} {:02X}) | A: {:02X} B: {:02X} C: {:02X} "
        "F: {:02X}"
        "|\n",
        ctx.cpu_regs.pc - 1, inst_name(ctx.cur_instr->type), ctx.cur_opcode,
        bus_read(ctx.cpu_regs.pc), bus_read(ctx.cpu_regs.pc + 1),
        ctx.cpu_regs.a, ctx.cpu_regs.b, ctx.cpu_regs.c, ctx.cpu_regs.f);

    fetch_data();
    execute();
  }

  return true;
}
