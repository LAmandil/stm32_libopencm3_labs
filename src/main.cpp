#include <libopencm3/stm32/rcc.h>
#include "led.h"
#include "systick.h"

int main() {
  rcc_clock_setup_pll(&rcc_hse_8mhz_3v3[RCC_CLOCK_3V3_168MHZ]);
  Labs::Led orange(GPIOD, GPIO13), green(GPIOD, GPIO12);

  Labs::Systick systick([&orange]() {
    orange.toggle();
  }, 1000);

  Labs::Systick systick2([&green]() {
    green.toggle();
  }, 2000);

  while (true) {
    systick.tick();
    systick2.tick();
  }
}