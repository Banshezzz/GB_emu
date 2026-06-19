#include <array>
#include <format>
#include <iostream>

#include <common.hpp>
#include <cpu.hpp>
#include <ram.hpp>

struct ram_ctx {
  std::array<u8, 0x2000> vram;
  std::array<u8, 0x2000> wram;
  std::array<u8, 0x7F> hram;
};

static ram_ctx ctx;

u8 vram_read(u16 address) {
  address -= 0x8000;
  if (address >= 0x9FFF) {
    std::cout << std::format("INVALID VRAM address: {:04X}\n",
                             address + 0x8000);
    exit(-1);
  }

  return ctx.vram[address];
};

u8 wram_read(u16 address) {
  address -= 0xC000;
  if (address >= 0x2000) {
    std::cout << std::format("INVALID WRAM address: {:04X}\n",
                             address + 0xC000);
    exit(-1);
  }

  return ctx.wram[address];
};

u16 hram_read(u16 address) {
  address -= 0xFF80;
  if (address >= 0xFFFE) {
    std::cout << std::format("INVALID HRAM address: {:04X}\n",
                             address + 0xC000);
    exit(-1);
  }

  return ctx.hram[address];
};

void vram_write(u16 address, u8 value) {
  address -= 0x8000;
  if (address >= 0x9FFF) {
    std::cout << std::format("INVALID VRAM address: {:04X}\n",
                             address + 0x8000);
    exit(-1);
  }

  ctx.vram[address] = value;
};

void wram_write(u16 address, u8 value) {
  address -= 0xC000;
  if (address >= 0xCFFF) {
    std::cout << std::format("INVALID WRAM address: {:04X}\n",
                             address + 0xC000);
    exit(-1);
  }

  ctx.wram[address] = value;
};

void hram_write(u16 address, u8 value) {
  address -= 0xFF80;
  if (address >= 0xFFFE) {
    std::cout << std::format("INVALID HRAM address: {:04X}\n",
                             address + 0xC000);
    exit(-1);
  }

  ctx.hram[address] = value;
};
