#pragma once

#include <common.hpp>

u8 bus_read(u16 address);

u16 bus_read_16(u16 address);

void bus_write(u16 address, u16 value);

void bus_write_16(u16 address, u16 value);
