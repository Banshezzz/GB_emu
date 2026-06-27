#include <lcd.hpp>
#include <ppu.hpp>
#include <ppu_sm.hpp>

#include <format>
#include <ostream>

static ppu_ctx ctx{0};

void ppu_init() {
  lcd_init();
  LCDS_SET_PPU_MODE(ppu_mode::MODE_OAM);
}

void ppu_tick() {
  ctx.line_ticks++;

  switch (LCDS_GET_PPU_MODE()) {
  case ppu_mode::MODE_OAM: {
    ppu_mode_oam();
    break;
  }
  case ppu_mode::MODE_XFER: {
    ppu_mode_xfer();
    break;
  }
  case ppu_mode::MODE_VBLANK: {
    ppu_mode_vblank();
    break;
  }
  case ppu_mode::MODE_HBLANK: {
    ppu_mode_hblank();
    break;
  }
  }
}

u8 ppu_oam_read(u16 address) {
  address -= 0xFE00;
  if (address >= 0xA0) {
    std::cout << std::format("INVALID OAM read address: {:04X}\n",
                             address + 0xFE00);
    exit(-1);
  }

  int entry_idx = address / 4;
  int byte_idx = address % 4;
  oam_entry &e = ctx.oam_ram[entry_idx];

  switch (byte_idx) {
  case 0:
    return e.y;
  case 1:
    return e.x;
  case 2:
    return e.tile;
  case 3:
    return (e.f_piority << 7) | (e.f_y_flip << 6) | (e.f_x_flip << 5) |
           (e.f_dmg_pn << 4) | (e.f_cgb_vram << 3) | (e.f_cgb_pn);
  }
  return 0xFF; // unreachable
}

void oam_write(u16 address, u8 value) {
  if (address >= 0xA0) {
    std::cout << std::format("INVALID OAM write address: {:04X}\n",
                             address + 0xFE00);
    exit(-1);
  }

  int entry_idx = address / 4;
  int byte_idx = address % 4;
  oam_entry &e = ctx.oam_ram[entry_idx];

  switch (byte_idx) {
  case 0:
    e.y = value;
    break;
  case 1:
    e.x = value;
    break;
  case 2:
    e.tile = value;
    break;
  case 3:
    e.f_piority = (value >> 7) & 1;
    e.f_y_flip = (value >> 6) & 1;
    e.f_x_flip = (value >> 5) & 1;
    e.f_dmg_pn = (value >> 4) & 1;
    e.f_cgb_vram = (value >> 3) & 1;
    e.f_cgb_pn = (value) & 0x07;
    break;
  }
}

void ppu_oam_write(u16 address, u8 value) {
  // OAM writes from instructions will calculate for offset
  oam_write(address - 0xFE00, value);
}

u8 ppu_vram_read(u16 address) {
  address -= 0x8000;
  if (address >= ctx.vram.size()) {
    std::cout << std::format("INVALID VRAM read address: {:04X}\n",
                             address + 0x8000);
    exit(-1);
  }

  return ctx.vram[address];
}

void ppu_vram_write(u16 address, u8 value) {
  address -= 0x8000;
  if (address >= ctx.vram.size()) {
    std::cout << std::format("INVALID VRAM write address: {:04X}\n",
                             address + 0x8000);
    exit(-1);
  }

  ctx.vram[address] = value;
}

ppu_ctx *ppu_get_context() { return &ctx; }