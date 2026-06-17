#pragma once

#include <common.hpp>

struct emu_cxt {
  bool paused;
  bool running;
  bool die;
  u64 ticks;
};

int emu_run(int argc, char **argv);

void emu_cycle(int cpu_cycle);

emu_cxt *emu_get_context();
