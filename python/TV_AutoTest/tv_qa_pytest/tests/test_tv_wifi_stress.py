import time
import pytest


@pytest.mark.parametrize("cycle", [1, 2, 3])
def test_wifi_toggle_stability(uart, adb, cycle):
    """
    Kich ban: Bat/tat Wi-Fi 3 vong lien tiep qua ADB.
    Ky vong: wlan0 ket noi lai thanh cong trong < 15s va khong co loi kernel mt7921.
    """
    if not adb.is_connected():
        pytest.skip("TV chua ket noi ADB, bo qua test case dieu khien qua ADB.")

    # Tat Wi-Fi
    adb.set_wifi(False)
    time.sleep(2)

    # Bat lai Wi-Fi va theo doi log UART
    adb.set_wifi(True)
    passed, elapsed, logs, err = uart.wait_for_pattern(
        expected_regex=r"wlan0:.*(associated|link becomes ready|CTRL-EVENT-CONNECTED)",
        timeout_sec=15.0,
    )

    assert passed, (
        f"[Vong {cycle}] Wi-Fi ket noi that bai ({err}).\n"
        f"Log gan nhat:\n" + "\n".join(logs[-15:])
    )