#ifndef BOOTLOADER_STATE_H
#define BOOTLOADER_STATE_H

#include <stdint.h>

#define BOOTLOADER_STATE_MAGIC 0x53544154U

/*
 * Firmware update states.
 */
#define UPDATE_STATE_IDLE       0U
#define UPDATE_STATE_PENDING    1U
#define UPDATE_STATE_CONFIRMED  2U

/*
 * Persistent bootloader state.
 *
 * Layout:
 *
 *     +0x00 : magic
 *     +0x04 : active firmware version
 *     +0x08 : pending firmware version
 *     +0x0C : update state
 *     +0x10 : reserved (future use)
 */
typedef struct
{
    uint32_t magic;
    uint32_t active_version;
    uint32_t pending_version;
    uint32_t update_state;
    uint32_t reserved;

} BootloaderState;

#endif