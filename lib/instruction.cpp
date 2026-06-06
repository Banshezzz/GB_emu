#include <array>
#include <memory>
#include <string>

#include <common.hpp>
#include <instruction.hpp>

using namespace std::string_view_literals;

static constexpr auto instructions = [] {
  std::array<instruction, 0x100> arr{};

  // 0x0X
  arr[0x00] = {in_type::IN_NOP, addr_mode::AM_IMP};
  arr[0x01] = {in_type::IN_LD, addr_mode::AM_R_D16, reg_type::RT_BC};
  arr[0x02] = {in_type::IN_LD, addr_mode::AM_MR_R, reg_type::RT_BC,
               reg_type::RT_A};
  arr[0x05] = {in_type::IN_DEC, addr_mode::AM_R, reg_type::RT_B};
  arr[0x06] = {in_type::IN_LD, addr_mode::AM_R_D8, reg_type::RT_B};

  arr[0x08] = {in_type::IN_LD, addr_mode::AM_A16_R, reg_type::RT_NONE,
               reg_type::RT_SP};
  arr[0x0A] = {in_type::IN_LD, addr_mode::AM_R_MR, reg_type::RT_A,
               reg_type::RT_BC};
  arr[0x0E] = {in_type::IN_LD, addr_mode::AM_R_D8, reg_type::RT_C};

  // 0x1X
  arr[0x11] = {in_type::IN_LD, addr_mode::AM_R_D16, reg_type::RT_DE};
  arr[0x12] = {in_type::IN_LD, addr_mode::AM_MR_R, reg_type::RT_DE,
               reg_type::RT_A};
  arr[0x15] = {in_type::IN_DEC, addr_mode::AM_R, reg_type::RT_D};
  arr[0x16] = {in_type::IN_LD, addr_mode::AM_R_D8, reg_type::RT_D};

  // arr[0x18] = {in_type::IN_LD, addr_mode::AM_A16_R, reg_type::RT_NONE,
  //              reg_type::RT_SP};
  arr[0x1A] = {in_type::IN_LD, addr_mode::AM_R_MR, reg_type::RT_A,
               reg_type::RT_DE};
  arr[0x1E] = {in_type::IN_LD, addr_mode::AM_R_D8, reg_type::RT_E};

  // 0x2X
  arr[0x21] = {in_type::IN_LD, addr_mode::AM_R_D16, reg_type::RT_HL};
  arr[0x22] = {in_type::IN_LD, addr_mode::AM_HLI_R, reg_type::RT_HL,
               reg_type::RT_A};
  arr[0x25] = {in_type::IN_DEC, addr_mode::AM_R, reg_type::RT_H};
  arr[0x26] = {in_type::IN_LD, addr_mode::AM_R_D8, reg_type::RT_H};

  // arr[0x28] = {in_type::IN_LD, addr_mode::AM_A16_R, reg_type::RT_NONE,
  //              reg_type::RT_SP};
  arr[0x2A] = {in_type::IN_LD, addr_mode::AM_R_HLI, reg_type::RT_A,
               reg_type::RT_HL};
  arr[0x2E] = {in_type::IN_LD, addr_mode::AM_R_D8, reg_type::RT_L};

  // 0x3X
  arr[0x31] = {in_type::IN_LD, addr_mode::AM_R_D16, reg_type::RT_SP};
  arr[0x32] = {in_type::IN_LD, addr_mode::AM_HLD_R, reg_type::RT_HL,
               reg_type::RT_A};
  arr[0x35] = {in_type::IN_DEC, addr_mode::AM_MR, reg_type::RT_HL};
  arr[0x36] = {in_type::IN_LD, addr_mode::AM_MR_D8, reg_type::RT_HL};

  // arr[0x28] = {in_type::IN_LD, addr_mode::AM_A16_R, reg_type::RT_NONE,
  //              reg_type::RT_SP};
  arr[0x3A] = {in_type::IN_LD, addr_mode::AM_R_HLD, reg_type::RT_A,
               reg_type::RT_HL};
  arr[0x3E] = {in_type::IN_LD, addr_mode::AM_R_D8, reg_type::RT_A};

  // 0x4X
  arr[0x40] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_B,
               reg_type::RT_B};
  arr[0x41] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_B,
               reg_type::RT_C};
  arr[0x42] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_B,
               reg_type::RT_D};
  arr[0x43] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_B,
               reg_type::RT_E};
  arr[0x44] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_B,
               reg_type::RT_H};
  arr[0x45] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_B,
               reg_type::RT_L};
  arr[0x46] = {in_type::IN_LD, addr_mode::AM_R_MR, reg_type::RT_B,
               reg_type::RT_HL};
  arr[0x47] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_B,
               reg_type::RT_A};
  arr[0x48] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_C,
               reg_type::RT_B};
  arr[0x49] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_C,
               reg_type::RT_C};
  arr[0x4A] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_C,
               reg_type::RT_D};
  arr[0x4B] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_C,
               reg_type::RT_E};
  arr[0x4C] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_C,
               reg_type::RT_H};
  arr[0x4D] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_C,
               reg_type::RT_L};
  arr[0x4E] = {in_type::IN_LD, addr_mode::AM_R_MR, reg_type::RT_C,
               reg_type::RT_HL};
  arr[0x4F] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_C,
               reg_type::RT_A};

  // 0x5X
  arr[0x50] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_D,
               reg_type::RT_B};
  arr[0x51] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_D,
               reg_type::RT_C};
  arr[0x52] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_D,
               reg_type::RT_D};
  arr[0x53] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_D,
               reg_type::RT_E};
  arr[0x54] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_D,
               reg_type::RT_H};
  arr[0x55] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_D,
               reg_type::RT_L};
  arr[0x56] = {in_type::IN_LD, addr_mode::AM_R_MR, reg_type::RT_D,
               reg_type::RT_HL};
  arr[0x57] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_D,
               reg_type::RT_A};
  arr[0x58] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_E,
               reg_type::RT_B};
  arr[0x59] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_E,
               reg_type::RT_C};
  arr[0x5A] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_E,
               reg_type::RT_D};
  arr[0x5B] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_E,
               reg_type::RT_E};
  arr[0x5C] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_E,
               reg_type::RT_H};
  arr[0x5D] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_E,
               reg_type::RT_L};
  arr[0x5E] = {in_type::IN_LD, addr_mode::AM_R_MR, reg_type::RT_E,
               reg_type::RT_HL};
  arr[0x5F] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_E,
               reg_type::RT_A};

  // 0x6X
  arr[0x60] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_H,
               reg_type::RT_B};
  arr[0x61] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_H,
               reg_type::RT_C};
  arr[0x62] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_H,
               reg_type::RT_D};
  arr[0x63] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_H,
               reg_type::RT_E};
  arr[0x64] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_H,
               reg_type::RT_H};
  arr[0x65] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_H,
               reg_type::RT_L};
  arr[0x66] = {in_type::IN_LD, addr_mode::AM_R_MR, reg_type::RT_H,
               reg_type::RT_HL};
  arr[0x67] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_H,
               reg_type::RT_A};
  arr[0x68] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_L,
               reg_type::RT_B};
  arr[0x69] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_L,
               reg_type::RT_C};
  arr[0x6A] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_L,
               reg_type::RT_D};
  arr[0x6B] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_L,
               reg_type::RT_E};
  arr[0x6C] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_L,
               reg_type::RT_H};
  arr[0x6D] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_L,
               reg_type::RT_L};
  arr[0x6E] = {in_type::IN_LD, addr_mode::AM_R_MR, reg_type::RT_L,
               reg_type::RT_HL};
  arr[0x6F] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_L,
               reg_type::RT_A};

  // 0x7X
  arr[0x70] = {in_type::IN_LD, addr_mode::AM_MR_R, reg_type::RT_HL,
               reg_type::RT_B};
  arr[0x71] = {in_type::IN_LD, addr_mode::AM_MR_R, reg_type::RT_HL,
               reg_type::RT_C};
  arr[0x72] = {in_type::IN_LD, addr_mode::AM_MR_R, reg_type::RT_HL,
               reg_type::RT_D};
  arr[0x73] = {in_type::IN_LD, addr_mode::AM_MR_R, reg_type::RT_HL,
               reg_type::RT_E};
  arr[0x74] = {in_type::IN_LD, addr_mode::AM_MR_R, reg_type::RT_HL,
               reg_type::RT_H};
  arr[0x75] = {in_type::IN_LD, addr_mode::AM_MR_R, reg_type::RT_HL,
               reg_type::RT_L};
  arr[0x76] = {in_type::IN_HALT};
  arr[0x77] = {in_type::IN_LD, addr_mode::AM_MR_R, reg_type::RT_HL,
               reg_type::RT_A};
  arr[0x78] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_B};
  arr[0x79] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_C};
  arr[0x7A] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_D};
  arr[0x7B] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_E};
  arr[0x7C] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_H};
  arr[0x7D] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_L};
  arr[0x7E] = {in_type::IN_LD, addr_mode::AM_R_MR, reg_type::RT_A,
               reg_type::RT_HL};
  arr[0x7F] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_A};

  // arr[0x28] = {in_type::IN_LD, addr_mode::AM_A16_R, reg_type::RT_NONE,
  //              reg_type::RT_SP};
  arr[0x4A] = {in_type::IN_LD, addr_mode::AM_R_HLD, reg_type::RT_A,
               reg_type::RT_HL};
  arr[0x4E] = {in_type::IN_LD, addr_mode::AM_R_D8, reg_type::RT_A};

  // XXX
  arr[0xAF] = {in_type::IN_XOR, addr_mode::AM_R, reg_type::RT_A};
  arr[0xC3] = {in_type::IN_JP, addr_mode::AM_D16};
  arr[0xEA] = {in_type::IN_LD, addr_mode::AM_A16_R, reg_type::RT_NONE,
               reg_type::RT_A};
  arr[0xFA] = {in_type::IN_LD, addr_mode::AM_R_A16, reg_type::RT_A,
               reg_type::RT_NONE};
  arr[0xF3] = {in_type::IN_DI};

  return arr;
}();

static constexpr std::array inst_lookup{
    "<NONE>"sv, "NOP"sv,     "LD"sv,     "INC"sv,    "DEC"sv,    "RLCA"sv,
    "ADD"sv,    "RRCA"sv,    "STOP"sv,   "RLA"sv,    "JR"sv,     "RRA"sv,
    "DAA"sv,    "CPL"sv,     "SCF"sv,    "CCF"sv,    "HALT"sv,   "ADC"sv,
    "SUB"sv,    "SBC"sv,     "AND"sv,    "XOR"sv,    "OR"sv,     "CP"sv,
    "POP"sv,    "JP"sv,      "PUSH"sv,   "RET"sv,    "CB"sv,     "CALL"sv,
    "RETI"sv,   "LDH"sv,     "JPHL"sv,   "DI"sv,     "EI"sv,     "RST"sv,
    "IN_ERR"sv, "IN_RLC"sv,  "IN_RRC"sv, "IN_RL"sv,  "IN_RR"sv,  "IN_SLA"sv,
    "IN_SRA"sv, "IN_SWAP"sv, "IN_SRL"sv, "IN_BIT"sv, "IN_RES"sv, "IN_SET"sv};

const instruction *instruction_by_opcode(u8 opcode) {
  return &instructions[opcode];
};

std::string_view inst_name(in_type t) {
  return inst_lookup[static_cast<int>(t)];
}