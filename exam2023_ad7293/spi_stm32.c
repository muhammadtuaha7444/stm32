// Q6-Q7: SPI1 settings for the AD7293 on the STM32F103 (libopencm3), board only:
// mode 0 (CPOL=0: SCLK low at rest, CPHA=0: data taken on the 1st = rising edge),
// MSB first, 8-bit frames, /CS (PA4) driven by software, active low.
#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/spi.h>
#include "ad7293.h"

#define CS_LOW()  gpio_clear(GPIOA, GPIO4)
#define CS_HIGH() gpio_set(GPIOA, GPIO4)

void ad7293_spi_setup(void)
{ rcc_periph_clock_enable(RCC_GPIOA);
  rcc_periph_clock_enable(RCC_SPI1);
  gpio_set_mode(GPIOA, GPIO_MODE_OUTPUT_50_MHZ, GPIO_CNF_OUTPUT_ALTFN_PUSHPULL, GPIO5 | GPIO7); // SCK MOSI
  gpio_set_mode(GPIOA, GPIO_MODE_INPUT, GPIO_CNF_INPUT_FLOAT, GPIO6);                         // MISO
  gpio_set_mode(GPIOA, GPIO_MODE_OUTPUT_50_MHZ, GPIO_CNF_OUTPUT_PUSHPULL, GPIO4);             // /CS
  CS_HIGH();
  spi_init_master(SPI1, SPI_CR1_BAUDRATE_FPCLK_DIV_64,
                  SPI_CR1_CPOL_CLK_TO_0_WHEN_IDLE,      // CPOL = 0
                  SPI_CR1_CPHA_CLK_TRANSITION_1,        // CPHA = 0
                  SPI_CR1_DFF_8BIT, SPI_CR1_MSBFIRST);
  spi_enable_software_slave_management(SPI1);
  spi_set_nss_high(SPI1);
  spi_enable(SPI1);
}

// Q5: write the DAC code s (12 bits) to the 16-bit register 0x30
void ad7293_write_dac(unsigned short s)
{ unsigned short r = dac_register(s);
  CS_LOW();                                // active low
  spi_xfer(SPI1, 0x30);                    // register address (write)
  spi_xfer(SPI1, r >> 8);                  // MSB first
  spi_xfer(SPI1, r & 0xFF);
  CS_HIGH();
}

// Q8: read a 16-bit register (bit 7 of the address byte = read)
unsigned short ad7293_read(unsigned char reg)
{ unsigned short r;
  CS_LOW();
  spi_xfer(SPI1, 0x80 | reg);
  r = spi_xfer(SPI1, 0) << 8;
  r |= spi_xfer(SPI1, 0);
  CS_HIGH();
  return r;
}
