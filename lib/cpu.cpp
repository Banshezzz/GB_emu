#include <format>
#include <iostream>

#include <bus.hpp>
#include <cpu.hpp>
#include <emu.hpp>
#include <instruction.hpp>
#include <interrupts.hpp>

cpu_ctx ctx{};

void cpu_init() {
  ctx.cpu_regs.pc = 0x100;
  ctx.cpu_regs.a = 0x01;
}

static void fetch_instruction() {
  ctx.cur_opcode = bus_read(ctx.cpu_regs.pc++);
  ctx.cur_instr = instruction_by_opcode(ctx.cur_opcode);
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

    std::string flags =
        std::format("{}{}{}{}", ctx.cpu_regs.f & (1 << 7) ? 'Z' : '-',
                    ctx.cpu_regs.f & (1 << 6) ? 'N' : '-',
                    ctx.cpu_regs.f & (1 << 5) ? 'H' : '-',
                    ctx.cpu_regs.f & (1 << 4) ? 'C' : '-');

    std::cout << std::format(
        "{:08X} - {:04X}: {:<7s} ({:02X} {:02X} {:02X}) | A: {:02X} F: {} "
        "BC: "
        "{:02X}{:02X} DE: {:02X}{:02X} HL: {:02X}{:02X} | SP: {:02X} "
        "|\n",
        emu_get_context()->ticks, ctx.cpu_regs.pc - 1,
        inst_name(ctx.cur_instr->type), ctx.cur_opcode,
        bus_read(ctx.cpu_regs.pc), bus_read(ctx.cpu_regs.pc + 1),
        ctx.cpu_regs.a, flags, ctx.cpu_regs.b, ctx.cpu_regs.c, ctx.cpu_regs.d,
        ctx.cpu_regs.e, ctx.cpu_regs.h, ctx.cpu_regs.l, ctx.cpu_regs.sp);

    fetch_data();
    execute();
    ctx.dest_is_mem = false;
  } else {
    emu_cycle(1);
    // HALT will wait until (IE & IF) != 0
    if (ctx.int_flags & ctx.ie_register)
      ctx.halted = false;
  }

  if (ctx.ime && (ctx.int_flags & ctx.ie_register))
    cpu_handle_interrupts(&ctx);

  if (ctx.enabling_ime)
    ctx.ime = true;

  return true;
}

u8 cpu_get_int_flags() { return ctx.int_flags; };

u8 cpu_read_ie_reg() { return ctx.ie_register; };

void cpu_set_int_flag(u8 val) { ctx.int_flags = val; };

void cpu_set_ie_reg(u8 val) { ctx.ie_register = val; };
