import os
import pytest
import yaml
from drivers.uart_handler import UartHandler
from drivers.adb_handler import AdbHandler


@pytest.fixture(scope="session")
def config():
    """Doc thong so cau hinh tu file config/settings.yaml."""
    cfg_path = os.path.join("config", "settings.yaml")
    with open(cfg_path, "r", encoding="utf-8") as f:
        return yaml.safe_load(f)


@pytest.fixture(scope="session")
def uart(config):
    """Mo cong UART (COM6) mot lan cho toan bo dot chay test."""
    uart_cfg = config["uart"]
    log_cfg = config["log_settings"]

    handler = UartHandler(
        port=uart_cfg["port"],
        baudrate=uart_cfg["baudrate"],
        timeout=uart_cfg["timeout"],
        log_dir=log_cfg["log_dir"],
        fatal_patterns=config["fatal_patterns"],
        context_lines=log_cfg["context_lines"],
    )
    handler.connect() # 1. setup uart for run test using
    yield handler #2. give uart for test case runing
    handler.close() #3. teardown after test case running done


@pytest.fixture(scope="session")
def adb(config):
    """Khoi tao doi tuong dieu khien ADB."""
    adb_cfg = config["adb"]
    return AdbHandler(
        device_id=adb_cfg.get("device_id", ""),
        cmd_timeout=adb_cfg.get("cmd_timeout", 15),
    )


@pytest.fixture(autouse=True)
def clean_uart_before_each_test(uart):
    """Tu dong xoa sach buffer log cu truoc moi ham test."""
    uart.clear_buffer()
    yield