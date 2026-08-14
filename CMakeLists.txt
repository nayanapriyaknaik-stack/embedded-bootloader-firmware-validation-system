cmake_minimum_required(VERSION 3.20)

# ============================================================
# Bare-metal ARM Cortex-M3 Bootloader + Application
# ============================================================

set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)

set(CMAKE_C_COMPILER arm-none-eabi-gcc)
set(CMAKE_ASM_COMPILER arm-none-eabi-gcc)

set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

project(embedded_bootloader C ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# ============================================================
# Common ARM compiler options
# ============================================================

set(ARM_COMPILE_OPTIONS
    -mcpu=cortex-m3
    -mthumb
    -mfloat-abi=soft
    -ffreestanding
    -fdata-sections
    -ffunction-sections
    -g
    -Wall
    -Wextra
)

# ============================================================
# BOOTLOADER
#
# Located at:
#   FLASH = 0x00000000
#   Size  = 16 KB
# ============================================================

add_executable(bootloader
    bootloader_startup.c
    bootloader.c
)

target_compile_options(bootloader PRIVATE
    ${ARM_COMPILE_OPTIONS}
)

target_link_options(bootloader PRIVATE
    -mcpu=cortex-m3
    -mthumb
    -mfloat-abi=soft
    -T${CMAKE_SOURCE_DIR}/linker_bootloader.ld
    -nostdlib
    -Wl,--gc-sections
    -Wl,-Map=${CMAKE_BINARY_DIR}/bootloader.map
)

set_target_properties(bootloader PROPERTIES
    SUFFIX ".elf"
)

# ============================================================
# APPLICATION
#
# Located at:
#   FLASH = 0x00004000
#   Size  = 48 KB
# ============================================================

add_executable(application
    startup.c
    main.c
)

target_compile_options(application PRIVATE
    ${ARM_COMPILE_OPTIONS}
)

target_link_options(application PRIVATE
    -mcpu=cortex-m3
    -mthumb
    -mfloat-abi=soft
    -T${CMAKE_SOURCE_DIR}/linker_application.ld
    -nostdlib
    -Wl,--gc-sections
    -Wl,-Map=${CMAKE_BINARY_DIR}/application.map
)

set_target_properties(application PROPERTIES
    SUFFIX ".elf"
)
