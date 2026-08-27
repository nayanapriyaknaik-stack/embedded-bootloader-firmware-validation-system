#include <stdint.h>
#include "firmware_metadata.h"

volatile uint32_t counter = 0;

/*
 * Firmware metadata.
 *
 * Version 2 is intentionally newer than the bootloader's
 * currently active version 1.
 *
 * The CRC32 field is initially zero and is populated by
 * the firmware image generation step.
 */
__attribute__((section(".firmware_metadata")))
const FirmwareMetadata firmware_metadata =
{
    .magic = FIRMWARE_MAGIC,
    .version = 2U,
    .image_size = 0x88U,
    .crc32 = 0U
};

int main(void)
{
    while (1)
    {
        counter++;
    }
}