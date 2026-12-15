import pytest


def test_tv_reboot_and_mt7921_init(uart, adb):
    """
    Kich ban: Reboot TV (qua ADB hoac rut/cam nguon thu cong) va do thoi gian init Wi-Fi.
    Ky vong: Driver nhan dien 'MT7921 dongle detected' trong < 25s va khong Kernel Panic.
    """
    if adb.is_connected():
        adb.reboot()
    else:
        print("\n[THU CONG] Vui long AC Off/On TV ngay bay gio de bat dau do log boot...")

    passed, boot_sec, logs, err = uart.wait_for_pattern(
        expected_regex=r"wlan_dongle_detect.*MT7921 dongle detected",
        timeout_sec=45.0,
    )

    assert passed, (
        f"Loi trong qua trinh khoi dong TV ({err}).\n"
        f"Log gan nhat:\n" + "\n".join(logs[-20:])
    )
    assert boot_sec < 25.0, (
        f"Thoi gian khoi tao Wi-Fi qua cham: {boot_sec:.2f}s (KPI yeu cau < 25s)"
    )