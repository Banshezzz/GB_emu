#pragma once

#include <common.hpp>
#include <ppu_sm.hpp>

#include <array>

static unsigned long colors_default[4] = {0xFFFFFFFF, 0xFFAAAAAA, 0xFF555555,
                                          0xFF000000};

struct lcd_ctx {
  // Registers - some will just be for the offset

  u8 lcdc{0x91};       // FF40 — LCDC: LCD control
  u8 lcds{0};          // FF41 — STAT: LCD status
  u8 lcd_scroll_Y{0};  // FF42 — SCY
  u8 lcd_scroll_X{0};  // FF43 — SCX
  u8 ly{0};            // FF44 — LY: LCD Y coordinate [read-only]
  u8 lyc{0};           // FF45 — LYC: LY compare
  u8 dma;              // FF46 — DMA: OAM DMA source address & start
  u8 bg_palette{0xFC}; // FF47 — BGP (Non-CGB Mode only): BG palette data
  // FF48–FF49 — OBP0, OBP1 (Non-CGB Mode only): OBJ palette 0, 1 data
  std::array<u8, 2> obj_palette{0xFF};
  u8 win_y{0}; // FF4A
  u8 win_x{0}; // FF4B

  // Other data

  std::array<u32, 4> bg_colors;
  std::array<u32, 4> sp1_colors;
  std::array<u32, 4> sp2_colors;
};

lcd_ctx *lcd_get_context();

#pragma region LCDC

// LCDC.0 — BG and Window enable/priority
// - Non-CGB Mode (DMG, SGB and CGB in compatibility mode): BG and Window
// display
// - CGB Mode: BG and Window master priority
inline bool LCDC_BGW_ENABLE() { return BIT(lcd_get_context()->lcdc, 0); }

// LCDC.1 — OBJ enable
inline bool LCDC_OBJ_ENABLE() { return BIT(lcd_get_context()->lcdc, 1); }

// LCDC.2 — OBJ size (1 tile or 2 stacked vertically)
inline int LCDC_OBJ_SIZE() { return BIT(lcd_get_context()->lcdc, 2) ? 16 : 8; }

// LCDC.3 — BG tile map area
inline u16 LCDC_BG_MAP_AREA() {
  return BIT(lcd_get_context()->lcdc, 3) ? 0x9C00 : 0x9800;
}

// LCDC.4 — BG and Window tile data area
inline u16 LCDC_BGW_DATA_AREA() {
  return BIT(lcd_get_context()->lcdc, 4) ? 0x8000 : 0x8800;
}

// LCDC.5 — Window enable
inline bool LCDC_WIN_ENABLE() { return BIT(lcd_get_context()->lcdc, 5); }

// LCDC.6 — Window tile map area
inline u16 LCDC_WIN_MAP_AREA() {
  return BIT(lcd_get_context()->lcdc, 6) ? 0x9C00 : 0x9800;
}

// LCDC.7 — LCD enable
inline bool LCDC_LCD_ENABLE() { return BIT(lcd_get_context()->lcdc, 7); }

#pragma endregion

#pragma region LCDS

// LCDS.0..1 — PPU mode (Read-only): Indicates the PPU’s current status. Reports
// 0 instead when the PPU is disabled.
inline u8 LCDS_GET_PPU_MODE() { return lcd_get_context()->lcds & 0b11; }

inline void LCDS_SET_PPU_MODE(ppu_mode mode) {
  lcd_get_context()->lcds &= ~0b11;
  lcd_get_context()->lcds |= mode;
}

// LCDS.2 — LYC == LY (Read-only): Set when LY contains the same value as LYC;
// it is constantly updated.
inline bool LCDS_LYC() { return BIT(lcd_get_context()->lcds, 2); }

inline void LCDS_LYC_SET(int b) { BIT_SET(lcd_get_context()->lcds, 2, b); }

enum stat_src {
  SS_HBLANK = (1 << 3),
  SS_VBLANK = (1 << 4),
  SS_OAM = (1 << 5),
  SS_LYC = (1 << 6)
};

// LCDS.3..6 — selects the Mode condition for the STAT interrupt.
inline u8 LCDS_STAT_INT(stat_src mode) {
  return lcd_get_context()->lcds & mode;
}

#pragma endregion

void lcd_init();

u8 lcd_read(u16 address);

void lcd_write(u16 address, u8 value);
