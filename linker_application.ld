ENTRY(Reset_Handler)

MEMORY
{
    FLASH (rx)  : ORIGIN = 0x00004000, LENGTH = 48K
    RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 8K
}

_estack = ORIGIN(RAM) + LENGTH(RAM);

SECTIONS
{
    /* -------------------------
       Application Vector Table
       ------------------------- */
    .isr_vector :
    {
        . = ALIGN(4);
        KEEP(*(.isr_vector))
        . = ALIGN(4);
    } > FLASH

    /* -------------------------
       Application Code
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
    } > FLASH

    /* -------------------------
       Firmware Metadata
       ------------------------- */
    .firmware_metadata :
    {
        . = ALIGN(4);

        __firmware_metadata_start = .;

        KEEP(*(.firmware_metadata))

        . = ALIGN(4);

        __firmware_metadata_end = .;
    } > FLASH

    /* -------------------------
       Initialized Data
       ------------------------- */
    .data :
    {
        . = ALIGN(4);

        _sdata = .;

        *(.data)
        *(.data.*)

        . = ALIGN(4);

        _edata = .;
    } > RAM AT > FLASH

    _sidata = LOADADDR(.data);

    /* -------------------------
       BSS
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
