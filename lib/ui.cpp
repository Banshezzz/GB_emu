#include <emu.hpp>
#include <ui.hpp>

#include <SDL2/SDL.h>
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_ttf.h>
#include <format>
#include <iostream>

SDL_Window *sdlWindow;
SDL_Renderer *sdlRenderer;
SDL_Texture *sdlTexture;
SDL_Surface *screen;

void ui_init() {
  SDL_Init(SDL_INIT_VIDEO);
  std::cout << std::format("SDL INIT\n");
  TTF_Init();
  std::cout << std::format("TTF INIT\n");

  SDL_CreateWindowAndRenderer(SCREEN_WIDTH, SCREEN_HEIGHT, 0, &sdlWindow,
                              &sdlRenderer);
};

void ui_handle_events() {
  SDL_Event e;

  while (SDL_PollEvent(&e)) {
    // TODO SDL_UpdateWindowSurface(sdlWindow);
    // TODO SDL_UpdateWindowSurface(sdlTraceWindow);
    // TODO SDL_UpdateWindowSurface(sdlDebugWindow);

    if (e.type == SDL_QUIT) {
      emu_get_context()->die = true;
    }

    if (e.type == SDL_WINDOWEVENT && e.window.event == SDL_WINDOWEVENT_CLOSE) {
      emu_get_context()->die = true;
    }
  }
};

void delay(u32 ms) { SDL_Delay(ms); }