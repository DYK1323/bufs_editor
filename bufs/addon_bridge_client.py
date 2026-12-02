# -*- coding: utf-8 -*-
"""Send one Hancom add-on request to the existing editor bridge."""
from __future__ import annotations

import ctypes
import os
import subprocess
import sys
import tempfile
import time
from pathlib import Path

try:
    from .ahk_bridge import SUPPORTED_COMMANDS, bridge_paths
except ImportError:
    from ahk_bridge import SUPPORTED_COMMANDS, bridge_paths


def bridge_is_ready(path: Path, now: float | None = None) -> bool:
    try:
        age = (time.time() if now is None else now) - float(path.read_text(encoding="utf-8").strip())
        return 0 <= age <= 3
    except (OSError, ValueError):
        return False


def addon_capability_is_fresh(path: Path, now: float | None = None) -> bool:
    try:
        version, timestamp = path.read_text(encoding="utf-8").splitlines()
        age = (time.time() if now is None else now) - float(timestamp)
        return version == "1" and -3 <= age <= 3
    except (OSError, ValueError):
        return False


def publish_request(paths, command: str, hwnd: int, now: float | None = None) -> None:
    if command not in SUPPORTED_COMMANDS or hwnd <= 0:
        raise ValueError("잘못된 요청입니다.")
    paths.directory.mkdir(parents=True, exist_ok=True)
    if paths.busy.exists() or paths.processing.exists():
        raise RuntimeError("BUFS Editor가 다른 요청을 처리하고 있습니다.")
    fd, name = tempfile.mkstemp(prefix="addon-", suffix=".tmp", dir=paths.directory)
    temp = Path(name)
    try:
        with os.fdopen(fd, "w", encoding="utf-8", newline="\n") as stream:
            stream.write(f"{command}\n{hwnd}\n{time.time() if now is None else now:.3f}\n")
        try:
            os.link(temp, paths.request)
        except FileExistsError as exc:
            raise RuntimeError("BUFS Editor 요청이 이미 대기 중입니다.") from exc
    finally:
        temp.unlink(missing_ok=True)


def main() -> int:
    if len(sys.argv) != 3:
        raise ValueError("요청 인수가 올바르지 않습니다.")
    command, hwnd_text = sys.argv[1:]
    hwnd = int(hwnd_text)
    if command not in SUPPORTED_COMMANDS or hwnd <= 0:
        raise ValueError("지원하지 않는 요청입니다.")
    paths = bridge_paths()
    if paths.busy.exists() or paths.processing.exists():
        raise RuntimeError("BUFS Editor가 다른 요청을 처리하고 있습니다.")
    if not bridge_is_ready(paths.ready):
        app = Path(__file__).with_name("hwp_style_mvp.py")
        subprocess.Popen([sys.executable, str(app), "--addon-background"], cwd=app.parent)
        deadline = time.monotonic() + 60
        while time.monotonic() < deadline and not bridge_is_ready(paths.ready):
            time.sleep(0.1)
        if not bridge_is_ready(paths.ready):
            raise RuntimeError("BUFS Editor가 준비되지 않았습니다.")
    capability = paths.directory / "addon-capability.txt"
    deadline = time.monotonic() + 4
    while not addon_capability_is_fresh(capability) and time.monotonic() < deadline:
        if paths.busy.exists() or paths.processing.exists():
            raise RuntimeError("BUFS Editor가 다른 요청을 처리하고 있습니다.")
        time.sleep(0.1)
    if not addon_capability_is_fresh(capability):
        raise RuntimeError("BUFS Editor의 추가 기능 지원 상태를 확인하지 못했습니다. 실행 중인 Editor를 종료하고 다시 시도하세요.")
    if ctypes.windll.user32.GetForegroundWindow() != hwnd:
        raise RuntimeError("한글 창이 바뀌었습니다. 대상 문서를 다시 선택해 주세요.")
    publish_request(paths, command, hwnd)
    return 0


if __name__ == "__main__":
    try:
        raise SystemExit(main())
    except Exception as exc:
        ctypes.windll.user32.MessageBoxW(None, str(exc), "BUFS Editor", 0x10)
        raise SystemExit(1)
