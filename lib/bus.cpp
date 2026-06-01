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
  no_impl();
}

void bus_write(u16 address, u8 value) {
  if (address < 0x8000) {
    cart_write(address, value);
    return;
  }

  no_impl();
}