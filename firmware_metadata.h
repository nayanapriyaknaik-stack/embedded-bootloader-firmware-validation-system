#ifndef FIRMWARE_METADATA_H
#define FIRMWARE_METADATA_H

#include <stdint.h>

/*
 * Firmware metadata stored alongside the application image.
 *
 * This structure will later be used by the bootloader
 * to validate firmware before execution.
 */

#define FIRMWARE_MAGIC 0x46574D47U

typedef struct
{
    uint32_t magic;
    uint32_t version;
    uint32_t image_size;
    uint32_t crc32;

} FirmwareMetadata;

#endif
