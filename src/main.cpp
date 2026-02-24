#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/rcc.h>

class Led {
public:
  Led(uint32_t port, uint16_t pin): port_(port), pin_(pin) {
    switch (port) {
    case GPIOA:
      rcc_periph_clock_enable(RCC_GPIOA);
      break;
    case GPIOB:
      rcc_periph_clock_enable(RCC_GPIOB);
      break;
    case GPIOC:
      rcc_periph_clock_enable(RCC_GPIOC);
      break;
    case GPIOD:
      rcc_periph_clock_enable(RCC_GPIOD);
      break;
    case GPIOE:
      rcc_periph_clock_enable(RCC_GPIOE);
      break;
    case GPIOF:
      rcc_periph_clock_enable(RCC_GPIOF);
      break;
    case GPIOG:
      rcc_periph_clock_enable(RCC_GPIOG);
      break;
    case GPIOH:
      rcc_periph_clock_enable(RCC_GPIOH);
      break;
    default:
      // TODO: error handler
      return;
    }

    gpio_mode_setup(port, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, pin);
  }

  void set() const {
    gpio_set(port_, pin_);
  }

  void clear() const {
    gpio_clear(port_, pin_);
  }

  void toggle() const {
    gpio_toggle(port_, pin_);
  }

private:
  uint32_t port_;
  uint16_t pin_;
};

int main() {
  Led orange(GPIOD, GPIO13), green(GPIOD, GPIO12);
  green.set();

  while (true) {

    orange.toggle();
    green.toggle();
    for (volatile uint32_t i = 0; i < 1000000; i++)
      ;
  }
}