#pragma once

#include <array>

#include <common.hpp>

static constexpr int LINES_PER_FRAME = 154;
static constexpr int TICKS_PER_LINE = 456;
static constexpr int YRES = 144;
static constexpr int XRES = 160;

struct oam_entry {
  u8 y;
  u8 x;
  u8 tile;

  unsigned f_cgb_pn : 3;
  unsigned f_cgb_vram : 1;
  unsigned f_dmg_pn : 1;
  unsigned f_x_flip : 1;
  unsigned f_y_flip : 1;
  unsigned f_piority : 1;
};

struct ppu_ctx {
  std::array<oam_entry, 40> oam_ram;
  std::array<u8, 0x2000> vram;

  u32 current_frame;
  u32 line_ticks;
  std::array<u32, YRES * XRES> video_buffer;
};

void ppu_init();

void ppu_tick();

u8 ppu_oam_read(u16 address);

void oam_write(u16 address, u8 value);

void ppu_oam_write(u16 address, u8 value);

u8 ppu_vram_read(u16 address);

void ppu_vram_write(u16 address, u8 value);

ppu_ctx *ppu_get_context();
