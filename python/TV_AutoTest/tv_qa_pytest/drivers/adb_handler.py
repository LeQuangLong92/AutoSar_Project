import subprocess


class AdbHandler:

    def __init__(self, device_id: str = "", cmd_timeout: int = 15):
        self.device_id = device_id.strip()
        self.cmd_timeout = cmd_timeout

    def _build_cmd(self, args: list[str]) -> list[str]:
        base = ["adb"]
        if self.device_id:
            base.extend(["-s", self.device_id])
        return base + args

    def run(self, args: list[str]) -> tuple[int, str, str]:
        """Chay lenh ADB va tra ve (return_code, stdout, stderr)."""
        cmd = self._build_cmd(args)
        result = subprocess.run(
            cmd,
            capture_output=True,
            text=True,
            timeout=self.cmd_timeout,
            errors="replace",
        )
        return result.returncode, result.stdout.strip(), result.stderr.strip()

    def is_connected(self) -> bool:
        """Kiem tra TV da san sang nhan lenh ADB chua."""
        code, out, _ = self.run(["get-state"])
        return code == 0 and out == "device"

    def set_wifi(self, enable: bool):
        """Bat hoac tat Wi-Fi tren TV."""
        state = "enable" if enable else "disable"
        self.run(["shell", "svc", "wifi", state])

    def reboot(self):
        """Khoi dong lai TV qua ADB."""
        self.run(["reboot"])