ENTRY(Reset_Handler)

MEMORY
{
    /*
     * Bootloader occupies the first 16 KB
     * of Flash.
     */
    FLASH (rx)  : ORIGIN = 0x00000000, LENGTH = 16K

    /*
     * RAM remains available to bootloader/application.
     */
    RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 8K
}

/*
 * Top of RAM.
 */
_estack = ORIGIN(RAM) + LENGTH(RAM);

SECTIONS
{
    /*
     * -------------------------
     * Interrupt Vector Table
     * -------------------------
     */
    .isr_vector :
    {
        . = ALIGN(4);

        KEEP(*(.isr_vector))

        . = ALIGN(4);
    } > FLASH

    /*
     * -------------------------
     * Bootloader code
     * -------------------------
     */
    .text :
    {
        . = ALIGN(4);

        *(.text)
        *(.text.*)

        *(.rodata)
        *(.rodata.*)

        . = ALIGN(4);

        _etext = .;
    } > FLASH

    /*
     * -------------------------
     * Initialized data
     * -------------------------
     */
    .data :
    {
        . = ALIGN(4);

        _sdata = .;

        *(.data)
        *(.data.*)

        . = ALIGN(4);

        _edata = .;
    } > RAM AT > FLASH

    /*
     * Flash load address of .data.
     */
    _sidata = LOADADDR(.data);

    /*
     * -------------------------
     * Uninitialized data
     * -------------------------
     */
    .bss :
    {
        . = ALIGN(4);

        _sbss = .;

        *(.bss)
        *(.bss.*)

        *(COMMON)

        . = ALIGN(4);

        _ebss = .;
    } > RAM
}
