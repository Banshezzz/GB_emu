#pragma once

#include <common.hpp>

struct dma_ctx {
  bool active;
  u8 byte;
  u8 value;
  u8 start_delay;
};

void dma_start(u8 start);

void dma_tick();

bool dma_transferring();