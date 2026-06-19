#include <bus.hpp>
#include <dbg.hpp>

#include <array>
#include <cpu.hpp>
#include <format>
#include <string>

static std::string dbg_msg;

void dbg_update() {
  if (bus_read(0xFF02) == 0x81) {
    char c = static_cast<char>(bus_read(0xFF01));
    dbg_msg += c;

    bus_write(0xFF02, 0);
  }
};

void dbg_print() {
  if (!dbg_msg.empty()) {
    if (dbg_msg.find("Passed") != std::string::npos) {
      std::cout << "\nTEST PASSED!\n";
      exit(0);
    } else if (dbg_msg.find("Failed") != std::string::npos) {
      std::cout << "\nTEST FAILED!\n";
      log_file << dbg_msg;
      exit(-1);
    }
  }
};