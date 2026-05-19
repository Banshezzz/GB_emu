#pragma once

#include <cstdint>
#include <string>

using namespace std;

typedef struct rom_header {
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