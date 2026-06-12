#pragma once

#include <common.hpp>

typedef struct {
  bool paused;
  bool running;
  bool die;
  u64 ticks;
} emu_context;

int emu_run(int argc, char **argv);

void emu_cycle(int cpu_cycle);

emu_context *emu_get_context();
