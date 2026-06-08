#include <format>
#include <iostream>

#include <common.hpp>
#include <ram.hpp>

typedef struct ram_ctx {
  u8 wram[0x2000];
  u8 hram[0x7F];
};

static ram_ctx ctx;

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

void wram_write(u16 address, u8 value) {
  address -= 0xC000;
  if (address >= 0x2000) {
    std::cout << std::format("INVALID WRAM address: {:04X}\n",
                             address + 0xC000);
    exit(-1);
  }

  ctx.wram[address] = value;
};

void hram_write(u16 address, u16 value) {
  address -= 0xFF80;
  if (address >= 0xFFFE) {
    std::cout << std::format("INVALID HRAM address: {:04X}\n",
                             address + 0xC000);
    exit(-1);
  }

  ctx.wram[address] = value;
};
