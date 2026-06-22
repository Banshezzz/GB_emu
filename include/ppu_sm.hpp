#pragma once

#include <common.hpp>

enum ppu_mode { MODE_HBLANK, MODE_VBLANK, MODE_OAM, MODE_XFER };

// Mode 0=HBlank
void ppu_mode_hblank();

// Mode 1=VBlank
void ppu_mode_vblank();

// Mode 2=OAM scan
void ppu_mode_oam();

// Mode 3=Pixel transfer)
void ppu_mode_xfer();
