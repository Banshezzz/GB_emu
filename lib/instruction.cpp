#include <array>
#include <memory>

#include <common.hpp>
#include <instruction.hpp>

auto instructions = [] {
  std::array<instruction, 0x100> arr{};

  arr[0x00] = {in_type::IN_NOP, addr_mode::AM_IMP};
  arr[0x05] = {in_type::IN_DEC, addr_mode::AM_R, reg_type::RT_B};
  arr[0x0E] = {in_type::IN_LD, addr_mode::AM_R_D8, reg_type::RT_C};
  arr[0xAF] = {in_type::IN_XOR, addr_mode::AM_R, reg_type::RT_A};
  arr[0xC3] = {in_type::IN_JP, addr_mode::AM_D16};

  return arr;
}();

instruction *instruction_by_opcode(u8 opcode) {
  if (instructions[opcode].type == in_type::IN_NONE)
    return NULL;

  return &instructions[opcode];
};
