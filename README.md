# Embedded Bootloader & Firmware Update Validation System

![ARM Cortex-M3](https://img.shields.io/badge/Architecture-ARM%20Cortex--M3-blue)
![Language](https://img.shields.io/badge/Language-C-green)
![Build](https://img.shields.io/badge/Build-CMake%20%7C%20Ninja-orange)
![Testing](https://img.shields.io/badge/Tests-12%2F12%20PASS-brightgreen)
![Simulation](https://img.shields.io/badge/Simulation-QEMU-purple)
![Debugging](https://img.shields.io/badge/Debug-GDB-red)

A Cortex-M3 embedded bootloader designed to validate application firmware before transferring execution.

The system implements firmware metadata validation, image-size validation, CRC32 integrity verification, firmware version checking, anti-rollback protection, update-state validation, and controlled bootloader-to-application handoff.

The project is developed and validated using ARM GCC, CMake, Ninja, QEMU, GDB, and Python-based automated tests.

---

## Overview

The bootloader is responsible for deciding whether an application firmware image is safe and valid to execute.

The boot process follows this sequence:

```text
Reset
  │
  ▼
Bootloader
  │
  ├── Validate firmware metadata
  ├── Validate image size
  ├── Calculate and verify CRC32
  ├── Validate firmware version
  ├── Apply anti-rollback protection
  ├── Validate update state
  │
  ▼
Application Handoff
  │
  ├── Relocate VTOR
  ├── Load application MSP
  └── Jump to application Reset_Handler
  │
  ▼
Application Execution
```

---

## Key Features

- ARM Cortex-M3 bootloader
- Dedicated bootloader and application flash regions
- Application vector table relocation
- Firmware metadata validation
- Firmware image-size validation
- CRC32 integrity verification
- Firmware version validation
- Anti-rollback protection
- Idle / Pending / Confirmed update states
- Persistent bootloader state
- Controlled Main Stack Pointer (MSP) handoff
- Vector Table Offset Register (VTOR) relocation
- QEMU target simulation
- GDB runtime debugging
- Python-based automated validation
- Automated firmware test-image generation

---
## Architecture Diagram

The following diagram illustrates the complete bootloader validation and application handoff flow.



## System Architecture

<p align="center">
  <img src="docs/architecture.svg" alt="Embedded Bootloader System Architecture" width="850">
</p>

```text
                         EMBEDDED BOOTLOADER SYSTEM
┌───────────────────────────────────────────────────────────────┐
│                         ARM CORTEX-M3                         │
│                                                               │
│  ┌─────────────────────────────────────────────────────────┐  │
│  │                  BOOTLOADER                             │  │
│  │                  0x00000000                             │  │
│  │                                                         │  │
│  │  Vector Table                                           │  │
│  │       │                                                 │  │
│  │       ▼                                                 │  │
│  │  Firmware Metadata Validation                           │  │
│  │       │                                                 │  │
│  │       ▼                                                 │  │
│  │  Image Size Validation                                  │  │
│  │       │                                                 │  │
│  │       ▼                                                 │  │
│  │  CRC32 Integrity Check                                  │  │
│  │       │                                                 │  │
│  │       ▼                                                 │  │
│  │  Firmware Version Check                                 │  │
│  │       │                                                 │  │
│  │       ▼                                                 │  │
│  │  Anti-Rollback Check                                    │  │
│  │       │                                                 │  │
│  │       ▼                                                 │  │
│  │  Update State Validation                                │  │
│  │       │                                                 │  │
│  │       ▼                                                 │  │
│  │  Application Handoff                                    │  │
│  └──────────────────────┬──────────────────────────────────┘  │
│                         │                                     │
│                         │ VTOR = 0x00004000                   │
│                         │ MSP = Application MSP               │
│                         ▼                                     │
│  ┌─────────────────────────────────────────────────────────┐  │
│  │                  APPLICATION                            │  │
│  │                  0x00004000                             │  │
│  │                                                         │  │
│  │  Vector Table                                           │  │
│  │       │                                                 │  │
│  │       ▼                                                 │  │
│  │  Reset_Handler                                          │  │
│  │       │                                                 │  │
│  │       ▼                                                 │  │
│  │  main()                                                 │  │
│  │       │                                                 │  │
│  │       ▼                                                 │  │
│  │  Runtime Counter                                        │  │
│  │                                                         │  │
│  │  Firmware Metadata                                     │  │
│  └─────────────────────────────────────────────────────────┘  │
└───────────────────────────────────────────────────────────────┘
```

---

## Memory Map

The Cortex-M3 flash space is configured as a 64 KB region.

```text
Cortex-M3 Flash
0x00000000 ┌──────────────────────────────┐
           │                              │
           │       BOOTLOADER             │
           │                              │
           │       16 KB                  │
           │                              │
           │  Vector Table                │
           │  Validation Logic            │
           │  CRC32                       │
           │  Version Checks              │
           │  Update State Machine        │
           │                              │
0x00003EFF ├──────────────────────────────┤
           │                              │
0x00003F00 │ Persistent Bootloader State  │
           │                              │
           │ magic                        │
           │ active_version               │
           │ pending_version              │
           │ update_state                 │
           │ reserved                     │
           │                              │
0x00003FFF ├──────────────────────────────┤
           │                              │
           │       APPLICATION            │
0x00004000 │                              │
           │       48 KB allocated        │
           │       flash region           │
           │                              │
           │  Vector Table                │
           │  Reset Handler               │
           │  Application Code            │
           │  Firmware Metadata           │
           │                              │
0x0000FFFF └──────────────────────────────┘
```

### Memory regions

| Region | Address | Size |
|---|---:|---:|
| Bootloader | `0x00000000` | 16 KB |
| Persistent state | `0x00003F00` | 20 bytes |
| Application | `0x00004000` | 48 KB |
| Total flash | `0x00000000` – `0x0000FFFF` | 64 KB |

---

## Firmware Image Format

The application image contains a vector table followed by application code and firmware metadata.

The firmware metadata is located at:

```text
0x00004078
```

Metadata structure:

```text
+0x00  Firmware Magic
+0x04  Firmware Version
+0x08  Image Size
+0x0C  CRC32
```

Example validated firmware image:

```text
Magic        : 0x46574D47
Version      : 2
Image Size   : 0x88
CRC32        : 0x1961F2F1
```

---

## Firmware Validation Flow

```text
                    ┌─────────────┐
                    │    RESET    │
                    └──────┬──────┘
                           │
                           ▼
                  ┌─────────────────┐
                  │ Start Bootloader│
                  └────────┬────────┘
                           │
                           ▼
                  ┌─────────────────┐
                  │ Read Metadata   │
                  └────────┬────────┘
                           │
                           ▼
                  ┌─────────────────┐
                  │ Metadata Valid? │
                  └──────┬─────┬────┘
                         │NO   │YES
                         ▼     ▼
                      REJECT  Validate Size
                                   │
                                   ▼
                              Calculate CRC32
                                   │
                                   ▼
                              CRC Matches?
                               /       \
                             NO         YES
                             │           │
                             ▼           ▼
                          REJECT    Check Version
                                         │
                                         ▼
                                  Anti-Rollback Check
                                         │
                                         ▼
                                  Check Update State
                                         │
                                         ▼
                                   Valid Firmware?
                                    /          \
                                  NO            YES
                                  │              │
                                  ▼              ▼
                               REJECT       Jump to App
```

---

## CRC32 Integrity Validation

The bootloader calculates CRC32 over the firmware image and compares the calculated value against the CRC stored in the firmware metadata.

```text
Firmware Image
      │
      ▼
Calculate CRC32
      │
      ├───────────────┐
      │               │
      ▼               ▼
Calculated CRC     Stored CRC
      │               │
      └───────┬───────┘
              ▼
          Compare
         /       \
       Match    Mismatch
        │          │
        ▼          ▼
      Valid      Reject
```

A CRC mismatch prevents execution of the firmware.

---

## Firmware Version & Anti-Rollback Protection

The bootloader maintains an active firmware version.

A firmware image is rejected when its version is not allowed by the current bootloader state.

Example:

```text
Active Version = 1

Firmware Version 2
        │
        ▼
     Accepted

Firmware Version 1
        │
        ▼
     Rejected
   (anti-rollback)

Firmware Version 0
        │
        ▼
     Rejected
   (anti-rollback)
```

This prevents an older firmware image from being accepted after a newer version has become active.

---

## Update State Machine

The bootloader supports three update states:

```text
                 ┌─────────────┐
                 │    IDLE     │
                 └──────┬──────┘
                        │
                  New firmware
                        │
                        ▼
                 ┌─────────────┐
                 │   PENDING   │
                 └──────┬──────┘
                        │
                Matching firmware
                + valid version
                        │
                        ▼
                 ┌─────────────┐
                 │  CONFIRMED  │
                 └─────────────┘
```

### State behavior

| State | Behavior |
|---|---|
| IDLE | Accepts a valid newer firmware |
| PENDING | Requires the expected pending firmware version |
| CONFIRMED | Allows a valid firmware image |
| Unknown state | Rejected |

Additional protection is applied to the pending state:

- Zero pending version → rejected
- Wrong firmware version → rejected
- Rollback firmware → rejected

---

## Persistent Bootloader State

The bootloader state is stored at:

```text
0x00003F00
```

Structure:

```text
+0x00  magic
+0x04  active_version
+0x08  pending_version
+0x0C  update_state
+0x10  reserved
```

Example runtime state:

```text
Magic           : 0x53544154
Active Version  : 1
Pending Version : 2
Update State    : 1 (PENDING)
```

---

## Bootloader-to-Application Handoff

After successful firmware validation, the bootloader transfers control to the application.

The handoff performs:

1. Disable interrupts
2. Set VTOR to application vector table
3. Execute `DSB`
4. Execute `ISB`
5. Read application initial MSP
6. Read application `Reset_Handler`
7. Set MSP
8. Branch to application

Conceptually:

```text
Bootloader
    │
    ▼
VTOR = 0x00004000
    │
    ▼
Read Application MSP
    │
    ▼
MSP = Application MSP
    │
    ▼
Read Application Reset_Handler
    │
    ▼
Jump to Reset_Handler
    │
    ▼
Application main()
```

---

## Runtime Validation with QEMU and GDB

The target was simulated using QEMU:

```text
Machine : lm3s6965evb
CPU     : Cortex-M3
```

GDB was used to verify the bootloader-to-application transition.

### Verified runtime values

Application vector table:

```text
Application Base = 0x00004000

Initial MSP      = 0x20002000
Reset_Handler    = 0x00004009
```

This corresponds to:

```text
Initial MSP        = 0x20002000
Application Reset  = 0x00004009
```

After the bootloader handoff:

```text
VTOR = 0x00004000
```

The application `main()` was reached at:

```text
0x00004064
```

The application runtime counter was observed changing:

```text
Before: 0x01271DAE
After : 0x02180B44
```

This confirms that execution continued inside the application rather than remaining in the bootloader.

---

## Automated Testing

The project includes Python-based automated tests.

### Firmware validation tests

The following cases are tested:

```text
1. Valid newer firmware
2. Same-version firmware / anti-rollback
3. Older firmware / anti-rollback
4. CRC mismatch
5. Invalid image size
```

Result:

```text
5/5 TESTS PASSED
```

### Update state machine tests

The following cases are tested:

```text
1. IDLE accepts newer firmware
2. CONFIRMED accepts newer firmware
3. PENDING accepts matching firmware
4. PENDING rejects wrong version
5. PENDING rejects rollback firmware
6. PENDING rejects zero pending version
7. Unknown state is rejected
```

Result:

```text
7/7 TESTS PASSED
```

### Complete test result

```text
========================================
ALL AUTOMATED TESTS PASSED
========================================

Firmware validation : 5/5
State machine       : 7/7
Total               : 12/12
```

---

## Project Structure

```text
embedded_bootloader/
│
├── CMakeLists.txt
├── linker.ld
├── linker_bootloader.ld
│
├── bootloader.c
├── bootloader_state.h
├── bootloader_startup.c
│
├── main.c
│
├── tests/
│   ├── generate_firmware_images.py
│   ├── run_all_tests.py
│   ├── test_firmware_validation.py
│   └── test_bootloader_state.py
│
├── release/
│   ├── bootloader.bin
│   ├── bootloader.elf
│   ├── application.bin
│   ├── application.elf
│   ├── application_v2.bin
│   └── qemu_flash.bin
│
├── PROJECT_STATUS.txt
└── README.md
```

---

## Build

### Configure

The project uses CMake with the ARM GCC cross compiler.

### Build

```bash
ninja -C build
```

### Generate binary images

```bash
arm-none-eabi-objcopy -O binary build/bootloader.elf build/bootloader.bin
arm-none-eabi-objcopy -O binary build/application.elf build/application.bin
```

---

## Automated Test Execution

Run the complete validation suite:

```bash
python tests/run_all_tests.py
```

Expected result:

```text
5/5 firmware validation tests passed
7/7 update state tests passed
12/12 total tests passed
```

---

## QEMU Execution

A 64 KB flash image is constructed with:

```text
Bootloader → 0x00000000
Application → 0x00004000
```

QEMU target:

```bash
qemu-system-arm \
    -M lm3s6965evb \
    -cpu cortex-m3 \
    -nographic \
    -accel tcg,thread=single,tb-size=16 \
    -kernel release/qemu_flash.bin \
    -S \
    -gdb tcp::1234
```

GDB can then connect using:

```bash
gdb-multiarch build/bootloader.elf
```

and:

```gdb
target remote :1234
```

---

## Engineering Concepts Demonstrated

This project demonstrates practical embedded firmware concepts including:

- ARM Cortex-M startup and reset handling
- Vector table placement
- Linker-script based memory partitioning
- Firmware image layout
- CRC32 integrity checking
- Firmware metadata design
- Version management
- Anti-rollback protection
- Bootloader state machines
- Persistent firmware state
- VTOR relocation
- MSP initialization
- Application handoff
- Cross-compilation
- QEMU target simulation
- GDB remote debugging
- Automated firmware validation
- Negative testing
- Firmware release packaging

---

## Tools & Technologies

| Category | Technology |
|---|---|
| MCU Architecture | ARM Cortex-M3 |
| Language | C |
| Cross Compiler | ARM GCC |
| Build System | CMake |
| Build Tool | Ninja |
| Emulator | QEMU |
| Debugger | GDB / GDB-Multiarch |
| Test Automation | Python |
| Version Control | Git |

---

## Validation Summary

```text
┌─────────────────────────────────────────────┐
│        EMBEDDED BOOTLOADER VALIDATION       │
├─────────────────────────────────────────────┤
│ Firmware validation             5 / 5 PASS  │
│ Update state validation         7 / 7 PASS  │
│ Complete automated tests       12 / 12 PASS │
│                                             │
│ QEMU execution                       PASS   │
│ GDB debugging                        PASS   │
│ VTOR relocation                     PASS    │
│ Application handoff                 PASS    │
│ Application runtime                 PASS    │
└─────────────────────────────────────────────┘
```
---

## Runtime Validation Evidence

The bootloader-to-application handoff was verified using QEMU and GDB.

### Bootloader Entry

```text
PC = 0x00000008
SP = 0x20002000
VTOR = 0x00004000
Application main() = 0x00004064
Counter before = 0x01271DAE
Counter after  = 0x02180B44
```

---

## Future Improvements

Potential production-oriented extensions include:

- Secure Boot / cryptographic image authentication
- Digital signature verification
- Hardware-backed secure storage
- Flash erase/program driver
- Real firmware download interface
- CAN / CAN-FD firmware update transport
- UDS-based ECU reprogramming
- Watchdog integration
- Automatic rollback after failed application boot
- Firmware manifest and dependency management
- CI/CD based automated firmware validation
- Hardware target validation

---

## Project Status

**Completed**

The current implementation successfully validates firmware integrity, version compatibility, anti-rollback rules, update state, and application handoff, with automated testing and QEMU/GDB runtime verification.