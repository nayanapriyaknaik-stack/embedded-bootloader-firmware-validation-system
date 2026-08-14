#include <stdint.h>

#define APPLICATION_ADDRESS       0x00004000U
#define FIRMWARE_METADATA_ADDRESS 0x00004078U
#define FIRMWARE_MAGIC            0x46574D47U
#define FIRMWARE_VERSION          1U

typedef void (*application_entry_t)(void);

typedef struct
{
    uint32_t magic;
    uint32_t version;
    uint32_t image_size;
    uint32_t crc32;

} firmware_metadata_t;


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

    for (uint32_t i = 0; i < length; i++)
    {
        crc ^= data[i];

        for (uint32_t bit = 0; bit < 8U; bit++)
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
 */
static int ValidateFirmwareMetadata(
    const firmware_metadata_t *metadata)
{
    if (metadata == 0)
    {
        return 0;
    }


    /*
     * Validate firmware magic number.
     */
    if (metadata->magic != FIRMWARE_MAGIC)
    {
        return 0;
    }


    /*
     * Validate firmware version.
     */
    if (metadata->version != FIRMWARE_VERSION)
    {
        return 0;
    }


    /*
     * Validate firmware image size.
     *
     * Application Flash region:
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

    if (metadata->image_size > 0xC000U)
    {
        return 0;
    }


    /*
     * Validate CRC32.
     *
     * The final 16 bytes of the application image
     * contain the firmware metadata.
     *
     * Therefore CRC32 covers:
     *
     *     application start
     *     through
     *     metadata start
     *
     * For the current image:
     *
     *     image_size = 0x88
     *     metadata   = 0x10 bytes
     *     CRC length = 0x78 bytes
     */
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
 * Jump to the application.
 */
static void JumpToApplication(uint32_t application_address)
{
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
     * Validate firmware before execution.
     *
     * Validation currently includes:
     *
     *     - Magic number
     *     - Firmware version
     *     - Image size
     *     - CRC32 integrity

     */
    if (ValidateFirmwareMetadata(metadata))
    {
        JumpToApplication(APPLICATION_ADDRESS);
    }


    /*
     * Firmware is invalid.
     *
     * Stay in bootloader recovery state.
     */
    while (1)
    {
    }
}
