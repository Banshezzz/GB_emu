#include <lcd.hpp>
#include <ppu.hpp>
#include <ppu_sm.hpp>

#include <format>
#include <ostream>

static ppu_ctx ctx{0};

void ppu_init() {
  ctx.current_frame = 0;
  ctx.line_ticks = 0;
  ctx.video_buffer.fill(0);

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

  u8 *p = reinterpret_cast<u8 *>(ctx.oam_ram.data());
  return p[address];
}

void oam_write(u16 address, u8 value) {
  if (address >= 0xA0) {
    std::cout << std::format("INVALID OAM write address: {:04X}\n",
                             address + 0xFE00);
    exit(-1);
  }

  u8 *p = reinterpret_cast<u8 *>(ctx.oam_ram.data());
  p[address] = value;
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