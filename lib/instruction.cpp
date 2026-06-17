#include <array>
#include <format>
#include <memory>
#include <string>

#include <bus.hpp>
#include <common.hpp>
#include <cpu.hpp>
#include <instruction.hpp>

using namespace std::string_view_literals;

static constexpr auto instructions = [] {
  std::array<instruction, 0x100> arr{};

#pragma region // 0x0X
  arr[0x00] = {in_type::IN_NOP, addr_mode::AM_IMP};
  arr[0x01] = {in_type::IN_LD, addr_mode::AM_R_D16, reg_type::RT_BC};
  arr[0x02] = {in_type::IN_LD, addr_mode::AM_MR_R, reg_type::RT_BC,
               reg_type::RT_A};
  arr[0x03] = {in_type::IN_INC, addr_mode::AM_R, reg_type::RT_BC};
  arr[0x04] = {in_type::IN_INC, addr_mode::AM_R, reg_type::RT_B};
  arr[0x05] = {in_type::IN_DEC, addr_mode::AM_R, reg_type::RT_B};
  arr[0x06] = {in_type::IN_LD, addr_mode::AM_R_D8, reg_type::RT_B};
  arr[0x07] = {in_type::IN_RLCA};
  arr[0x08] = {in_type::IN_LD, addr_mode::AM_A16_R, reg_type::RT_NONE,
               reg_type::RT_SP};
  arr[0x09] = {in_type::IN_ADD, addr_mode::AM_R_R, reg_type::RT_HL,
               reg_type::RT_BC};
  arr[0x0A] = {in_type::IN_LD, addr_mode::AM_R_MR, reg_type::RT_A,
               reg_type::RT_BC};
  arr[0x0B] = {in_type::IN_DEC, addr_mode::AM_R, reg_type::RT_BC};
  arr[0x0C] = {in_type::IN_INC, addr_mode::AM_R, reg_type::RT_C};
  arr[0x0D] = {in_type::IN_DEC, addr_mode::AM_R, reg_type::RT_C};
  arr[0x0E] = {in_type::IN_LD, addr_mode::AM_R_D8, reg_type::RT_C};
  arr[0x0F] = {in_type::IN_RRCA};
#pragma endregion

#pragma region // 0x1X
  arr[0x10] = {in_type::IN_STOP, addr_mode::AM_D8};
  arr[0x11] = {in_type::IN_LD, addr_mode::AM_R_D16, reg_type::RT_DE};
  arr[0x12] = {in_type::IN_LD, addr_mode::AM_MR_R, reg_type::RT_DE,
               reg_type::RT_A};
  arr[0x13] = {in_type::IN_INC, addr_mode::AM_R, reg_type::RT_DE};
  arr[0x14] = {in_type::IN_INC, addr_mode::AM_R, reg_type::RT_D};
  arr[0x15] = {in_type::IN_DEC, addr_mode::AM_R, reg_type::RT_D};
  arr[0x16] = {in_type::IN_LD, addr_mode::AM_R_D8, reg_type::RT_D};
  arr[0x17] = {in_type::IN_RLA};
  arr[0x18] = {in_type::IN_JR, addr_mode::AM_D8};
  arr[0x19] = {in_type::IN_ADD, addr_mode::AM_R_R, reg_type::RT_HL,
               reg_type::RT_DE};
  arr[0x1A] = {in_type::IN_LD, addr_mode::AM_R_MR, reg_type::RT_A,
               reg_type::RT_DE};
  arr[0x1B] = {in_type::IN_DEC, addr_mode::AM_R, reg_type::RT_DE};
  arr[0x1C] = {in_type::IN_INC, addr_mode::AM_R, reg_type::RT_E};
  arr[0x1D] = {in_type::IN_DEC, addr_mode::AM_R, reg_type::RT_E};
  arr[0x1E] = {in_type::IN_LD, addr_mode::AM_R_D8, reg_type::RT_E};
  arr[0x1F] = {in_type::IN_RRA};
#pragma endregion

#pragma region // 0x2X
  arr[0x20] = {in_type::IN_JR, addr_mode::AM_D8, reg_type::RT_NONE,
               reg_type::RT_NONE, cond_type::CT_NZ};
  arr[0x21] = {in_type::IN_LD, addr_mode::AM_R_D16, reg_type::RT_HL};
  arr[0x22] = {in_type::IN_LD, addr_mode::AM_HLI_R, reg_type::RT_HL,
               reg_type::RT_A};
  arr[0x23] = {in_type::IN_INC, addr_mode::AM_R, reg_type::RT_HL};
  arr[0x24] = {in_type::IN_INC, addr_mode::AM_R, reg_type::RT_H};
  arr[0x25] = {in_type::IN_DEC, addr_mode::AM_R, reg_type::RT_H};
  arr[0x26] = {in_type::IN_LD, addr_mode::AM_R_D8, reg_type::RT_H};
  arr[0x27] = {in_type::IN_DAA};
  arr[0x28] = {in_type::IN_JR, addr_mode::AM_D8, reg_type::RT_NONE,
               reg_type::RT_NONE, cond_type::CT_Z};
  arr[0x29] = {in_type::IN_ADD, addr_mode::AM_R_R, reg_type::RT_HL,
               reg_type::RT_HL};
  arr[0x2A] = {in_type::IN_LD, addr_mode::AM_R_HLI, reg_type::RT_A,
               reg_type::RT_HL};
  arr[0x2B] = {in_type::IN_DEC, addr_mode::AM_R, reg_type::RT_HL};
  arr[0x2C] = {in_type::IN_INC, addr_mode::AM_R, reg_type::RT_L};
  arr[0x2D] = {in_type::IN_DEC, addr_mode::AM_R, reg_type::RT_L};
  arr[0x2E] = {in_type::IN_LD, addr_mode::AM_R_D8, reg_type::RT_L};
  arr[0x2F] = {in_type::IN_CPL};
#pragma endregion

#pragma region // 0x3X
  arr[0x30] = {in_type::IN_JR, addr_mode::AM_D8, reg_type::RT_NONE,
               reg_type::RT_NONE, cond_type::CT_NC};
  arr[0x31] = {in_type::IN_LD, addr_mode::AM_R_D16, reg_type::RT_SP};
  arr[0x32] = {in_type::IN_LD, addr_mode::AM_HLD_R, reg_type::RT_HL,
               reg_type::RT_A};
  arr[0x33] = {in_type::IN_INC, addr_mode::AM_R, reg_type::RT_SP};
  arr[0x34] = {in_type::IN_INC, addr_mode::AM_MR, reg_type::RT_HL};
  arr[0x35] = {in_type::IN_DEC, addr_mode::AM_MR, reg_type::RT_HL};
  arr[0x36] = {in_type::IN_LD, addr_mode::AM_MR_D8, reg_type::RT_HL};
  arr[0x37] = {in_type::IN_SCF};
  arr[0x38] = {in_type::IN_JR, addr_mode::AM_D8, reg_type::RT_NONE,
               reg_type::RT_NONE, cond_type::CT_C};
  arr[0x39] = {in_type::IN_ADD, addr_mode::AM_R_R, reg_type::RT_HL,
               reg_type::RT_SP};
  arr[0x3A] = {in_type::IN_LD, addr_mode::AM_R_HLD, reg_type::RT_A,
               reg_type::RT_HL};
  arr[0x3B] = {in_type::IN_DEC, addr_mode::AM_R, reg_type::RT_SP};
  arr[0x3C] = {in_type::IN_INC, addr_mode::AM_R, reg_type::RT_A};
  arr[0x3D] = {in_type::IN_DEC, addr_mode::AM_R, reg_type::RT_A};
  arr[0x3E] = {in_type::IN_LD, addr_mode::AM_R_D8, reg_type::RT_A};
  arr[0x3F] = {in_type::IN_CCF};
#pragma endregion

#pragma region // 0x4X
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
#pragma endregion

#pragma region // 0x5X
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
#pragma endregion

#pragma region // 0x6X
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
#pragma endregion

#pragma region // 0x7X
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
#pragma endregion

#pragma region // 0x8X
  arr[0x80] = {in_type::IN_ADD, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_B};
  arr[0x81] = {in_type::IN_ADD, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_C};
  arr[0x82] = {in_type::IN_ADD, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_D};
  arr[0x83] = {in_type::IN_ADD, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_E};
  arr[0x84] = {in_type::IN_ADD, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_H};
  arr[0x85] = {in_type::IN_ADD, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_L};
  arr[0x86] = {in_type::IN_ADD, addr_mode::AM_R_MR, reg_type::RT_A,
               reg_type::RT_HL};
  arr[0x87] = {in_type::IN_ADD, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_A};
  arr[0x88] = {in_type::IN_ADC, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_B};
  arr[0x89] = {in_type::IN_ADC, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_C};
  arr[0x8A] = {in_type::IN_ADC, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_D};
  arr[0x8B] = {in_type::IN_ADC, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_E};
  arr[0x8C] = {in_type::IN_ADC, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_H};
  arr[0x8D] = {in_type::IN_ADC, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_L};
  arr[0x8E] = {in_type::IN_ADC, addr_mode::AM_R_MR, reg_type::RT_A,
               reg_type::RT_HL};
  arr[0x8F] = {in_type::IN_ADC, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_A};
#pragma endregion

#pragma region // 0x9X
  arr[0x90] = {in_type::IN_SUB, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_B};
  arr[0x91] = {in_type::IN_SUB, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_C};
  arr[0x92] = {in_type::IN_SUB, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_D};
  arr[0x93] = {in_type::IN_SUB, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_E};
  arr[0x94] = {in_type::IN_SUB, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_H};
  arr[0x95] = {in_type::IN_SUB, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_L};
  arr[0x96] = {in_type::IN_SUB, addr_mode::AM_R_MR, reg_type::RT_A,
               reg_type::RT_HL};
  arr[0x97] = {in_type::IN_SUB, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_A};
  arr[0x98] = {in_type::IN_SBC, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_B};
  arr[0x99] = {in_type::IN_SBC, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_C};
  arr[0x9A] = {in_type::IN_SBC, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_D};
  arr[0x9B] = {in_type::IN_SBC, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_E};
  arr[0x9C] = {in_type::IN_SBC, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_H};
  arr[0x9D] = {in_type::IN_SBC, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_L};
  arr[0x9E] = {in_type::IN_SBC, addr_mode::AM_R_MR, reg_type::RT_A,
               reg_type::RT_HL};
  arr[0x9F] = {in_type::IN_SBC, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_A};
#pragma endregion

#pragma region // 0xAX
  arr[0xA0] = {in_type::IN_AND, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_B};
  arr[0xA1] = {in_type::IN_AND, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_C};
  arr[0xA2] = {in_type::IN_AND, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_D};
  arr[0xA3] = {in_type::IN_AND, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_E};
  arr[0xA4] = {in_type::IN_AND, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_H};
  arr[0xA5] = {in_type::IN_AND, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_L};
  arr[0xA6] = {in_type::IN_AND, addr_mode::AM_R_MR, reg_type::RT_A,
               reg_type::RT_HL};
  arr[0xA7] = {in_type::IN_AND, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_A};
  arr[0xA8] = {in_type::IN_XOR, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_B};
  arr[0xA9] = {in_type::IN_XOR, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_C};
  arr[0xAA] = {in_type::IN_XOR, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_D};
  arr[0xAB] = {in_type::IN_XOR, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_E};
  arr[0xAC] = {in_type::IN_XOR, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_H};
  arr[0xAD] = {in_type::IN_XOR, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_L};
  arr[0xAE] = {in_type::IN_XOR, addr_mode::AM_R_MR, reg_type::RT_A,
               reg_type::RT_HL};
  arr[0xAF] = {in_type::IN_XOR, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_A};
#pragma endregion

#pragma region // 0xBX
  arr[0xB0] = {in_type::IN_OR, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_B};
  arr[0xB1] = {in_type::IN_OR, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_C};
  arr[0xB2] = {in_type::IN_OR, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_D};
  arr[0xB3] = {in_type::IN_OR, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_E};
  arr[0xB4] = {in_type::IN_OR, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_H};
  arr[0xB5] = {in_type::IN_OR, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_L};
  arr[0xB6] = {in_type::IN_OR, addr_mode::AM_R_MR, reg_type::RT_A,
               reg_type::RT_HL};
  arr[0xB7] = {in_type::IN_OR, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_A};
  arr[0xB8] = {in_type::IN_CP, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_B};
  arr[0xB9] = {in_type::IN_CP, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_C};
  arr[0xBA] = {in_type::IN_CP, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_D};
  arr[0xBB] = {in_type::IN_CP, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_E};
  arr[0xBC] = {in_type::IN_CP, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_H};
  arr[0xBD] = {in_type::IN_CP, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_L};
  arr[0xBE] = {in_type::IN_CP, addr_mode::AM_R_MR, reg_type::RT_A,
               reg_type::RT_HL};
  arr[0xBF] = {in_type::IN_CP, addr_mode::AM_R_R, reg_type::RT_A,
               reg_type::RT_A};
#pragma endregion

#pragma region // 0xCX
  arr[0xC0] = {in_type::IN_RET, addr_mode::AM_IMP, reg_type::RT_NONE,
               reg_type::RT_NONE, cond_type::CT_NZ};
  arr[0xC1] = {in_type::IN_POP, addr_mode::AM_IMP, reg_type::RT_BC};
  arr[0xC2] = {in_type::IN_JP, addr_mode::AM_D16, reg_type::RT_NONE,
               reg_type::RT_NONE, cond_type::CT_NZ};
  arr[0xC3] = {in_type::IN_JP, addr_mode::AM_D16};
  arr[0xC4] = {in_type::IN_CALL, addr_mode::AM_D16, reg_type::RT_NONE,
               reg_type::RT_NONE, cond_type::CT_NZ};
  arr[0xC5] = {in_type::IN_PUSH, addr_mode::AM_R, reg_type::RT_BC};
  arr[0xC6] = {in_type::IN_ADD, addr_mode::AM_R_D8, reg_type::RT_A};
  arr[0xC7] = {in_type::IN_RST,   addr_mode::AM_IMP,  reg_type::RT_NONE,
               reg_type::RT_NONE, cond_type::CT_NONE, 0x00};
  arr[0xC8] = {in_type::IN_RET, addr_mode::AM_IMP, reg_type::RT_NONE,
               reg_type::RT_NONE, cond_type::CT_Z};
  arr[0xC9] = {in_type::IN_RET, addr_mode::AM_IMP};
  arr[0xCA] = {in_type::IN_JP, addr_mode::AM_D16, reg_type::RT_NONE,
               reg_type::RT_NONE, cond_type::CT_Z};
  arr[0xCB] = {in_type::IN_CB, addr_mode::AM_D8};
  arr[0xCC] = {in_type::IN_CALL, addr_mode::AM_D16, reg_type::RT_NONE,
               reg_type::RT_NONE, cond_type::CT_Z};
  arr[0xCD] = {in_type::IN_CALL, addr_mode::AM_D16};
  arr[0xCE] = {in_type::IN_ADC, addr_mode::AM_R_D8, reg_type::RT_A};
  arr[0xCF] = {in_type::IN_RST,   addr_mode::AM_IMP,  reg_type::RT_NONE,
               reg_type::RT_NONE, cond_type::CT_NONE, 0x08};
#pragma endregion

#pragma region // 0xDX
  arr[0xD0] = {in_type::IN_RET, addr_mode::AM_IMP, reg_type::RT_NONE,
               reg_type::RT_NONE, cond_type::CT_NC};
  arr[0xD1] = {in_type::IN_POP, addr_mode::AM_IMP, reg_type::RT_DE};
  arr[0xD2] = {in_type::IN_JP, addr_mode::AM_D16, reg_type::RT_NONE,
               reg_type::RT_NONE, cond_type::CT_NC};
  arr[0xD4] = {in_type::IN_CALL, addr_mode::AM_D16, reg_type::RT_NONE,
               reg_type::RT_NONE, cond_type::CT_NC};
  arr[0xD5] = {in_type::IN_PUSH, addr_mode::AM_R, reg_type::RT_DE};
  arr[0xD6] = {in_type::IN_SUB, addr_mode::AM_R_D8, reg_type::RT_A};
  arr[0xD7] = {in_type::IN_RST,   addr_mode::AM_IMP,  reg_type::RT_NONE,
               reg_type::RT_NONE, cond_type::CT_NONE, 0x10};
  arr[0xD8] = {in_type::IN_RET, addr_mode::AM_IMP, reg_type::RT_NONE,
               reg_type::RT_NONE, cond_type::CT_C};
  arr[0xD9] = {in_type::IN_RETI, addr_mode::AM_IMP};
  arr[0xDA] = {in_type::IN_JP, addr_mode::AM_D16, reg_type::RT_NONE,
               reg_type::RT_NONE, cond_type::CT_C};
  arr[0xDC] = {in_type::IN_CALL, addr_mode::AM_D16, reg_type::RT_NONE,
               reg_type::RT_NONE, cond_type::CT_C};
  arr[0xDE] = {in_type::IN_SBC, addr_mode::AM_R_D8, reg_type::RT_A};
  arr[0xDF] = {in_type::IN_RST,   addr_mode::AM_IMP,  reg_type::RT_NONE,
               reg_type::RT_NONE, cond_type::CT_NONE, 0x18};
#pragma endregion

#pragma region // 0xEX
  arr[0xE0] = {in_type::IN_LDH, addr_mode::AM_A8_R, reg_type::RT_NONE,
               reg_type::RT_A};
  arr[0xE1] = {in_type::IN_POP, addr_mode::AM_IMP, reg_type::RT_HL};
  arr[0xE2] = {in_type::IN_LDH, addr_mode::AM_MR_R, reg_type::RT_C,
               reg_type::RT_A};
  arr[0xE5] = {in_type::IN_PUSH, addr_mode::AM_R, reg_type::RT_HL};
  arr[0xE6] = {in_type::IN_AND, addr_mode::AM_R_D8, reg_type::RT_A};
  arr[0xE7] = {in_type::IN_RST,   addr_mode::AM_IMP,  reg_type::RT_NONE,
               reg_type::RT_NONE, cond_type::CT_NONE, 0x20};
  arr[0xE8] = {in_type::IN_ADD, addr_mode::AM_R_D8, reg_type::RT_SP};
  arr[0xE9] = {in_type::IN_JP, addr_mode::AM_R, reg_type::RT_HL};
  arr[0xEA] = {in_type::IN_LD, addr_mode::AM_A16_R, reg_type::RT_NONE,
               reg_type::RT_A};
  arr[0xEE] = {in_type::IN_XOR, addr_mode::AM_R_D8, reg_type::RT_A};
  arr[0xEF] = {in_type::IN_RST,   addr_mode::AM_IMP,  reg_type::RT_NONE,
               reg_type::RT_NONE, cond_type::CT_NONE, 0x28};
#pragma endregion

#pragma region // 0xFX
  arr[0xF0] = {in_type::IN_LDH, addr_mode::AM_R_A8, reg_type::RT_A};
  arr[0xF1] = {in_type::IN_POP, addr_mode::AM_R, reg_type::RT_AF};
  arr[0xF2] = {in_type::IN_LDH, addr_mode::AM_R_MR, reg_type::RT_A,
               reg_type::RT_C};
  arr[0xF3] = {in_type::IN_DI};
  arr[0xF5] = {in_type::IN_PUSH, addr_mode::AM_R, reg_type::RT_AF};
  arr[0xF6] = {in_type::IN_OR, addr_mode::AM_R_D8, reg_type::RT_A};
  arr[0xF7] = {in_type::IN_RST,   addr_mode::AM_IMP,  reg_type::RT_NONE,
               reg_type::RT_NONE, cond_type::CT_NONE, 0x30};
  arr[0xF8] = {in_type::IN_LD, addr_mode::AM_HL_SPR, reg_type::RT_HL,
               reg_type::RT_SP};
  arr[0xF9] = {in_type::IN_LD, addr_mode::AM_R_R, reg_type::RT_SP,
               reg_type::RT_HL};
  arr[0xFA] = {in_type::IN_LD, addr_mode::AM_R_A16, reg_type::RT_A,
               reg_type::RT_NONE};
  arr[0xFB] = {in_type::IN_EI};
  arr[0xFE] = {in_type::IN_CP, addr_mode::AM_R_D8, reg_type::RT_A};
  arr[0xFF] = {in_type::IN_RST,   addr_mode::AM_IMP,  reg_type::RT_NONE,
               reg_type::RT_NONE, cond_type::CT_NONE, 0x38};
#pragma endregion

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

static constexpr std::array rt_lookup{"<NONE>", "A",  "F",  "B",  "C",
                                      "D",      "E",  "H",  "L",  "AF",
                                      "BC",     "DE", "HL", "SP", "PC"};

const instruction *instruction_by_opcode(u8 opcode) {
  return &instructions[opcode];
};

std::string_view inst_name(in_type t) {
  return inst_lookup[static_cast<int>(t)];
}

void inst_to_str(cpu_ctx *ctx, std::string &str) {
  const instruction *inst = ctx->cur_instr;
  str = std::format("{} ", inst_name(inst->type));

  switch (inst->mode) {
  case addr_mode::AM_IMP:
    return;

  case addr_mode::AM_R_D16:
  case addr_mode::AM_R_A16: {
    str =
        std::format("{} {},${:04X}", inst_name(inst->type),
                    rt_lookup[static_cast<int>(inst->reg_1)], ctx->fetch_data);
    return;
  }

  case addr_mode::AM_R: {
    str = std::format("{} {}", inst_name(inst->type),
                      rt_lookup[static_cast<int>(inst->reg_1)]);
    return;
  }

  case addr_mode::AM_R_R: {
    str = std::format("{} {},{}", inst_name(inst->type),
                      rt_lookup[static_cast<int>(inst->reg_1)],
                      rt_lookup[static_cast<int>(inst->reg_2)]);
    return;
  }

  case addr_mode::AM_MR_R: {
    str = std::format("{} ({}),{}", inst_name(inst->type),
                      rt_lookup[static_cast<int>(inst->reg_1)],
                      rt_lookup[static_cast<int>(inst->reg_2)]);
    return;
  }

  case addr_mode::AM_MR: {
    str = std::format("{} ({})", inst_name(inst->type),
                      rt_lookup[static_cast<int>(inst->reg_1)]);
    return;
  }

  case addr_mode::AM_R_MR: {
    str = std::format("{} {},({})", inst_name(inst->type),
                      rt_lookup[static_cast<int>(inst->reg_1)],
                      rt_lookup[static_cast<int>(inst->reg_2)]);
    return;
  }

  case addr_mode::AM_R_D8:
  case addr_mode::AM_R_A8: {
    str = std::format("{} {},${:02X}", inst_name(inst->type),
                      rt_lookup[static_cast<int>(inst->reg_1)],
                      ctx->fetch_data & 0xFF);
    return;
  }

  case addr_mode::AM_R_HLI: {
    str = std::format("{} {},({}+)", inst_name(inst->type),
                      rt_lookup[static_cast<int>(inst->reg_1)],
                      rt_lookup[static_cast<int>(inst->reg_2)]);
    return;
  }

  case addr_mode::AM_R_HLD: {
    str = std::format("{} {},({}-)", inst_name(inst->type),
                      rt_lookup[static_cast<int>(inst->reg_1)],
                      rt_lookup[static_cast<int>(inst->reg_2)]);
    return;
  }

  case addr_mode::AM_HLI_R: {
    str = std::format("{} ({}+),{}", inst_name(inst->type),
                      rt_lookup[static_cast<int>(inst->reg_1)],
                      rt_lookup[static_cast<int>(inst->reg_2)]);
    return;
  }

  case addr_mode::AM_HLD_R: {
    str = std::format("{} ({}-),{}", inst_name(inst->type),
                      rt_lookup[static_cast<int>(inst->reg_1)],
                      rt_lookup[static_cast<int>(inst->reg_2)]);
    return;
  }

  case addr_mode::AM_A8_R: {
    str = std::format("{} ${:02X},{}", inst_name(inst->type),
                      bus_read(ctx->cpu_regs.pc - 1),
                      rt_lookup[static_cast<int>(inst->reg_2)]);
    return;
  }

  case addr_mode::AM_HL_SPR: {
    str = std::format("{} ({}),SP+{}", inst_name(inst->type),
                      rt_lookup[static_cast<int>(inst->reg_1)],
                      ctx->fetch_data & 0xFF);
    return;
  }

  case addr_mode::AM_D8: {
    str = std::format("{} ${:02X}", inst_name(inst->type),
                      ctx->fetch_data & 0xFF);
    return;
  }

  case addr_mode::AM_D16: {
    str = std::format("{} ${:04X}", inst_name(inst->type), ctx->fetch_data);
    return;
  }

  case addr_mode::AM_MR_D8: {
    str = std::format("{} ({}),${:02X}", inst_name(inst->type),
                      rt_lookup[static_cast<int>(inst->reg_1)],
                      ctx->fetch_data & 0xFF);
    return;
  }

  case addr_mode::AM_A16_R: {
    str = std::format("{} (${:04X}),{}", inst_name(inst->type), ctx->mem_dest,
                      rt_lookup[static_cast<int>(inst->reg_2)]);
    return;
  }

  default: {
    std::cerr << std::format("INVALID AM: {}\n", static_cast<int>(inst->mode));
    no_impl();
  }
  }
}