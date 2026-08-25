/* ------------------------------------------------------------------
 * startup.c — STM32F103C8T6
 *
 * Reset handler and minimal vector table. This is the first code
 * that runs after reset, before main().
 * ------------------------------------------------------------------ */

#include <stdint.h>

/* Symbols defined by the linker script (linker.ld), not here. */
extern uint32_t _sidata; /* start of initialized data, in Flash */
extern uint32_t _sdata;  /* start of .data in RAM                */
extern uint32_t _edata;  /* end of .data in RAM                  */
extern uint32_t _sbss;   /* start of .bss in RAM                 */
extern uint32_t _ebss;   /* end of .bss in RAM                   */
extern uint32_t _estack; /* top of stack                         */

int main(void);

/* Entry point on reset. */
void Reset_Handler(void)
{
    uint32_t *src = &_sidata;
    uint32_t *dst = &_sdata;

    /* Copy initialized globals from Flash to RAM. */
    while (dst < &_edata) {
        *dst++ = *src++;
    }

    /* Zero-initialize the .bss section. */
    dst = &_sbss;
    while (dst < &_ebss) {
        *dst++ = 0;
    }

    /* C runtime is ready — hand off to application code. */
    main();

    /* main() must never return on a microcontroller. */
    while (1) { }
}

/* Fallback handler for any unimplemented exception. Reaching this
 * loop during debugging indicates a fault such as a memory access
 * error. */
void Default_Handler(void)
{
    while (1) { }
}

/* Vector table: an array of addresses placed at the very start of
 * Flash. The hardware reads entry 0 to initialize the stack pointer,
 * then entry 1 to locate the reset handler. */
__attribute__((section(".isr_vector"), used))
void (* const vector_table[])(void) = {
    (void (*)(void))&_estack,  /* 0: initial stack pointer */
    Reset_Handler,             /* 1: Reset                 */
    Default_Handler,           /* 2: NMI                   */
    Default_Handler,           /* 3: HardFault              */
    Default_Handler,           /* 4: MemManage              */
    Default_Handler,           /* 5: BusFault               */
    Default_Handler,           /* 6: UsageFault              */
};
