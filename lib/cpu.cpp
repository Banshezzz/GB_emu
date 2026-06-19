#include <format>
#include <iostream>

#include <bus.hpp>
#include <cpu.hpp>
#include <dbg.hpp>
#include <emu.hpp>
#include <instruction.hpp>
#include <interrupts.hpp>
#include <timer.hpp>

cpu_ctx ctx{};
std::string inst;
std::string flags;

void cpu_init() {
  ctx.cpu_regs.pc = 0x100;
  ctx.cpu_regs.sp = 0xFFFE;
  ctx.cpu_regs.a = 0x01;
  ctx.cpu_regs.f = 0xB0;
  ctx.cpu_regs.b = 0x00;
  ctx.cpu_regs.c = 0x13;
  ctx.cpu_regs.d = 0x00;
  ctx.cpu_regs.e = 0xd8;
  ctx.cpu_regs.h = 0x01;
  ctx.cpu_regs.l = 0x4d;
  ctx.ie_register = 0;
  ctx.int_flags = 0;
  ctx.ime = false;
  ctx.enabling_ime = false;
  ctx.starting_iterrupt = false;
  timer_get_context()->div = 0xABCC;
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
  // if (emu_get_context()->ticks > 0x04900000)
  //   exit(-2);
  if (!ctx.halted) {
    u16 pc = ctx.cpu_regs.pc;
    u16 old_h = ctx.cpu_regs.h;
    u16 old_l = ctx.cpu_regs.l;

    fetch_instruction();
    emu_cycle(1);
    fetch_data();

    // inst_to_str(&ctx, inst);
    // flags = std::format("{}{}{}{}", ctx.cpu_regs.f & (1 << 7) ? 'Z' : '-',
    //                     ctx.cpu_regs.f & (1 << 6) ? 'N' : '-',
    //                     ctx.cpu_regs.f & (1 << 5) ? 'H' : '-',
    //                     ctx.cpu_regs.f & (1 << 4) ? 'C' : '-');

    // log_file << std::format(
    //     "{:08X} - {:04X}: {:<12s} ({:02X} {:02X} {:02X}) | A: {:02X} F: {} "
    //     "BC: "
    //     "{:02X}{:02X} DE: {:02X}{:02X} HL: {:02X}{:02X} | SP: {:02X} "
    //     "|\n",
    //     emu_get_context()->ticks, pc, inst, ctx.cur_opcode, bus_read(pc + 1),
    //     bus_read(pc + 2), ctx.cpu_regs.a, flags, ctx.cpu_regs.b,
    //     ctx.cpu_regs.c, ctx.cpu_regs.d, ctx.cpu_regs.e, old_h, old_l,
    //     ctx.cpu_regs.sp);

    // GameBoy doctor test log
    if (!ctx.starting_iterrupt)
      log_file_test << std::format(
          "A:{:02X} F:{:02X} B:{:02X} C:{:02X} D:{:02X} "
          "E:{:02X} H:{:02X} L:{:02X} SP:{:04X} "
          "PC:{:04X} PCMEM:{:02X},{:02X},{:02X},{:02X}\n",
          ctx.cpu_regs.a, ctx.cpu_regs.f, ctx.cpu_regs.b, ctx.cpu_regs.c,
          ctx.cpu_regs.d, ctx.cpu_regs.e, old_h, old_l, ctx.cpu_regs.sp, pc,
          ctx.cur_opcode, bus_read(pc + 1), bus_read(pc + 2), bus_read(pc + 3));
    else
      ctx.starting_iterrupt = false;

    dbg_update();
    dbg_print();
    execute();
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

void cpu_set_int_flags(u8 val) { ctx.int_flags = val; };

void cpu_set_ie_reg(u8 val) { ctx.ie_register = val; };
