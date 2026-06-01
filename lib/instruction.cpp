#include <array>
#include <memory>
#include <string>

#include <common.hpp>
#include <instruction.hpp>

using namespace std::string_view_literals;

static constexpr auto instructions = [] {
  std::array<instruction, 0x100> arr{};

  arr[0x00] = {in_type::IN_NOP, addr_mode::AM_IMP};
  arr[0x05] = {in_type::IN_DEC, addr_mode::AM_R, reg_type::RT_B};
  arr[0x0E] = {in_type::IN_LD, addr_mode::AM_R_D8, reg_type::RT_C};
  arr[0xAF] = {in_type::IN_XOR, addr_mode::AM_R, reg_type::RT_A};
  arr[0xC3] = {in_type::IN_JP, addr_mode::AM_D16};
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