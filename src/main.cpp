#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/adc.h>
#include <libopencm3/stm32/dac.h>
#include <libopencm3/stm32/timer.h>
#include <libopencm3/cm3/nvic.h>
#include <libopencm3/stm32/gpio.h>

static void clock_setup(void) {
    rcc_clock_setup_pll(&rcc_hse_8mhz_3v3[RCC_CLOCK_3V3_168MHZ]);

    rcc_periph_clock_enable(RCC_GPIOA);
    rcc_periph_clock_enable(RCC_ADC1);
    rcc_periph_clock_enable(RCC_DAC);

    rcc_periph_clock_enable(RCC_TIM2);
    rcc_periph_reset_pulse(RST_TIM2);
}

static void timer_setup(void) {
    /* Базовый режим: счёт вверх, без делителя */
    timer_set_mode(TIM2, TIM_CR1_CKD_CK_INT, TIM_CR1_CMS_EDGE, TIM_CR1_DIR_UP);

    uint32_t timer_clock = rcc_apb1_frequency * 2; // 84 МГц для F4
    uint32_t target_freq = 1000;                   // 1 кГц
    uint32_t prescaler = (timer_clock / (target_freq * 1000)) - 1;
    timer_set_prescaler(TIM2, prescaler);

    /* Период: 1000 тиков = 1 мс (т.к. счётчик тактируется 1 МГц) */
    timer_set_period(TIM2, 99);

    /* Отключаем предзагрузку (как в примере) */
    timer_disable_preload(TIM2);
    timer_continuous_mode(TIM2);

    /* Разрешаем прерывание по обновлению счётчика */
    timer_enable_irq(TIM2, TIM_DIER_UIE);

    /* Включаем счётчик */
    timer_enable_counter(TIM2);

    /* Настраиваем NVIC */
    nvic_enable_irq(NVIC_TIM2_IRQ);
    nvic_set_priority(NVIC_TIM2_IRQ, 1);
}

static void adc_setup(void) {
    gpio_mode_setup(GPIOA, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO0);
    gpio_mode_setup(GPIOA, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO1);

    adc_power_off(ADC1);

    adc_disable_scan_mode(ADC1);
    adc_set_sample_time_on_all_channels(ADC1, ADC_SMPR_SMP_3CYC);

    adc_power_on(ADC1);
}

static void dac_setup(void) {
    gpio_mode_setup(GPIOA, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO5);
    dac_disable(DAC1, DAC_CHANNEL2);
    dac_disable_waveform_generation(DAC1, DAC_CHANNEL2);
    dac_enable(DAC1, DAC_CHANNEL2);
    dac_set_trigger_source(DAC1, DAC_CR_TSEL2_SW);
}

static uint16_t read_adc_naiive(uint8_t channel) {
    uint8_t channel_array[16];
    channel_array[0] = channel;
    adc_set_regular_sequence(ADC1, 1, channel_array);
    adc_start_conversion_regular(ADC1);
    while (!adc_eoc(ADC1));
    uint16_t reg16 = adc_read_regular(ADC1);
    return reg16;
}

void tim2_isr(void) {
    if (timer_get_flag(TIM2, TIM_SR_UIF)) {
        timer_clear_flag(TIM2, TIM_SR_UIF);
        /* Твой код, выполняемый каждые 1 мс */
        auto value = read_adc_naiive(0);
        dac_load_data_buffer_single(DAC1, value, DAC_ALIGN_RIGHT12,
                                    DAC_CHANNEL2);
    }
}

int main(void) {
    clock_setup();
    adc_setup();
    dac_setup();
    timer_setup();

    while (true) {

    }
}
