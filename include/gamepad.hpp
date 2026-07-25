#pragma once

#include <common.hpp>

struct gamepad_state {
  bool start;
  bool select;
  bool a;
  bool b;
  bool up;
  bool down;
  bool left;
  bool right;
};

bool gamepad_select_dir();

bool gamepad_select_button();

void gamepad_set_select(u8 value);

gamepad_state *gamepad_get_state();

u8 gamepad_output();
