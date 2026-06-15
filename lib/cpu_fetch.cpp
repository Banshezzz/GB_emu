#include <bus.hpp>
#include <cpu.hpp>
#include <emu.hpp>

#include <format>

extern cpu_ctx ctx;

void fetch_data() {
  ctx.mem_dest = 0;
  ctx.dest_is_mem = false;

  switch (ctx.cur_instr->mode) {
  case addr_mode::AM_IMP:
    return;
  case addr_mode::AM_R:
    ctx.fetch_data = cpu_read_reg(ctx.cur_instr->reg_1);
    return;
  case addr_mode::AM_R_R:
    ctx.fetch_data = cpu_read_reg(ctx.cur_instr->reg_2);
    return;
  case addr_mode::AM_R_D8:
    ctx.fetch_data = bus_read(ctx.cpu_regs.pc);
    emu_cycle(1);
    ctx.cpu_regs.pc++;
    return;
  case addr_mode::AM_D16:
  case addr_mode::AM_R_D16: {
    u16 lo = bus_read(ctx.cpu_regs.pc);
    emu_cycle(1);
    u16 hi = bus_read(ctx.cpu_regs.pc + 1);
    emu_cycle(1);

    ctx.fetch_data = lo | (hi << 8);
    ctx.cpu_regs.pc += 2;
    return;
  }
  case addr_mode::AM_MR_R: {
    ctx.fetch_data = cpu_read_reg(ctx.cur_instr->reg_2);
    ctx.mem_dest = cpu_read_reg(ctx.cur_instr->reg_1);
    ctx.dest_is_mem = true;

    if (ctx.cur_instr->reg_1 == reg_type::RT_C)
      ctx.mem_dest |= 0xFF00;

    return;
  }
  case addr_mode::AM_R_MR: {
    u16 address = cpu_read_reg(ctx.cur_instr->reg_2);

    if (ctx.cur_instr->reg_2 == reg_type::RT_C)
      address |= 0xFF00;

    ctx.fetch_data = bus_read(address);
    emu_cycle(1);
    return;
  }
  case addr_mode::AM_R_HLI: {
    ctx.fetch_data = bus_read(cpu_read_reg(ctx.cur_instr->reg_2));
    emu_cycle(1);

    cpu_set_reg(reg_type::RT_HL, cpu_read_reg(reg_type::RT_HL) + 1);
    return;
  }
  case addr_mode::AM_R_HLD: {
    ctx.fetch_data = bus_read(cpu_read_reg(ctx.cur_instr->reg_2));
    emu_cycle(1);

    cpu_set_reg(reg_type::RT_HL, cpu_read_reg(reg_type::RT_HL) - 1);
    return;
  }
  case addr_mode::AM_HLI_R: {
    ctx.fetch_data = cpu_read_reg(ctx.cur_instr->reg_2);
    ctx.mem_dest = cpu_read_reg(ctx.cur_instr->reg_1);
    ctx.dest_is_mem = true;

    cpu_set_reg(reg_type::RT_HL, cpu_read_reg(reg_type::RT_HL) + 1);
    return;
  }
  case addr_mode::AM_HLD_R: {
    ctx.fetch_data = cpu_read_reg(ctx.cur_instr->reg_2);
    ctx.mem_dest = cpu_read_reg(ctx.cur_instr->reg_1);
    ctx.dest_is_mem = true;

    cpu_set_reg(reg_type::RT_HL, cpu_read_reg(reg_type::RT_HL) - 1);
    return;
  }
  case addr_mode::AM_R_A8: {
    u16 address = bus_read(ctx.cpu_regs.pc) | 0xFF00;
    emu_cycle(1);
    ctx.fetch_data = bus_read(address);
    emu_cycle(1);
    ctx.cpu_regs.pc++;

    return;
  }
  case addr_mode::AM_A8_R: {
    ctx.mem_dest = bus_read(ctx.cpu_regs.pc) | 0xFF00;
    emu_cycle(1);
    ctx.fetch_data = cpu_read_reg(ctx.cur_instr->reg_2);
    emu_cycle(1);

    ctx.dest_is_mem = true;
    ctx.cpu_regs.pc++;

    return;
  }
  case addr_mode::AM_HL_SPR: {
    ctx.fetch_data = bus_read(ctx.cpu_regs.pc);
    emu_cycle(1);

    ctx.cpu_regs.pc++;

    return;
  }
  case addr_mode::AM_D8: {
    ctx.fetch_data = bus_read(ctx.cpu_regs.pc);
    emu_cycle(1);

    ctx.cpu_regs.pc++;

    return;
  }
  case addr_mode::AM_A16_R:
  case addr_mode::AM_D16_R: {
    u16 lo = bus_read(ctx.cpu_regs.pc);
    emu_cycle(1);
    u16 hi = bus_read(ctx.cpu_regs.pc + 1);
    emu_cycle(1);

    ctx.mem_dest = lo | (hi << 8);
    ctx.dest_is_mem = true;
    ctx.fetch_data = cpu_read_reg(ctx.cur_instr->reg_2);
    ctx.cpu_regs.pc += 2;
    return;
  }
  case addr_mode::AM_MR_D8: {
    ctx.fetch_data = bus_read(ctx.cpu_regs.pc);
    emu_cycle(1);

    ctx.mem_dest = cpu_read_reg(ctx.cur_instr->reg_1);
    ctx.dest_is_mem = true;
    ctx.cpu_regs.pc++;
    return;
  }
  case addr_mode::AM_MR: {
    ctx.mem_dest = bus_read(ctx.cpu_regs.pc);
    ctx.dest_is_mem = true;
    emu_cycle(1);
    ctx.fetch_data = bus_read(cpu_read_reg(ctx.cur_instr->reg_1));

    ctx.cpu_regs.pc++;
    return;
  }
  case addr_mode::AM_R_A16: {
    u16 lo = bus_read(ctx.cpu_regs.pc);
    emu_cycle(1);
    u16 hi = bus_read(ctx.cpu_regs.pc + 1);
    emu_cycle(1);

    ctx.fetch_data = bus_read(lo | (hi << 8));
    emu_cycle(1);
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