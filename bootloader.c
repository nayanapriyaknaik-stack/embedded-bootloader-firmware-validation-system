#include "bootloader_state.h"
#include <stdint.h>

#define APPLICATION_ADDRESS        0x00004000U
#define FIRMWARE_METADATA_ADDRESS  0x00004078U
#define FIRMWARE_MAGIC             0x46574D47U

#define APPLICATION_FLASH_START    0x00004000U
#define APPLICATION_FLASH_END      0x00010000U
#define MAX_FIRMWARE_IMAGE_SIZE    0x0000C000U

typedef void (*application_entry_t)(void);

typedef struct
{
    uint32_t magic;
    uint32_t version;
    uint32_t image_size;
    uint32_t crc32;

} firmware_metadata_t;


/*
 * Persistent bootloader state.
 *
 * This object is placed by the linker at:
 *
 *     0x00003F00
 *
 * It represents the currently active firmware
 * version and update status.
 */
__attribute__((section(".bootloader_state")))
const BootloaderState bootloader_state =
{
    .magic = BOOTLOADER_STATE_MAGIC,
    .active_version = 1U,
    .pending_version = 2U,
    .update_state = UPDATE_STATE_PENDING,
    .reserved = 0U
};

/*
 * Calculate standard CRC32.
 *
 * Polynomial:
 *     0xEDB88320
 *
 * Initial value:
 *     0xFFFFFFFF
 *
 * Final XOR:
 *     0xFFFFFFFF
 */
static uint32_t CalculateCRC32(
    const uint8_t *data,
    uint32_t length)
{
    uint32_t crc = 0xFFFFFFFFU;

    for (uint32_t i = 0U; i < length; i++)
    {
        crc ^= data[i];

        for (uint32_t bit = 0U; bit < 8U; bit++)
        {
            if (crc & 1U)
            {
                crc = (crc >> 1U) ^ 0xEDB88320U;
            }
            else
            {
                crc >>= 1U;
            }
        }
    }

    return ~crc;
}


/*
 * Get firmware metadata from the application image.
 */
static const firmware_metadata_t *GetFirmwareMetadata(void)
{
    return (const firmware_metadata_t *)FIRMWARE_METADATA_ADDRESS;
}


/*
 * Validate firmware metadata and CRC32.
 *
 * Checks:
 *
 *     1. Metadata pointer
 *     2. Firmware magic
 *     3. Image size
 *     4. CRC32 integrity
 *
 * Firmware version is intentionally checked separately
 * by IsFirmwareVersionAllowed().
 */
static int ValidateFirmwareMetadata(
    const firmware_metadata_t *metadata)
{
    if (metadata == 0)
    {
        return 0;
    }


    /*
     * Validate firmware magic.
     */
    if (metadata->magic != FIRMWARE_MAGIC)
    {
        return 0;
    }


    /*
     * Validate image size.
     *
     * Application flash:
     *
     *     0x4000 -> 0x10000
     *
     * Maximum image size:
     *
     *     0xC000 bytes
     */
    if (metadata->image_size == 0U)
    {
        return 0;
    }

    if (metadata->image_size > MAX_FIRMWARE_IMAGE_SIZE)
    {
        return 0;
    }


    /*
     * Metadata itself occupies the final
     * 16 bytes of the firmware image.
     *
     * Therefore the CRC covers:
     *
     *     APPLICATION_ADDRESS
     *
     * through
     *
     *     metadata start
     */
    if (metadata->image_size < sizeof(firmware_metadata_t))
    {
        return 0;
    }


    uint32_t crc_length =
        metadata->image_size - sizeof(firmware_metadata_t);


    uint32_t calculated_crc =
        CalculateCRC32(
            (const uint8_t *)APPLICATION_ADDRESS,
            crc_length);


    if (calculated_crc != metadata->crc32)
    {
        return 0;
    }


    return 1;
}


/*
 * Validate persistent bootloader state.
 *
 * The state is valid only when:
 *
 *     - Magic number is correct
 *     - Active version is non-zero
 *     - Update state is recognized
 */
static int IsBootloaderStateValid(void)
{
    if (bootloader_state.magic != BOOTLOADER_STATE_MAGIC)
    {
        return 0;
    }


    if (bootloader_state.active_version == 0U)
    {
        return 0;
    }


    if (bootloader_state.update_state != UPDATE_STATE_IDLE &&
        bootloader_state.update_state != UPDATE_STATE_PENDING &&
        bootloader_state.update_state != UPDATE_STATE_CONFIRMED)
    {
        return 0;
    }


    return 1;
}


/*
 * Check firmware version against the currently
 * active firmware version.
 *
 * Anti-rollback policy:
 *
 *     New version > active version  -> ACCEPT
 *     New version <= active version -> REJECT
 */
static int IsFirmwareVersionAllowed(
    const firmware_metadata_t *metadata)
{
    if (metadata == 0)
    {
        return 0;
    }


    if (metadata->version <= bootloader_state.active_version)
    {
        return 0;
    }


    return 1;
}
/*
 * Determine whether the bootloader should attempt
 * to boot the application.
 *
 * State policy:
 *
 *     IDLE       -> allow normal firmware validation
 *     PENDING    -> allow only a newer pending version
 *                   that matches the application version
 *     CONFIRMED  -> allow normal firmware validation
 *
 * Any unknown state must be rejected.
 */
static int IsUpdateStateAllowed(
    const firmware_metadata_t *metadata)
{
    if (metadata == 0)
    {
        return 0;
    }

    switch (bootloader_state.update_state)
    {
        case UPDATE_STATE_IDLE:
            return 1;

        case UPDATE_STATE_PENDING:
            if (bootloader_state.pending_version == 0U)
            {
                return 0;
            }

            if (metadata->version !=
                bootloader_state.pending_version)
            {
                return 0;
            }

            if (metadata->version <=
                bootloader_state.active_version)
            {
                return 0;
            }

            return 1;

        case UPDATE_STATE_CONFIRMED:
            return 1;

        default:
            return 0;
    }
}

/*
 * Jump to the application.
 */
static void JumpToApplication(uint32_t application_address)
{
    /*
     * Disable interrupts before transferring control
     * to the application.
     */
    __asm volatile (
        "cpsid i"
        :
        :
        : "memory"
    );

    /*
     * Set the Vector Table Offset Register to the
     * application's vector table.
     *
     * Application vector table:
     *
     *     0x00004000
     */
    volatile uint32_t *vtor =
        (volatile uint32_t *)0xE000ED08U;

    *vtor = application_address;

    /*
     * Ensure the VTOR update is visible before
     * continuing with the application handoff.
     */
    __asm volatile (
        "dsb"
        :
        :
        : "memory"
    );

    __asm volatile (
        "isb"
        :
        :
        : "memory"
    );

    /*
     * Read application's initial stack pointer.
     */
    uint32_t application_stack =
        *(volatile uint32_t *)application_address;

    /*
     * Read application's Reset_Handler address.
     */
    uint32_t application_reset_handler =
        *(volatile uint32_t *)(application_address + 4U);

    /*
     * Create function pointer to application's
     * Reset_Handler.
     */
    application_entry_t application_entry =
        (application_entry_t)application_reset_handler;

    /*
     * Set Main Stack Pointer to application's
     * initial stack value.
     */
    __asm volatile (
        "msr msp, %0"
        :
        : "r" (application_stack)
        : "memory"
    );

    /*
     * Jump to application's Reset_Handler.
     */
    application_entry();

    /*
     * Application should never return.
     */
    while (1)
    {
    }
}


/*
 * Bootloader entry point.
 */
 int main(void)
{
    const firmware_metadata_t *metadata =
        GetFirmwareMetadata();

    /*
     * Validate bootloader state and firmware integrity
     * before deciding whether to boot the application.
     */
    if (!IsBootloaderStateValid())
    {
        while (1)
        {
        }
    }

    if (!ValidateFirmwareMetadata(metadata))
    {
        while (1)
        {
        }
    }

    /*
     * CONFIRMED firmware:
     *
     * The currently active firmware is already trusted.
     * It must be allowed to boot when its version matches
     * the active version.
     */
    if (bootloader_state.update_state == UPDATE_STATE_CONFIRMED)
    {
        if (metadata->version == bootloader_state.active_version)
        {
            JumpToApplication(APPLICATION_ADDRESS);
        }

        while (1)
        {
        }
    }

    /*
     * IDLE state:
     *
     * Accept only a firmware version newer than the
     * currently active version.
     */
    if (bootloader_state.update_state == UPDATE_STATE_IDLE)
    {
        if (IsFirmwareVersionAllowed(metadata))
        {
            JumpToApplication(APPLICATION_ADDRESS);
        }

        while (1)
        {
        }
    }

    /*
     * PENDING state:
     *
     * The firmware must match the pending version and
     * must be newer than the currently active version.
     */
    if (bootloader_state.update_state == UPDATE_STATE_PENDING)
    {
        if (IsFirmwareVersionAllowed(metadata) &&
            IsUpdateStateAllowed(metadata))
        {
            JumpToApplication(APPLICATION_ADDRESS);
        }

        while (1)
        {
        }
    }

    /*
     * Unknown state.
     */
    while (1)
    {
    }
}
