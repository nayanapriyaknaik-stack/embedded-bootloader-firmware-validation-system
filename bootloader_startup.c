#include <stdint.h>

/* Symbols provided by bootloader linker script */
extern uint32_t _estack;

/* Bootloader application entry point */
int main(void);

/* Bootloader Reset Handler */
void Reset_Handler(void);

/* Default interrupt handler */
void Default_Handler(void);

/*
 * Bootloader Interrupt Vector Table
 *
 * Entry 0 -> Initial Stack Pointer
 * Entry 1 -> Reset Handler
 */
__attribute__((section(".isr_vector")))
const uint32_t vector_table[] =
{
    (uint32_t)&_estack,
    (uint32_t)Reset_Handler
};

/*
 * Bootloader Reset Handler
 */
void Reset_Handler(void)
{
    /*
     * For the first bootloader milestone there is
     * no initialized .data section and no .bss
     * requirement in the bootloader itself.
     *
     * We directly enter main().
     */
    main();

    /*
     * main() should never return.
     */
    while (1)
    {
    }
}

/*
 * Default interrupt handler
 */
void Default_Handler(void)
{
    while (1)
    {
    }
}
