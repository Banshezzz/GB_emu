#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <chrono>
#include <format>
#include <iostream>
#include <thread>

#include <cart.hpp>
#include <cpu.hpp>
#include <dma.hpp>
#include <emu.hpp>
#include <ppu.hpp>
#include <stdio.h>
#include <timer.hpp>
#include <ui.hpp>

/*
  Emu components:

  |Cart|
  |CPU|
  |Address Bus|
  |PPU|
  |Timer|

*/

static emu_cxt ctx;

emu_cxt *emu_get_context() { return &ctx; }

void cpu_run(std::stop_token st) {
  timer_init();
  cpu_init();
  ppu_init();

  ctx.running = true;
  ctx.paused = false;
  ctx.ticks = 0;

  while (ctx.running && !st.stop_requested()) {
    if (ctx.paused) {
      std::this_thread::sleep_for(std::chrono::milliseconds(10));
      continue;
    }

    if (!cpu_step()) {
      std::cerr << "CPU Stopped\n";
      ctx.running = false;
      break;
    }

    ++ctx.ticks;
  }
}

int emu_run(int argc, char **argv) {
  if (argc < 2) {
    std::cout << "Usage: emu <rom_file>\n";
    return -1;
  }

  if (!cart_load(argv[1])) {
    std::cout << std::format("Failed to load ROM file: {}\n", argv[1]);
    return -2;
  }

  std::cout << "Cart loaded..\n";

  ui_init();
  u32 prev_frame = 0;

  try {
    std::jthread cpu_thread(cpu_run);

    while (!ctx.die) {
      std::this_thread::sleep_for(std::chrono::milliseconds(1));
      ui_handle_events();

      if (prev_frame != ppu_get_context()->current_frame)
        ui_update();
      prev_frame = ppu_get_context()->current_frame;
    }

    ctx.running = false;
  } catch (const std::system_error &e) {
    std::cerr << "FAILED TO START MAIN CPU THREAD!\n";
    std::cerr << e.what() << '\n';
    return -3;
  }

  return 0;
}

// 4 T-cycles = 1 M-cycle
void emu_cycle(int cpu_cycle) {
  for (int i = 0; i < cpu_cycle; i++) {
    for (int n = 0; n < 4; n++) {
      ctx.ticks++;
      timer_tick();
      ppu_tick();
    }
    dma_tick();
  }
}
