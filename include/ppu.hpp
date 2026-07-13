#pragma once

#include <array>

#include <common.hpp>

static constexpr int LINES_PER_FRAME = 154;
static constexpr int TICKS_PER_LINE = 456;
static constexpr int YRES = 144;
static constexpr int XRES = 160;

enum fetch_state {
  FS_TILE,
  FS_TILE_LOW,
  FS_TILE_HIGH,
  FS_SLEEP,
  FS_PUSH,
};

struct FIFO {
  std::array<u32, 16> data;
  u8 head{0};
  u8 tail{0};
  u8 size{0};
};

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

struct FIFO_context {
  // --- Pixels FIFO ---

  // Background/Window FIFO
  FIFO pixel_fifo;
  // Counts every pixel the pipeline attempts to output on the current scanline,
  // including the ones discarded
  u8 line_x{0};
  // Counts only the pixels actually written into video_buffer
  u8 pushed_x{0};
  // Counts only the pixels actually written into pixel fifo
  u8 fifo_x{0};
  // Track the current fetcher position
  u8 fetch_x{0};

  // ---  Fetcher ---

  fetch_state cur_fetch_state = fetch_state::FS_TILE;
  // Stores tile data fetched in 3 steps :
  // [0] = tile ID (from tile map)
  // [1] = tile data low byte  (from tile VRAM)
  // [2] = tile data high byte (from tile VRAM)
  std::array<u8, 3> bgw_fetch_data;
  // Current Y position within the tile map, accounting for scroll (SCY + LY)
  u8 map_y;
  // Current X position within the tile map, accounting for scroll (SCX + fetch
  // step)
  u8 map_x;
  // Byte offset into current tile row (map_y % 8) * 2, range 0-14 even
  u8 tile_y;
};

struct ppu_ctx {
  std::array<oam_entry, 40> oam_ram;
  std::array<u8, 0x2000> vram;

  // --- OAM FIFO ---

  std::array<oam_entry, 10> line_sprites;
  std::array<oam_entry, 3> fetched_entries;
  // Sprite pixel data for up to 3 fetched sprites, 2 bytes each (low + high
  // tile data), hence 6 bytes
  std::array<u8, 6> fetch_entry_data;
  u8 line_sprites_count{0};
  u8 fetched_entries_count{0};

  //

  FIFO_context fifo_ctx;
  u8 line_window{0};

  u32 current_frame{0};
  u32 line_ticks{0};
  std::array<u32, YRES * XRES> video_buffer{0};
};

void ppu_init();

void ppu_tick();

u8 ppu_oam_read(u16 address);

void oam_write(u16 address, u8 value);

void ppu_oam_write(u16 address, u8 value);

u8 ppu_vram_read(u16 address);

void ppu_vram_write(u16 address, u8 value);

u32 pixel_fifo_pop();

void pixel_fifo_push(u32 color);

bool window_visible();

void pipeline_process();

void pipeline_fifo_reset();

ppu_ctx *ppu_get_context();
