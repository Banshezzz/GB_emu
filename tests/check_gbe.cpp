// #define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN automatically
// generates the main() function and runs all TEST_CASEs.

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest.h>

#include <cpu.hpp>
#include <emu.hpp>
#include <stdio.h>
#include <stdlib.h>

TEST_CASE("emu core tests") {

  SUBCASE("test_nothing") {
    bool b = cpu_step();

    CHECK(b == false);
  }
}
