#include <bus.hpp>
#include <dma.hpp>
#include <ppu.hpp>

#include <format>

static dma_ctx ctx;

// Initiate DMA
void dma_start(u8 start) {
  ctx.active = true;
  ctx.byte = 0;
  ctx.start_delay = 2;
  ctx.value = start;
};

// Check DMA and write data to OAM
void dma_tick() {
  if (!ctx.active)
    return;

  if (ctx.start_delay) {
    ctx.start_delay--;
    return;
  }

  oam_write(ctx.byte, bus_read((ctx.value * 0x100) + ctx.byte));

  ctx.byte++;
  ctx.active = ctx.byte < 0xA0;
}

bool dma_transferring() { return ctx.active; }