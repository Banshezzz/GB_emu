#include <dma.hpp>
#include <lcd.hpp>
#include <ppu.hpp>

static lcd_ctx ctx;

void lcd_init() {
  for (int i = 0; i < 4; i++) {
    ctx.bg_colors[i] = colors_default[i];
    ctx.sp1_colors[i] = colors_default[i];
    ctx.sp2_colors[i] = colors_default[i];
  }
}

u8 lcd_read(u16 address) {
  switch (address) {
  case 0xFF40:
    return ctx.lcdc;
  case 0xFF41:
    return ctx.lcds;
  case 0xFF42:
    return ctx.lcd_scroll_Y;
  case 0xFF43:
    return ctx.lcd_scroll_X;
  case 0xFF44:
    return ctx.ly;
  case 0xFF45:
    return ctx.lyc;
  case 0xFF46:
    return ctx.dma;
  case 0xFF47:
    return ctx.bg_palette;
  case 0xFF48:
    return ctx.obj_palette[0];
  case 0xFF49:
    return ctx.obj_palette[1];
  case 0xFF4A:
    return ctx.win_y;
  case 0xFF4B:
    return ctx.win_x;
  }
  return 0xFF; // unmapped
}

void update_palette(u8 palette_data, u8 palette) {
  u32 *p_colors = ctx.bg_colors.data();

  switch (palette) {
  case 1: {
    p_colors = ctx.sp1_colors.data();
    break;
  }
  case 2: {
    p_colors = ctx.sp2_colors.data();
    break;
  }
  default:
    break;
  }

  p_colors[0] = colors_default[palette_data & 0b11];
  p_colors[1] = colors_default[(palette_data >> 2) & 0b11];
  p_colors[2] = colors_default[(palette_data >> 4) & 0b11];
  p_colors[3] = colors_default[(palette_data >> 6) & 0b11];
}

void lcd_write(u16 address, u8 value) {
  address -= 0xFF40;

  switch (address) {
  case 0x00:
    ctx.lcdc = value;
    break;
  case 0x01:
    ctx.lcds = value;
    break;
  case 0x02:
    ctx.lcd_scroll_Y = value;
    break;
  case 0x03:
    ctx.lcd_scroll_X = value;
    break;
  case 0x04:
    ctx.ly = value;
    break;
  case 0x05:
    ctx.lyc = value;
    break;
  case 0x06:
    ctx.dma = value;
    dma_start(value);
    break;
  case 0x07:
    ctx.bg_palette = value;
    update_palette(value, 0);
    break;
  case 0x08:
    ctx.obj_palette[0] = value & 0b11111100;
    update_palette(value & 0b11111100, 1);
    break;
  case 0x09:
    ctx.obj_palette[1] = value & 0b11111100;
    update_palette(value & 0b11111100, 2);
    break;
  case 0x0A:
    ctx.win_y = value;
    break;
  case 0x0B:
    ctx.win_x = value;
    break;
  }
};

lcd_ctx *lcd_get_context() { return &ctx; }