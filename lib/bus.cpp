#include <bus.hpp>
#include <cart.hpp>
#include <common.hpp>

#include <format>
#include <ostream>

u8 bus_read(u16 address) {
  if (address < 0x8000) {
    // std::cout << std::format("| CART READING: {:04X} |\n", address);

    return cart_read(address);
  }
  std::cout << std::format("UNSUPPORTED bus read: {:04X}\n", address);
  // no_impl();
}

u16 bus_read_16(u16 address) {
  u16 lo = bus_read(address);
  u16 hi = bus_read(address + 1);

  return lo | (hi << 8);
}

void bus_write(u16 address, u16 value) {
  if (address < 0x8000) {
    cart_write(address, value);
    return;
  }

  std::cout << std::format("UNSUPPORTED bus write: {:04X}\n", address);
  // no_impl();
}

void bus_write_16(u16 address, u16 value) {
  bus_write(address + 1, (value >> 8) & 0xFF);
  bus_write(address, value & 0xFF);
}