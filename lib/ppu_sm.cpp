#include <interrupts.hpp>
#include <lcd.hpp>
#include <ppu.hpp>
#include <ppu_sm.hpp>
#include <ui.hpp>

#include <algorithm>
#include <format>

static u32 target_frame_time = 1000 / 60;
static long prev_frame_time = 0;
static long start_timer = 0;
static long frame_count = 0;

void load_line_sprites() {
  ppu_ctx &ppu_ctx = *ppu_get_context();
  u8 sprite_size = LCDC_OBJ_SIZE();

  for (int i = 0; i < 40; i++) {
    const oam_entry &e = ppu_get_context()->oam_ram[i];

    // X = 0 means hide the sprites
    if (!e.x)
      continue;

    // Max 10 sprites per scanline
    if (ppu_ctx.line_sprites_count == 10)
      break;

    // Check if sprite is in current scaneline
    if (e.y <= (lcd_get_context()->ly + 16) &&
        ((e.y + sprite_size) > (lcd_get_context()->ly + 16))) {
      ppu_ctx.line_sprites[ppu_ctx.line_sprites_count++] = e;
    }
  }

  std::stable_sort(ppu_ctx.line_sprites.begin(),
                   ppu_ctx.line_sprites.begin() + ppu_ctx.line_sprites_count,
                   [](const oam_entry &entry_A, const oam_entry &entry_B) {
                     return entry_A.x < entry_B.x;
                   });
}

void increment_ly() {
  if (window_visible() && lcd_get_context()->ly >= lcd_get_context()->win_y &&
      lcd_get_context()->ly < lcd_get_context()->win_y + YRES)
    ppu_get_context()->line_window++;
  lcd_get_context()->ly++;

  if (lcd_get_context()->ly == lcd_get_context()->lyc) {
    LCDS_LYC_SET(1);

    if (LCDS_STAT_INT(stat_src::SS_LYC)) {
      cpu_request_interrupt(interrupt_type::IT_LCD_STAT);
    }
  } else
    LCDS_LYC_SET(0);
}

void ppu_mode_hblank() {
  if (ppu_get_context()->line_ticks >= TICKS_PER_LINE) {
    increment_ly();

    if (lcd_get_context()->ly >= YRES) {
      LCDS_SET_PPU_MODE(ppu_mode::MODE_VBLANK);

      cpu_request_interrupt(interrupt_type::IT_VBLANK);

      if (LCDS_STAT_INT(stat_src::SS_VBLANK)) {
        cpu_request_interrupt(interrupt_type::IT_LCD_STAT);
      }

      ppu_get_context()->current_frame++;

      // calc FPS...
      u32 end = get_ticks();
      u32 frame_time = end - prev_frame_time;

      if (frame_time < target_frame_time) {
        delay(target_frame_time - frame_time);
      }

      end = get_ticks();

      frame_count++;

      if (end - start_timer >= 1000) {
        printf("FPS: %u\n", frame_count);
        frame_count = 0;
        start_timer = end;
      }

      prev_frame_time = end;

    } else {
      LCDS_SET_PPU_MODE(MODE_OAM);
    }

    ppu_get_context()->line_ticks = 0;
  }
};

void ppu_mode_vblank() {
  if (ppu_get_context()->line_ticks >= TICKS_PER_LINE) {
    increment_ly();

    if (lcd_get_context()->ly >= LINES_PER_FRAME) {
      LCDS_SET_PPU_MODE(MODE_OAM);
      lcd_get_context()->ly = 0;
      ppu_get_context()->line_window = 0;
    }

    ppu_get_context()->line_ticks = 0;
  }
}

void ppu_mode_oam() {
  ppu_ctx &ppu_ctx = *ppu_get_context();

  // Cheating by get alls current line OAM entries in tick 1
  if (ppu_ctx.line_ticks == 1) {
    ppu_get_context()->line_sprites_count = 0;
    load_line_sprites();
  }

  if (ppu_ctx.line_ticks >= 80) {
    LCDS_SET_PPU_MODE(ppu_mode::MODE_XFER);

    ppu_ctx.fifo_ctx.cur_fetch_state = fetch_state::FS_TILE;
    ppu_ctx.fifo_ctx.line_x = 0;
    ppu_ctx.fifo_ctx.pushed_x = 0;
    ppu_ctx.fifo_ctx.fetch_x = 0;
    ppu_ctx.fifo_ctx.fifo_x = 0;
  }
}

void ppu_mode_xfer() {
  pipeline_process();

  if (ppu_get_context()->fifo_ctx.pushed_x >= XRES) {
    pipeline_fifo_reset();

    LCDS_SET_PPU_MODE(ppu_mode::MODE_HBLANK);

    if (LCDS_STAT_INT(stat_src::SS_HBLANK))
      cpu_request_interrupt(interrupt_type::IT_LCD_STAT);
  }
}