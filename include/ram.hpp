#pragma once

#include <common.hpp>

u8 vram_read(u16 address);

u8 wram_read(u16 address);

u16 hram_read(u16 address);

void vram_write(u16 address, u8 value);

void wram_write(u16 address, u8 value);

void hram_write(u16 address, u8 value);
