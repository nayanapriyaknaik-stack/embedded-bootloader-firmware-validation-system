#include <stdint.h>

/* Symbols provided by linker.ld */
extern uint32_t _estack;
extern uint32_t _sdata;
extern uint32_t _edata;
extern uint32_t _sidata;
extern uint32_t _sbss;
extern uint32_t _ebss;

/* Application entry point */
int main(void);

/* Reset handler */
void Reset_Handler(void);

/* Default interrupt handler */
void Default_Handler(void);

/*
 * Interrupt Vector Table
 *
 * Cortex-M expects:
 *   Entry 0 -> Initial Stack Pointer
 *   Entry 1 -> Reset Handler
 */
__attribute__((section(".isr_vector")))
const uint32_t vector_table[] =
{
    (uint32_t)&_estack,
    (uint32_t)Reset_Handler
};

/*
 * Reset Handler
 *
 * This is the first code executed after reset.
 */
void Reset_Handler(void)
{
    uint32_t *src;
    uint32_t *dest;

    /* Copy initialized data from Flash to RAM */
    src = &_sidata;
    dest = &_sdata;

    while (dest < &_edata)
    {
        *dest++ = *src++;
    }

    /* Clear the .bss section */
    dest = &_sbss;

    while (dest < &_ebss)
    {
        *dest++ = 0;
    }

    /* Start the C application */
    main();

    /* main() should never return */
    while (1)
    {
    }
}

/* Default handler for unused interrupts */
void Default_Handler(void)
{
    while (1)
    {
    }
}