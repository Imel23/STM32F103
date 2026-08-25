/* ==================================================================
 *  Blinky — PC13 LED, bare-metal
 *  Target: STM32F103C8T6 (Blue Pill)
 *  Reference: RM0008 (STMicroelectronics reference manual)
 *
 *  No HAL, no CubeMX, no vendor headers. Only <stdint.h> and direct
 *  register access, with each address/offset traced back to the
 *  reference manual.
 *
 *  NOTE: The STM32F1 family does not have the MODER/OTYPER/OSPEEDR
 *  registers found on STM32F4. GPIO configuration here goes through
 *  CRL (pins 0-7) and CRH (pins 8-15) instead.
 * ================================================================== */

#include <stdint.h>

/* Maps a raw address to a volatile 32-bit register.
 * `volatile` prevents the compiler from optimizing away or reordering
 * accesses, which is required for memory-mapped I/O. */
#define REG(addr) (*(volatile uint32_t *)(addr))

/* RCC (Reset and Clock Control) base address — RM0008, "Memory map" */
#define RCC_BASE 0x40021000UL

/* APB2ENR: peripheral clock enable register for the APB2 bus.
 * STM32F1 GPIO ports are clocked from APB2 — RM0008, "RCC registers" */
#define RCC_APB2ENR REG(RCC_BASE + 0x18)

/* IOPCEN: GPIO port C clock enable bit in RCC_APB2ENR.
 * A peripheral with its clock gated off is inert: writes to its
 * registers silently do nothing and reads return zero. */
#define RCC_IOPCEN_BIT 4

/* GPIOC base address — RM0008, "Memory map" */
#define GPIOC_BASE 0x40011000UL

/* GPIO port registers — RM0008, "GPIO registers"
 *   CRH  = Port configuration register high (pins 8-15)
 *   ODR  = Output data register
 *   BSRR = Bit set/reset register (atomic pin set/clear) */
#define GPIOC_CRH REG(GPIOC_BASE + 0x04)
#define GPIOC_ODR REG(GPIOC_BASE + 0x0C)
#define GPIOC_BSRR REG(GPIOC_BASE + 0x10)

#define LED_PIN 13

/* Crude busy-wait delay. Placeholder until a hardware timer is used. */
static void delay(volatile uint32_t n)
{
    while (n--)
    {
        __asm__("nop");
    }
}

int main(void)
{
    /* Enable the GPIOC peripheral clock without touching other bits. */
    RCC_APB2ENR |= (1u << RCC_IOPCEN_BIT);

    /* Configure PC13 as push-pull output, max 2 MHz.
     * Each pin owns 4 bits in CRH: MODE[1:0] (mode/speed) and
     * CNF[1:0] (output type). Clear the field first, then set it,
     * to avoid mixing in the reset-default configuration.
     *
     * PC13 sits in the backup domain, which has limited drive
     * strength and max frequency — 2 MHz is appropriate here. */
    GPIOC_CRH &= ~(0xF << ((LED_PIN - 8) * 4));
    GPIOC_CRH |= (0x2 << ((LED_PIN - 8) * 4));

    /* The Blue Pill's onboard LED is active-low: driving PC13 low
     * turns it on, driving it high turns it off. */
    while (1)
    {
        GPIOC_BSRR = (1u << LED_PIN);
        delay(2000000);
        GPIOC_BSRR = (1u << (16 + LED_PIN));
        delay(2000000);
    }
}
