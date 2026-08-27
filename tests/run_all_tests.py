import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BUILD = ROOT / "build"


def run(command):
    print("\n" + "=" * 64)
    print("RUNNING:", " ".join(command))
    print("=" * 64)

    result = subprocess.run(command, cwd=ROOT)

    if result.returncode != 0:
        print("\nTEST FAILED")
        sys.exit(result.returncode)


print("=" * 64)
print("EMBEDDED BOOTLOADER COMPLETE TEST SUITE")
print("=" * 64)

# ------------------------------------------------------------
# Build
# ------------------------------------------------------------

run([
    "ninja",
    "-C",
    "build"
])

# ------------------------------------------------------------
# Generate application binary
# ------------------------------------------------------------

run([
    "arm-none-eabi-objcopy",
    "-O",
    "binary",
    str(BUILD / "application.elf"),
    str(BUILD / "application.bin")
])

# ------------------------------------------------------------
# Generate firmware test images
# ------------------------------------------------------------

run([
    "python",
    "tests/generate_firmware_images.py"
])

# ------------------------------------------------------------
# Firmware validation tests
# ------------------------------------------------------------

run([
    "python",
    "tests/test_firmware_validation.py"
])

# ------------------------------------------------------------
# Bootloader state-machine tests
# ------------------------------------------------------------

run([
    "python",
    "tests/test_bootloader_state.py"
])

print("\n" + "=" * 64)
print("ALL AUTOMATED TESTS PASSED")
print("=" * 64)
