#pragma once

#include <common.hpp>

static unsigned long tile_colors[4] = {0xFFFFFFFF, 0xFFAAAAAA, 0xFF555555,
                                       0xFF000000};

void ui_init();

void ui_handle_events();

void ui_update();

u32 get_ticks();