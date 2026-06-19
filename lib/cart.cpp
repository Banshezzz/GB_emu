#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <format>
#include <fstream>
#include <iostream>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include <cart.hpp>

using namespace std::string_view_literals;

typedef struct {
  // char filename[1024]; // Unnecessary at the moment
  int32_t rom_size;
  std::vector<uint8_t> rom_data;
  rom_header *header;
} cart_context;

static cart_context ctx;

static constexpr std::array ROM_TYPES{
    "ROM ONLY"sv,
    "MBC1"sv,
    "MBC1+RAM"sv,
    "MBC1+RAM+BATTERY"sv,
    "0x04 ???"sv,
    "MBC2"sv,
    "MBC2+BATTERY"sv,
    "0x07 ???"sv,
    "ROM+RAM 1"sv,
    "ROM+RAM+BATTERY 1"sv,
    "0x0A ???"sv,
    "MMM01"sv,
    "MMM01+RAM"sv,
    "MMM01+RAM+BATTERY"sv,
    "0x0E ???"sv,
    "MBC3+TIMER+BATTERY"sv,
    "MBC3+TIMER+RAM+BATTERY 2"sv,
    "MBC3"sv,
    "MBC3+RAM 2"sv,
    "MBC3+RAM+BATTERY 2"sv,
    "0x14 ???"sv,
    "0x15 ???"sv,
    "0x16 ???"sv,
    "0x17 ???"sv,
    "0x18 ???"sv,
    "MBC5"sv,
    "MBC5+RAM"sv,
    "MBC5+RAM+BATTERY"sv,
    "MBC5+RUMBLE"sv,
    "MBC5+RUMBLE+RAM"sv,
    "MBC5+RUMBLE+RAM+BATTERY"sv,
    "0x1F ???"sv,
    "MBC6"sv,
    "0x21 ???"sv,
    "MBC7+SENSOR+RUMBLE+RAM+BATTERY"sv,
};

static constexpr auto LIC_CODE = [] {
  std::array<std::string_view, 0xA5> arr{};

  arr[0x00] = "None"sv;
  arr[0x01] = "Nintendo R&D1"sv;
  arr[0x08] = "Capcom"sv;
  arr[0x13] = "Electronic Arts"sv;
  arr[0x18] = "Hudson Soft"sv;
  arr[0x19] = "b-ai"sv;
  arr[0x20] = "kss"sv;
  arr[0x22] = "pow"sv;
  arr[0x24] = "PCM Complete"sv;
  arr[0x25] = "san-x"sv;
  arr[0x28] = "Kemco Japan"sv;
  arr[0x29] = "seta"sv;
  arr[0x30] = "Viacom"sv;
  arr[0x31] = "Nintendo"sv;
  arr[0x32] = "Bandai"sv;
  arr[0x33] = "Ocean/Acclaim"sv;
  arr[0x34] = "Konami"sv;
  arr[0x35] = "Hector"sv;
  arr[0x37] = "Taito"sv;
  arr[0x38] = "Hudson"sv;
  arr[0x39] = "Banpresto"sv;
  arr[0x41] = "Ubi Soft"sv;
  arr[0x42] = "Atlus"sv;
  arr[0x44] = "Malibu"sv;
  arr[0x46] = "angel"sv;
  arr[0x47] = "Bullet-Proof"sv;
  arr[0x49] = "irem"sv;
  arr[0x50] = "Absolute"sv;
  arr[0x51] = "Acclaim"sv;
  arr[0x52] = "Activision"sv;
  arr[0x53] = "American sammy"sv;
  arr[0x54] = "Konami"sv;
  arr[0x55] = "Hi tech entertainment"sv;
  arr[0x56] = "LJN"sv;
  arr[0x57] = "Matchbox"sv;
  arr[0x58] = "Mattel"sv;
  arr[0x59] = "Milton Bradley"sv;
  arr[0x60] = "Titus"sv;
  arr[0x61] = "Virgin"sv;
  arr[0x64] = "LucasArts"sv;
  arr[0x67] = "Ocean"sv;
  arr[0x69] = "Electronic Arts"sv;
  arr[0x70] = "Infogrames"sv;
  arr[0x71] = "Interplay"sv;
  arr[0x72] = "Broderbund"sv;
  arr[0x73] = "sculptured"sv;
  arr[0x75] = "sci"sv;
  arr[0x78] = "THQ"sv;
  arr[0x79] = "Accolade"sv;
  arr[0x80] = "misawa"sv;
  arr[0x83] = "lozc"sv;
  arr[0x86] = "Tokuma Shoten Intermedia"sv;
  arr[0x87] = "Tsukuda Original"sv;
  arr[0x91] = "Chunsoft"sv;
  arr[0x92] = "Video system"sv;
  arr[0x93] = "Ocean/Acclaim"sv;
  arr[0x95] = "Varie"sv;
  arr[0x96] = "Yonezawa/s’pal"sv;
  arr[0x97] = "Kaneko"sv;
  arr[0x99] = "Pack-In-Video"sv;
  arr[0xA4] = "Konami (Yu-Gi-Oh!)"sv;

  return arr;
}();

const std::string_view cart_lic_name() {
  if (ctx.header->new_lic_code <= 0xA4) {
    return LIC_CODE[ctx.header->lic_code];
  }

  return "UNKNOWN";
}

const std::string_view cart_type_name() {
  if (ctx.header->type <= 0x22) {
    return ROM_TYPES[ctx.header->type];
  }

  return "UNKNOWN";
}

bool cart_load(std::string cart) {
  std::ifstream file(cart, std::ios::binary | std::ios::ate);

  if (!file) {
    std::cout << "Failed to open: " << cart.c_str() << "\n";
    return false;
  }

  ctx.rom_size = file.tellg();
  file.seekg(0, std::ios::beg);
  ctx.rom_data.resize(ctx.rom_size);

  file.read(reinterpret_cast<char *>(ctx.rom_data.data()), ctx.rom_size);
  std::cout << "Opened: " << cart.c_str() << "\n";
  file.close();

  ctx.header = (rom_header *)(ctx.rom_data.data() + 0x100);
  ctx.header->title[15] = 0;

  std::cout << "Cartridge Loaded:\n";
  std::cout << std::format("\t Title    : {}\n", ctx.header->title);
  std::cout << std::format("\t Type   : {:02X} ({})\n", ctx.header->type,
                           cart_type_name());
  std::cout << std::format("\t ROM Size : {} KB\n", 32 << ctx.header->rom_size);
  std::cout << std::format("\t RAM Size : {:02X}\n", ctx.header->ram_size);
  std::cout << std::format("\t LIC Code : {:02X} ({})\n", ctx.header->lic_code,
                           cart_lic_name());
  std::cout << std::format("\t ROM Vers : {:02X}\n", ctx.header->version);

  int16_t x = 0;
  for (int16_t i = 0x0134; i <= 0x014C; i++) {
    x = x - ctx.rom_data[i] - 1;
  }

  std::cout << std::format("\t Checksum : {:02X} ({})\n", ctx.header->checksum,
                           (x & 0xFF) ? "PASSED" : "FAILED");

  return true;
}

u8 cart_read(u16 address) {
  // Support ROM ONLY for now

  return ctx.rom_data[address];
}

void cart_write(u16 address, u8 value) { ctx.rom_data[address] = value; };