from enum import IntEnum


class UpdateState(IntEnum):
    IDLE = 0
    PENDING = 1
    CONFIRMED = 2


ACTIVE_VERSION = 1


def is_update_state_allowed(
    update_state,
    active_version,
    pending_version,
    firmware_version
):
    """
    Host-side model of IsUpdateStateAllowed()
    in bootloader.c.
    """

    if update_state == UpdateState.IDLE:
        return True

    if update_state == UpdateState.PENDING:
        if pending_version == 0:
            return False

        if firmware_version != pending_version:
            return False

        if firmware_version <= active_version:
            return False

        return True

    if update_state == UpdateState.CONFIRMED:
        return True

    return False


def run_test(
    name,
    update_state,
    active_version,
    pending_version,
    firmware_version,
    expected
):
    result = is_update_state_allowed(
        update_state,
        active_version,
        pending_version,
        firmware_version
    )

    status = "PASS" if result == expected else "FAIL"

    print(
        f"{status}: {name}"
        f" | state={update_state}"
        f" | active={active_version}"
        f" | pending={pending_version}"
        f" | firmware={firmware_version}"
    )

    return result == expected


def main():
    print("=" * 70)
    print("BOOTLOADER UPDATE STATE MACHINE TEST")
    print("=" * 70)

    tests = [
        (
            "IDLE accepts newer firmware",
            UpdateState.IDLE,
            1,
            0,
            2,
            True
        ),
        (
            "CONFIRMED accepts newer firmware",
            UpdateState.CONFIRMED,
            1,
            0,
            2,
            True
        ),
        (
            "PENDING accepts matching newer firmware",
            UpdateState.PENDING,
            1,
            2,
            2,
            True
        ),
        (
            "PENDING rejects wrong firmware version",
            UpdateState.PENDING,
            1,
            2,
            3,
            False
        ),
        (
            "PENDING rejects rollback firmware",
            UpdateState.PENDING,
            1,
            2,
            1,
            False
        ),
        (
            "PENDING rejects zero pending version",
            UpdateState.PENDING,
            1,
            0,
            2,
            False
        ),
        (
            "Unknown state is rejected",
            99,
            1,
            2,
            2,
            False
        ),
    ]

    passed = 0

    for test in tests:
        if run_test(*test):
            passed += 1

    print("\n" + "=" * 70)
    print(f"TEST RESULT: {passed}/{len(tests)} TESTS PASSED")
    print("=" * 70)

    if passed != len(tests):
        raise SystemExit(1)


if __name__ == "__main__":
    main()
