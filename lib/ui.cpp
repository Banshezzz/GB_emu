#include <bus.hpp>
#include <emu.hpp>
#include <gamepad.hpp>
#include <ppu.hpp>
#include <ui.hpp>

#include <SDL2/SDL.h>
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_ttf.h>
#include <SDL_rect.h>

#include <format>
#include <iostream>

namespace {
constexpr int SCALE = 3;
constexpr int TILE_SIZE = 8;

constexpr int LCD_WIDTH = 1024;
constexpr int LCD_HEIGHT = 768;

constexpr int DEBUG_TILES_X = 16;
constexpr int DEBUG_TILES_Y = 32;

constexpr int DEBUG_WIDTH = DEBUG_TILES_X * TILE_SIZE * SCALE;
constexpr int DEBUG_HEIGHT = DEBUG_TILES_Y * TILE_SIZE * SCALE;

constexpr int DEBUG_EXTRA_WIDTH = 16 * SCALE;
constexpr int DEBUG_EXTRA_HEIGHT = 32 * SCALE;
} // namespace

SDL_Window *sdlWindow;
SDL_Renderer *sdlRenderer;
SDL_Texture *sdlTexture;
SDL_Surface *screen;

SDL_Window *sdlDebugWindow;
SDL_Renderer *sdlDebugRenderer;
SDL_Texture *sdlDebugTexture;
SDL_Surface *debugScreen;

void ui_init() {
  SDL_Init(SDL_INIT_VIDEO);
  std::cout << "SDL INIT\n";
  TTF_Init();
  std::cout << "TTF INIT\n";

  // Main emulator window
  SDL_CreateWindowAndRenderer(LCD_WIDTH, LCD_HEIGHT, 0, &sdlWindow,
                              &sdlRenderer);

  screen = SDL_CreateRGBSurface(0, LCD_WIDTH, LCD_HEIGHT, 32, 0x00FF0000,
                                0x0000FF00, 0x000000FF, 0xFF000000);

  sdlTexture =
      SDL_CreateTexture(sdlRenderer, SDL_PIXELFORMAT_ARGB8888,
                        SDL_TEXTUREACCESS_STREAMING, LCD_WIDTH, LCD_HEIGHT);
  // Debug window
  SDL_CreateWindowAndRenderer(DEBUG_WIDTH + DEBUG_EXTRA_WIDTH,
                              DEBUG_HEIGHT + DEBUG_EXTRA_HEIGHT, 0,
                              &sdlDebugWindow, &sdlDebugRenderer);

  debugScreen = SDL_CreateRGBSurface(
      0, DEBUG_WIDTH + DEBUG_EXTRA_WIDTH, DEBUG_HEIGHT + DEBUG_EXTRA_HEIGHT, 32,
      0x00FF0000, 0x0000FF00, 0x000000FF, 0xFF000000);

  sdlDebugTexture = SDL_CreateTexture(
      sdlDebugRenderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING,
      DEBUG_WIDTH + DEBUG_EXTRA_WIDTH, DEBUG_HEIGHT + DEBUG_EXTRA_HEIGHT);

  // Position the debug window to sit next to LCD window
  int x, y;
  SDL_GetWindowPosition(sdlWindow, &x, &y);
  SDL_SetWindowPosition(sdlDebugWindow, x + LCD_WIDTH + 10, y);
};

void display_tile(SDL_Surface *surface, u16 startLocation, int y, int x) {
  SDL_Rect rc;

  for (int tileY = 0; tileY < 16; tileY += 2) {
    u8 lo = bus_read(startLocation + tileY);
    u8 hi = bus_read(startLocation + tileY + 1);

    for (int bit = 7; bit >= 0; bit--) {
      u8 color = ((!!(hi & (1 << bit)) << 1)) | !!(lo & (1 << bit));

      rc.x = x + ((7 - bit) * SCALE);
      rc.y = y + (tileY / 2 * SCALE);
      rc.w = SCALE;
      rc.h = SCALE;

      SDL_FillRect(surface, &rc, tile_colors[color]);
    }
  }
}

void updateDebugWindow() {
  // Make a gap between tiles to look more like grids
  int gap = 1;
  int cell_size = (TILE_SIZE * SCALE) + gap;

  u16 address = 0x8000;
  SDL_FillRect(debugScreen, NULL, 0xFF111111);

  for (int y = 0; y < 24; y++) {
    for (int x = 0; x < 16; x++) {
      display_tile(debugScreen, address, y * cell_size, x * cell_size);
      address += 16;
    }
  }

  SDL_UpdateTexture(sdlDebugTexture, NULL, debugScreen->pixels,
                    debugScreen->pitch);
  SDL_RenderClear(sdlDebugRenderer);
  SDL_RenderCopy(sdlDebugRenderer, sdlDebugTexture, NULL, NULL);
  SDL_RenderPresent(sdlDebugRenderer);
}

void ui_update() {
  SDL_Rect rc;
  rc.x = rc.y = 0;
  rc.w = rc.h = 2048;

  for (int line_num = 0; line_num < YRES; line_num++) {
    for (int x = 0; x < XRES; x++) {
      rc.x = x * SCALE;
      rc.y = line_num * SCALE;
      rc.w = SCALE;
      rc.h = SCALE;

      SDL_FillRect(screen, &rc,
                   ppu_get_context()->video_buffer[x + (line_num * XRES)]);
    }
  }

  SDL_UpdateTexture(sdlTexture, NULL, screen->pixels, screen->pitch);
  SDL_RenderClear(sdlRenderer);
  SDL_RenderCopy(sdlRenderer, sdlTexture, NULL, NULL);
  SDL_RenderPresent(sdlRenderer);

  updateDebugWindow();
}

void ui_on_key(bool down, u32 key_code) {
  // TODO: handle up/down

  switch (key_code) {
  case SDLK_z: {
    gamepad_get_state()->a = down;
    break;
  }
  case SDLK_x: {
    gamepad_get_state()->b = down;
    break;
  }
  case SDLK_RETURN: {
    gamepad_get_state()->start = down;
    break;
  }
  case SDLK_RSHIFT: {
    gamepad_get_state()->select = down;
    break;
  }
  case SDLK_UP: {
    gamepad_get_state()->up = down;
    break;
  }
  case SDLK_DOWN: {
    gamepad_get_state()->down = down;
    break;
  }
  case SDLK_LEFT: {
    gamepad_get_state()->left = down;
    break;
  }
  case SDLK_RIGHT: {
    gamepad_get_state()->right = down;
    break;
  }
  default:
    break;
  }
}

void ui_handle_events() {
  SDL_Event e;

  while (SDL_PollEvent(&e)) {
    if (e.type == SDL_KEYDOWN) {
      ui_on_key(true, e.key.keysym.sym);
    }

    if (e.type == SDL_KEYUP) {
      ui_on_key(false, e.key.keysym.sym);
    }

    if (e.type == SDL_QUIT) {
      emu_get_context()->die = true;
    }

    if (e.type == SDL_WINDOWEVENT && e.window.event == SDL_WINDOWEVENT_CLOSE) {
      emu_get_context()->die = true;
    }
  }
};

void delay(u32 ms) { SDL_Delay(ms); }

u32 get_ticks() { return SDL_GetTicks(); }