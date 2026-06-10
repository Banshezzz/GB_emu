#include <format>
#include <ostream>

#include <bus.hpp>
#include <cart.hpp>
#include <common.hpp>
#include <cpu.hpp>
#include <ram.hpp>

// 0000 - 3FFF:	16 KiB ROM bank 00	From cartridge, usually a fixed bank
// 4000 - 7FFF:	16 KiB ROM Bank 01–NN	From cartridge, switchable bank via
// mapper (if any)
// 8000 - 9FFF:	8 KiB Video RAM (VRAM)	In CGB mode, switchable bank 0/1
// A000 - BFFF:	8 KiB External RAM	From cartridge, switchable bank if any
// C000 - CFFF:	4 KiB Work RAM (WRAM)
// D000 - DFFF: 4 KiB Work RAM (WRAM)	In CGB mode, switchable bank 1–7
// E000 - FDFF: Echo RAM (mirror of C000–DDFF) Nintendo says use of this area
// is prohibited.
// FE00 - FE9F:	Object attribute memory (OAM)
// FEA0 - FEFF: Not Usable	Nintendo says use of this area is prohibited.
// FF00 - FF7F I/O Registers
// FF80 - FFFE: High RAM (HRAM)
// FFFF - FFFF:	Interrupt Enable register (IE)

u8 bus_read(u16 address) {
  // std::cout << std::format("| CART READING: {:04X} |\n", address);
  u8 value = 0;

  if (address < 0x8000) {
    // ROM data
    value = cart_read(address);
  } else if (address < 0xA000) {
    // Video RAM
    std::cout << std::format("UNSUPPORTED bus read: {:04X}\n", address);
    // no_impl();
    return 0;
  } else if (address < 0xC000) {
    // External catridge RAM
    value = cart_read(address);
  } else if (address < 0xE000) {
    // Working RAM (WRAM)
    value = wram_read(address);
  } else if (address < 0xFE00) {
    // Echo RAM, prohibited by Nin
    value = 0;
  } else if (address < 0xFEA0) {
    // OAM
    std::cout << std::format("UNSUPPORTED bus read: {:04X}\n", address);
    // no_impl();
    return 0;
  } else if (address < 0xFF00) {
    // Not usable, prohibited by Nin
    value = 0;
  } else if (address < 0xFF80) {
    // I/O Registers
    std::cout << std::format("UNSUPPORTED bus read: {:04X}\n", address);
    // no_impl();
    return 0;
  } else if (address < 0xFFFF) {
    // High RAM (HRAM)
    std::cout << std::format("UNSUPPORTED bus read: {:04X}\n", address);
    // no_impl();
    return 0;
  } else if (address == 0xFFFF) {
    // Interrupt Enable register (IE)
    value = cpu_read_ie_reg();
  }

  return value;
}

u16 bus_read_16(u16 address) {
  u16 lo = bus_read(address);
  u16 hi = bus_read(address + 1);

  return lo | (hi << 8);
}

void bus_write(u16 address, u8 value) {
  if (address < 0x8000) {
    // ROM data
    cart_write(address, value);
  } else if (address < 0xA000) {
    // Video RAM
    std::cout << std::format("UNSUPPORTED bus write: {:04X}\n", address);
    // no_impl();
  } else if (address < 0xC000) {
    // External catridge RAM
    cart_write(address, value);
  } else if (address < 0xE000) {
    // Working RAM (WRAM)
    wram_write(address, value);
  } else if (address < 0xFE00) {
    // Echo RAM, prohibited by Nin
  } else if (address < 0xFEA0) {
    // OAM
    std::cout << std::format("UNSUPPORTED bus write: {:04X}\n", address);
    // no_impl();
  } else if (address < 0xFF00) {
    // Not usable, prohibited by Nin
  } else if (address < 0xFF80) {
    // I/O Registers
    std::cout << std::format("UNSUPPORTED bus write: {:04X}\n", address);
    // no_impl();
  } else if (address < 0xFFFF) {
    // High RAM (HRAM)
    std::cout << std::format("UNSUPPORTED bus write: {:04X}\n", address);
    // no_impl();
  } else if (address == 0xFFFF) {
    // Interrupt Enable register (IE)
    cpu_set_ie_reg(value);
  }
}

void bus_write_16(u16 address, u8 value) {
  bus_write(address + 1, (value >> 8) & 0xFF);
  bus_write(address, value & 0xFF);
}