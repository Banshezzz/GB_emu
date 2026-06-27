#include <bus.hpp>
#include <cpu.hpp>
#include <lcd.hpp>
#include <ppu.hpp>

#include <format>

void pixel_fifo_push(u32 color) {
  FIFO &pixel_fifo = ppu_get_context()->fifo_ctx.pixel_fifo;

  pixel_fifo.data[pixel_fifo.tail] = color;
  pixel_fifo.tail = (pixel_fifo.tail + 1) % 16;
  pixel_fifo.size++;
};

u32 pixel_fifo_pop() {
  FIFO &pixel_fifo = ppu_get_context()->fifo_ctx.pixel_fifo;

  u32 value = pixel_fifo.data[pixel_fifo.head];
  pixel_fifo.head = (pixel_fifo.head + 1) % 16;
  pixel_fifo.size--;

  return value;
};

u32 fetch_sprite_pixel(u32 color, u8 bg_color) {
  FIFO_context &fifo_ctx = ppu_get_context()->fifo_ctx;
  ppu_ctx &ppu_ctx = *ppu_get_context();

  // Check for the sprite in the current pixel x
  for (int i = 0; i < fifo_ctx.fetched_entries_count; i++) {
    int sprite_x = ppu_ctx.fifo_ctx.fetched_entries[i].x - 8 +
                   (lcd_get_context()->lcd_scroll_X % 8);
    int offset = fifo_ctx.fifo_x - sprite_x;

    if (offset < 0 || offset > 7)
      // out of bound
      continue;

    int bit = 7 - offset;

    if (fifo_ctx.fetched_entries[i].f_x_flip)
      bit = offset;

    u8 lo = !!(fifo_ctx.fetch_entry_data[i * 2] & (1 << bit));
    u8 hi = !!(fifo_ctx.fetch_entry_data[(i * 2) + 1] & (1 << bit));
    u8 color_index = (hi << 1) | lo;

    bool bgp = fifo_ctx.fetched_entries[i].f_piority;

    if (!color_index)
      // sprite is transparent
      break;
    ;

    if (!bgp || bg_color == 0) {
      color = fifo_ctx.fetched_entries[i].f_dmg_pn
                  ? lcd_get_context()->sp2_colors[color_index]
                  : lcd_get_context()->sp1_colors[color_index];
      break;
    }
  }

  return color;
}

bool pipeline_fifo_add() {
  FIFO_context &fifo_ctx = ppu_get_context()->fifo_ctx;
  lcd_ctx &lcd_ctx = *lcd_get_context();

  if (fifo_ctx.pixel_fifo.size >= 16) {
    return false;
  }

  for (int bit = 7; bit >= 0; bit--) {
    u8 lo = (fifo_ctx.bgw_fetch_data[1] >> bit) & 1;
    u8 hi = (fifo_ctx.bgw_fetch_data[2] >> bit) & 1;
    u32 color = lcd_ctx.bg_colors[(hi << 1) | lo];

    if (!LCDC_BGW_ENABLE())
      color = lcd_ctx.bg_colors[0];

    if (LCDC_OBJ_ENABLE())
      color = fetch_sprite_pixel(color, (hi << 1) | lo);

    fifo_ctx.fifo_x++;
    pixel_fifo_push(color);
  }

  return true;
}

void pipeline_fetch_sprite() {
  FIFO_context &fifo_ctx = ppu_get_context()->fifo_ctx;
  lcd_ctx &lcd_ctx = *lcd_get_context();

  for (int i = 0; i < fifo_ctx.line_sprites_count; i++) {
    oam_entry &le = fifo_ctx.line_sprites[i];
    int sprite_x = (le.x - 8) + (lcd_ctx.lcd_scroll_X % 8);

    if ((sprite_x >= fifo_ctx.fetch_x && sprite_x < (fifo_ctx.fetch_x + 8)) ||
        ((sprite_x + 8) >= fifo_ctx.fetch_x &&
         (sprite_x + 8) < (fifo_ctx.fetch_x + 8)))
      fifo_ctx.fetched_entries[fifo_ctx.fetched_entries_count++] = le;

    if (fifo_ctx.fetched_entries_count >= 3) {
      // Check maximun 3 sprites per tile
      break;
    }
  }
}

void pipeline_fetch_sprite_data(u8 offset) {
  FIFO_context &fifo_ctx = ppu_get_context()->fifo_ctx;
  int cur_y = lcd_get_context()->ly;
  int sprite_height = LCDC_OBJ_SIZE();

  for (int i = 0; i < fifo_ctx.fetched_entries_count; i++) {
    // Find which row of the sprite
    u8 tile_y = (cur_y - (fifo_ctx.fetched_entries[i].y - 16)) * 2;

    if (fifo_ctx.fetched_entries[i].f_y_flip) {
      // flipped upside down
      tile_y = ((sprite_height * 2) - 2) - tile_y;
    }

    u8 tile_index = fifo_ctx.fetched_entries[i].tile;

    if (sprite_height == 16)
      tile_index &= ~(1); // remove last bit...

    fifo_ctx.fetch_entry_data[(i * 2) + offset] =
        bus_read(0x8000 + (tile_index * 16) + tile_y + offset);
  }
}

void pipeline_fetch() {
  FIFO_context &fifo_ctx = ppu_get_context()->fifo_ctx;

  switch (fifo_ctx.cur_fetch_state) {
  case fetch_state::FS_TILE: {
    fifo_ctx.fetched_entries_count = 0;

    // BGW
    if (LCDC_BGW_ENABLE()) {
      fifo_ctx.bgw_fetch_data[0] =
          bus_read(LCDC_BG_MAP_AREA() + (fifo_ctx.map_x / 8) +
                   ((fifo_ctx.map_y / 8) * 32));

      if (LCDC_BGW_DATA_AREA() == 0x8800) {
        fifo_ctx.bgw_fetch_data[0] += 128;
      }
    }

    // OBJ
    if (LCDC_OBJ_ENABLE() && fifo_ctx.line_sprites_count > 0) {
      pipeline_fetch_sprite();
    }

    fifo_ctx.cur_fetch_state = fetch_state::FS_TILE_LOW;
    fifo_ctx.fetch_x += 8;
    break;
  }
  case fetch_state::FS_TILE_LOW: {
    fifo_ctx.bgw_fetch_data[1] =
        bus_read(LCDC_BGW_DATA_AREA() + (fifo_ctx.bgw_fetch_data[0] * 16) +
                 fifo_ctx.tile_y);
    pipeline_fetch_sprite_data(0);

    fifo_ctx.cur_fetch_state = fetch_state::FS_TILE_HIGH;
    break;
  }
  case fetch_state::FS_TILE_HIGH: {
    fifo_ctx.bgw_fetch_data[2] =
        bus_read(LCDC_BGW_DATA_AREA() + (fifo_ctx.bgw_fetch_data[0] * 16) +
                 fifo_ctx.tile_y + 1);
    pipeline_fetch_sprite_data(1);

    fifo_ctx.cur_fetch_state = fetch_state::FS_SLEEP;
    break;
  }
  case fetch_state::FS_SLEEP: {
    fifo_ctx.cur_fetch_state = FS_PUSH;
    break;
  }
  case fetch_state::FS_PUSH: {
    if (pipeline_fifo_add()) {
      fifo_ctx.cur_fetch_state = FS_TILE;
      break;
    }
  }
  }
}

// Output pixels into framebuffer
void pipeline_output_pixel() {
  ppu_ctx &ppu_ctx = *ppu_get_context();
  FIFO_context &fifo_ctx = ppu_get_context()->fifo_ctx;
  lcd_ctx &lcd_ctx = *lcd_get_context();

  if (fifo_ctx.pixel_fifo.size > 8) {
    u32 pixel_data = pixel_fifo_pop();

    if (fifo_ctx.line_x >= (lcd_ctx.lcd_scroll_X % 8)) {
      ppu_ctx.video_buffer[fifo_ctx.pushed_x + (lcd_ctx.ly * XRES)] =
          pixel_data;

      ppu_ctx.fifo_ctx.pushed_x++;
    }

    fifo_ctx.line_x++;
  }
}

void pipeline_process() {
  ppu_ctx &ppu_ctx = *ppu_get_context();
  FIFO_context &fifo_ctx = ppu_get_context()->fifo_ctx;
  lcd_ctx &lcd_ctx = *lcd_get_context();

  fifo_ctx.map_y = (lcd_ctx.ly + lcd_ctx.lcd_scroll_Y);
  fifo_ctx.map_x = (fifo_ctx.fetch_x + lcd_ctx.lcd_scroll_X);
  fifo_ctx.tile_y = (fifo_ctx.map_y % 8) * 2;

  if (!(ppu_ctx.line_ticks & 1)) {
    pipeline_fetch();
  }
  pipeline_output_pixel();
}

void pipeline_fifo_reset() {
  FIFO_context &fifo_ctx = ppu_get_context()->fifo_ctx;

  while (fifo_ctx.pixel_fifo.size) {
    pixel_fifo_pop();
  }
  fifo_ctx.pixel_fifo.head = 0;
  fifo_ctx.pixel_fifo.tail = 0;
}