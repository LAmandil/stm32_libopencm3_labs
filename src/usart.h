//
// Created by soler on 3/11/26.
//

#ifndef USART_H
#define USART_H

#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/usart.h>
#include <libopencm3/cm3/nvic.h>
#include <stdio.h>
#include <string.h>

#define RX_BUFFER_SIZE 256


namespace Labs {
class Usart {
public:
Usart() {
  rcc_periph_clock_enable(RCC_USART2);
  rcc_periph_clock_enable(RCC_GPIOA);

  gpio_mode_setup(GPIOA, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO2 | GPIO3);
  gpio_set_af(GPIOA, GPIO_AF7, GPIO2 | GPIO3);

  usart_set_baudrate(USART2, 115200);
  usart_set_databits(USART2, 8);
  usart_set_stopbits(USART2, USART_STOPBITS_1);
  usart_set_parity(USART2, USART_PARITY_NONE);
  usart_set_flow_control(USART2, USART_FLOWCONTROL_NONE);
  usart_set_mode(USART2, USART_MODE_TX_RX);

  USART_CR1(USART2) |= USART_CR1_RXNEIE;

  usart_enable(USART2);

  nvic_enable_irq(NVIC_USART2_IRQ);
  nvic_set_priority(NVIC_USART2_IRQ, 1);
};

~Usart() = default;

  friend void ::usart2_isr(void);

  void uart_send_byte(uint8_t byte) {
    usart_send_blocking(USART2, byte);
  }

  void uart_send_string(const char *str) {
    while (*str) {
      usart_send_blocking(USART2, *str++);
    }
  }

  void uart_send_buffer(const char *buffer, size_t length) {
    for (uint16_t i = 0; i < length; i++) {
      usart_send_blocking(USART2, buffer[i]);
    }
  }

  uint8_t uart_data_available(void) {
    return rx_new_data;
  }

  uint8_t uart_read_byte(void) {
    uint8_t data = 0;
    usart_disable_rx_interrupt(USART2);

    if (rx_read_idx != rx_write_idx) {
      data = rx_buffer[rx_read_idx];
      rx_read_idx = (rx_read_idx + 1) % RX_BUFFER_SIZE;
    }

    /* Если буфер пуст, сбрасываем флаг новых данных */
    if (rx_read_idx == rx_write_idx) {
      rx_new_data = 0;
    }

    /* Включаем прерывания обратно */
    usart_enable_rx_interrupt(USART2);

    return data;
  }
private:
  static volatile char rx_buffer[RX_BUFFER_SIZE];
  static volatile uint8_t rx_write_idx;
  static volatile uint8_t rx_read_idx;
  static volatile uint8_t rx_new_data;
  static volatile uint32_t rx_bytes_count;
};
  volatile char Usart::rx_buffer[RX_BUFFER_SIZE];
  volatile uint8_t Usart::rx_write_idx = 0;
  volatile uint8_t Usart::rx_read_idx = 0;
  volatile uint8_t Usart::rx_new_data = 0;
  volatile uint32_t Usart::rx_bytes_count = 0;
}

void usart2_isr(void)
{
  if (usart_get_flag(USART2, USART_SR_RXNE)) {
    uint8_t data = usart_recv(USART2);
    Labs::Usart::rx_buffer[Labs::Usart::rx_write_idx] = data;
    Labs::Usart::rx_write_idx = (Labs::Usart::rx_write_idx + 1) % RX_BUFFER_SIZE;
    Labs::Usart::rx_bytes_count++;

    if (Labs::Usart::rx_write_idx != Labs::Usart::rx_read_idx) {
      Labs::Usart::rx_new_data = 1;
    }
  }
}

#endif //USART_H
