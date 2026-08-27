ENTRY(Reset_Handler)

MEMORY
{
    BOOTLOADER (rx)  : ORIGIN = 0x00000000, LENGTH = 16K
    FLASH_APP (rx)   : ORIGIN = 0x00004000, LENGTH = 48K
    RAM        (rwx) : ORIGIN = 0x20000000, LENGTH = 8K
}

_estack = ORIGIN(RAM) + LENGTH(RAM);

SECTIONS
{
    /* -------------------------
       Bootloader Interrupt Vector Table
       ------------------------- */
    .isr_vector :
    {
        . = ALIGN(4);
        KEEP(*(.isr_vector))
        . = ALIGN(4);
    } > BOOTLOADER

    /* -------------------------
       Bootloader code + constants
       ------------------------- */
    .text :
    {
        . = ALIGN(4);

        *(.text)
        *(.text.*)

        *(.rodata)
        *(.rodata.*)

        . = ALIGN(4);

        _etext = .;
    } > BOOTLOADER

    /* -------------------------
       Persistent bootloader state
       ------------------------- */
    .bootloader_state 0x00003F00 :
    {
        . = ALIGN(4);
        KEEP(*(.bootloader_state))
        . = ALIGN(4);
    } > BOOTLOADER

    /* -------------------------
       Initialized data
       ------------------------- */
    .data :
    {
        . = ALIGN(4);

        _sdata = .;

        *(.data)
        *(.data.*)

        . = ALIGN(4);

        _edata = .;
    } > RAM AT > BOOTLOADER

    /* Address in FLASH where .data is stored */
    _sidata = LOADADDR(.data);

    /* -------------------------
       Uninitialized data
       ------------------------- */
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
