from pathlib import Path
import struct
import zlib

FIRMWARE_DIR = Path("build")

MAGIC = 0x46574D47
ACTIVE_VERSION = 1
MAX_IMAGE_SIZE = 0xC000

METADATA_OFFSET = 0x4078
APPLICATION_OFFSET = 0x4000
METADATA_SIZE = 16


def validate_firmware(path):
    data = Path(path).read_bytes()

    print(f"\nTesting: {path}")

    # Basic size check
    if len(data) < APPLICATION_OFFSET + METADATA_SIZE:
        return False, "Firmware image too small"

    # Read metadata
    magic, version, image_size, stored_crc = struct.unpack_from(
        "<IIII",
        data,
        METADATA_OFFSET
    )

    print(f"  Magic          : {hex(magic)}")
    print(f"  Version        : {version}")
    print(f"  Active Version : {ACTIVE_VERSION}")
    print(f"  Image size     : {hex(image_size)}")
    print(f"  Stored CRC     : {hex(stored_crc)}")

    # Magic validation
    if magic != MAGIC:
        return False, "Invalid magic"

    # Anti-rollback validation
    if version <= ACTIVE_VERSION:
        return False, "Firmware version rejected (anti-rollback)"

    # Image size validation
    if image_size == 0 or image_size > MAX_IMAGE_SIZE:
        return False, "Invalid image size"

    if image_size < METADATA_SIZE:
        return False, "Image size smaller than metadata"

    # CRC validation
    crc_length = image_size - METADATA_SIZE

    application_data = data[
        APPLICATION_OFFSET:
        APPLICATION_OFFSET + crc_length
    ]

    calculated_crc = zlib.crc32(application_data) & 0xFFFFFFFF

    print(f"  Calculated CRC: {hex(calculated_crc)}")

    if calculated_crc != stored_crc:
        return False, "CRC mismatch"

    return True, "Firmware valid"


def main():
    tests = [
    ("build/firmware_version2.bin", True),
    ("build/firmware_crc_valid.bin", False),
    ("build/firmware_version0.bin", False),
    ("build/firmware_version2_crc_bad.bin", False),
    ("build/firmware_version2_bad_size.bin", False),
]

    passed = 0

    print("=" * 60)
    print("EMBEDDED BOOTLOADER FIRMWARE VALIDATION TEST")
    print("=" * 60)

    for filename, expected_valid in tests:

        valid, reason = validate_firmware(filename)

        if valid == expected_valid:
            print(f"  RESULT: PASS ({reason})")
            passed += 1
        else:
            print(f"  RESULT: FAIL (unexpected result: {reason})")

    print("\n" + "=" * 60)
    print(f"TEST RESULT: {passed}/{len(tests)} TESTS PASSED")
    print("=" * 60)

    if passed != len(tests):
        raise SystemExit(1)


if __name__ == "__main__":
    main()
