#include <libopencm3/stm32/rcc.h>
#include "led.h"

int main() {
  Labs::Led orange(GPIOD, GPIO13), green(GPIOD, GPIO12);
  green.set();

  while (true) {

    orange.toggle();
    green.toggle();
    for (volatile uint32_t i = 0; i < 1000000; i++)
      ;
  }
}