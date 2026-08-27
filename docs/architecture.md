# Embedded Bootloader System Architecture

## System Overview

```text
                         ARM Cortex-M3
                              │
                              │ RESET
                              ▼
                 ┌─────────────────────────┐
                 │      BOOTLOADER         │
                 │      0x00000000         │
                 │        16 KB            │
                 └────────────┬────────────┘
                              │
                              ▼
                 ┌─────────────────────────┐
                 │ Firmware Metadata Check │
                 │                         │
                 │ • Magic Number          │
                 │ • Version               │
                 │ • Image Size            │
                 │ • CRC32                 │
                 └────────────┬────────────┘
                              │
                              ▼
                 ┌─────────────────────────┐
                 │ Firmware Validation     │
                 │                         │
                 │ • Size Validation       │
                 │ • CRC32 Verification    │
                 │ • Version Validation    │
                 │ • Anti-Rollback         │
                 └────────────┬────────────┘
                              │
                              ▼
                 ┌─────────────────────────┐
                 │ Update State Validation │
                 │                         │
                 │ IDLE                    │
                 │ PENDING                 │
                 │ CONFIRMED               │
                 └────────────┬────────────┘
                              │
                         VALID FIRMWARE
                              │
                              ▼
                 ┌─────────────────────────┐
                 │ Application Handoff     │
                 │                         │
                 │ • Disable Interrupts    │
                 │ • Set VTOR              │
                 │ • Load MSP              │
                 │ • Jump to Reset_Handler │
                 └────────────┬────────────┘
                              │
                              ▼
                 ┌─────────────────────────┐
                 │      APPLICATION        │
                 │      0x00004000         │
                 │        48 KB            │
                 └─────────────────────────┘




                 Cortex-M3 Flash
0x00000000
┌──────────────────────────────┐
│                              │
│       BOOTLOADER             │
│                              │
│       16 KB                  │
│                              │
│ Vector Table                 │
│ Validation Logic             │
│ CRC32                        │
│ Version Checks               │
│ Update State Machine         │
│ Application Handoff          │
│                              │
├──────────────────────────────┤
│                              │
│       APPLICATION            │
│                              │
│       48 KB                  │
│                              │
│ Vector Table                 │
│ Application Code             │
│ Firmware Metadata            │
│                              │
│                              │
└──────────────────────────────┘
0x00010000

Firmware Image
      │
      ▼
Check Magic Number
      │
      ├── FAIL ──► Reject Firmware
      │
      ▼
Check Image Size
      │
      ├── FAIL ──► Reject Firmware
      │
      ▼
Calculate CRC32
      │
      ├── Mismatch ──► Reject Firmware
      │
      ▼
Check Firmware Version
      │
      ├── Rollback ──► Reject Firmware
      │
      ▼
Check Update State
      │
      ├── Invalid ──► Reject Firmware
      │
      ▼
Accept Firmware
      │
      ▼
Transfer Control
      │
      ▼
Application

---


Application Handoff

The bootloader performs the following sequence before transferring control:

Disable interrupts.
Set the Vector Table Offset Register (VTOR) to 0x00004000.
Execute data and instruction synchronization barriers.
Read the application's initial stack pointer.
Read the application's Reset_Handler.
Load the application's stack pointer into MSP.
Branch to the application's reset handler.
Application execution begins.

---



UPDATE STATE MACHINE


                 ┌─────────────┐
                 │     IDLE    │
                 └──────┬──────┘
                        │
                  New Firmware
                        │
                        ▼
                 ┌─────────────┐
                 │   PENDING   │
                 └──────┬──────┘
                        │
                  Valid Boot
                        │
                        ▼
                 ┌─────────────┐
                 │  CONFIRMED  │
                 └─────────────┘




---

## Detailed System Architecture

The complete system architecture, memory map, firmware validation flow,
application handoff sequence, and update-state machine are documented here:

[View Detailed Architecture](docs/architecture.md)

---


