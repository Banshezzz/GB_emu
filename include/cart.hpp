#pragma once

#include <cstdint>
#include <string>

#include "common.hpp"

using namespace std;

struct rom_header {
  int8_t entry[4];
  int8_t logo[0x30];

  char title[16];
  int16_t new_lic_code;
  int8_t sgb_flag;
  int8_t type;
  int8_t rom_size;
  int8_t ram_size;
  int8_t dest_code;
  int8_t lic_code;
  int8_t version;
  int8_t checksum;
  int16_t global_checksum;
};

bool cart_load(string cart);

u8 cart_read(u16 address);

void cart_write(u16 address, u8 value);