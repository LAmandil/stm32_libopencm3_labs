#include <libopencm3/stm32/rcc.h>
#include "led.h"
#include "systick.h"
#include "usart.h"

int main() {
  rcc_clock_setup_pll(&rcc_hse_8mhz_3v3[RCC_CLOCK_3V3_168MHZ]);
  Labs::Led orange(GPIOD, GPIO13), green(GPIOD, GPIO12);

  Labs::Systick systick([&orange]() {
    orange.toggle();
  }, 1000);

  Labs::Systick systick2([&green]() {
    green.toggle();
  }, 2000);

  Labs::Usart usart;

  usart.uart_send_string("\r\n================================\r\n");
  usart.uart_send_string("STM32F4 UART Example\r\n");
  usart.uart_send_string("Using USART2 (PA2-TX, PA3-RX)\r\n");
  usart.uart_send_string("Speed: 115200 baud\r\n");
  usart.uart_send_string("Type something to see echo\r\n");
  usart.uart_send_string("================================\r\n\n");
  

  while (true) {
    systick.tick();
    if (usart.uart_data_available()) {
      /* Читаем и обрабатываем все доступные данные */
      while (usart.uart_data_available()) {
        uint8_t c = usart.uart_read_byte();

        /* Простое эхо с преобразованием */
        if (c >= 'a' && c <= 'z') {
          /* Если маленькая буква - отправляем заглавную */
          c = c - 'a' + 'A';
        } else if (c >= 'A' && c <= 'Z') {
          /* Если заглавная буква - отправляем маленькую */
          c = c - 'A' + 'a';
        }

        /* Отправляем преобразованный символ */
        usart.uart_send_byte(c);
      }

      /* Отправляем новую строку для удобства */
      usart.uart_send_string("\r\n");
    }
  }
}