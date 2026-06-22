#include <dma.hpp>
#include <lcd.hpp>
#include <ppu.hpp>

static lcd_ctx ctx;

void lcd_init() {
  ctx.lcdc = 0x91;
  ctx.lcd_scroll_X = 0;
  ctx.lcd_scroll_Y = 0;
  ctx.ly = 0;
  ctx.lyc = 0;
  ctx.bg_palette = 0xFC;
  ctx.obj_palette[0] = 0xFF;
  ctx.obj_palette[1] = 0xFF;
  ctx.win_y = 0;
  ctx.win_x = 0;

  for (int i = 0; i < 4; i++) {
    ctx.bg_colors[i] = colors_default[i];
    ctx.sp1_colors[i] = colors_default[i];
    ctx.sp2_colors[i] = colors_default[i];
  }
}

u8 lcd_read(u16 address) {
  address -= 0xFF40;
  u8 *p = reinterpret_cast<u8 *>(&ctx);

  return p[address];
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
  u8 *p = reinterpret_cast<u8 *>(&ctx);

  p[address] = value;

  if (address == 6)
    // 0xFF46
    dma_start(value);
  else if (address == 7)
    // 0xFF47
    update_palette(value, 0);
  else if (address == 8)
    // 0xFF48
    update_palette(value & 0b11111100, 1);
  else if (address == 9)
    // 0xFF49
    update_palette(value & 0b11111100, 2);
};

lcd_ctx *lcd_get_context() { return &ctx; }