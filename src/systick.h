//
// Created by amandil on 2/24/26.
//

#ifndef MK_SW_SYSTICK_H
#define MK_SW_SYSTICK_H

#include <libopencm3/cm3/systick.h>
#include <libopencm3/cm3/nvic.h>
#include <functional>

namespace Labs {

class Systick {
public:
  Systick(std::function<void(void)> callback, uint32_t period): callback_(callback), period_(period) {
    // 1. Выбираем источник тактов: AHB/8 (21 МГц при 168 МГц ядра)
    systick_set_clocksource(STK_CSR_CLKSOURCE_AHB_DIV8);

    // 2. Устанавливаем период в 1 мс (21 000 000 / 1000 - 1)
    systick_set_reload(20999);

    // 3. Сбрасываем текущий счетчик (необязательно, но хорошо)
    systick_clear();

    // 4. Включаем прерывание и сам счетчик
    systick_interrupt_enable();
    systick_counter_enable();
    target_ = systick_counter_value_ + period_;
  }

  // Запрещаем копирование (каждый таймер уникален)
  Systick(const Systick&) = delete;
  Systick& operator=(const Systick&) = delete;

  friend void ::sys_tick_handler(void);

  void delay_ms(uint32_t ms) {
    uint64_t target = systick_counter_value_ + ms;
    while (systick_counter_value_ < target) {
      asm("nop"); // Ждем, можно ничего не делать
    }
  }

  void tick() {
    if (systick_counter_value_ >= target_) {
      target_ += period_;
      callback_();
    }
  }

private:
  static volatile uint64_t systick_counter_value_;

  std::function<void(void)> callback_;
  uint32_t period_;
  uint64_t target_;
};

volatile uint64_t Systick::systick_counter_value_ = 0;

} // namespace Labs

void sys_tick_handler(void) { ++Labs::Systick::systick_counter_value_; }

#endif // MK_SW_SYSTICK_H
