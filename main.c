#include <stdint.h>
#include "firmware_metadata.h"

volatile uint32_t counter = 0;

/*
 * Firmware metadata.
 *
 * CRC32 will be calculated later.
 * For now, crc32 is set to zero.
 */
__attribute__((section(".firmware_metadata")))
const FirmwareMetadata firmware_metadata =
{
    .magic = FIRMWARE_MAGIC,
    .version = 1,
    .image_size = 0x88,
    .crc32 = 0
};

int main(void)
{
    while (1)
    {
        counter++;
    }

    return 0;
}
