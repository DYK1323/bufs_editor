# -*- coding: utf-8 -*-
from __future__ import annotations

import os
import time
import math
from dataclasses import dataclass
from typing import BinaryIO
from pathlib import Path

try:
    import msvcrt
except ImportError:  # pragma: no cover - Windows runtime path
    msvcrt = None  # type: ignore[assignment]


COMMAND_REPORT_TEMPLATE = "report-template"
COMMAND_TABLE_AUTO = "table-auto"
COMMAND_TABLE_PRESET_SELECT = "table-preset-select"
COMMAND_TABLE_SETTINGS = "table-settings"
COMMAND_MARKDOWN_TABLE = "markdown-table"
ADDON_CAPABILITY_FILENAME = "addon-capability.txt"
ADDON_CAPABILITY_VERSION = 1
COMMAND_BATCH_PROCESS = "batch-process"
COMMAND_CAPTION_ONE_CLICK = "caption-one-click"
SUPPORTED_COMMANDS = frozenset(
    {
        COMMAND_REPORT_TEMPLATE,
        COMMAND_TABLE_AUTO,
        COMMAND_TABLE_PRESET_SELECT,
        COMMAND_TABLE_SETTINGS,
        COMMAND_MARKDOWN_TABLE,
        COMMAND_BATCH_PROCESS,
        COMMAND_CAPTION_ONE_CLICK,
    }
)


@dataclass(frozen=True)
class AhkBridgePaths:
    directory: Path
    request: Path
    processing: Path
    ready: Path
    busy: Path
    lock: Path


@dataclass(frozen=True)
class AhkBridgeRequest:
    command: str
    hwnd: int
    timestamp: float


@dataclass
class AhkBridgeLease:
    path: Path
    handle: BinaryIO
    locked: bool = True

    def release(self) -> None:
        if self.locked:
            try:
                self.handle.seek(0)
                msvcrt.locking(self.handle.fileno(), msvcrt.LK_UNLCK, 1)
            finally:
                self.locked = False
        self.handle.close()


def default_config_root() -> Path:
    base = os.environ.get("APPDATA")
    if base:
        return Path(base) / "BUFS-HWP-Editor"
    return Path.home() / ".bufs-hwp-editor"


def bridge_paths(config_root: Path | None = None) -> AhkBridgePaths:
    directory = (config_root or default_config_root()) / "ahk-bridge"
    return AhkBridgePaths(
        directory=directory,
        request=directory / "request.txt",
        processing=directory / "request.processing.txt",
        ready=directory / "ready.txt",
        busy=directory / "busy.txt",
        lock=directory / "owner.lock",
    )


def parse_request_text(text: str, *, now: float | None = None, max_age_seconds: float = 10.0) -> AhkBridgeRequest:
    lines = [line.strip() for line in text.splitlines()]
    if len(lines) != 3:
        raise ValueError("요청 형식이 올바르지 않습니다.")

    command = lines[0]
    if command not in SUPPORTED_COMMANDS:
        raise ValueError(f"지원하지 않는 AHK 명령입니다: {command}")

    try:
        hwnd = int(lines[1], 10)
    except ValueError as exc:
        raise ValueError("한글 창 핸들을 읽지 못했습니다.") from exc
    if hwnd <= 0:
        raise ValueError("한글 창 핸들이 비어 있습니다.")

    try:
        timestamp = float(lines[2])
    except ValueError as exc:
        raise ValueError("요청 시간을 읽지 못했습니다.") from exc
    if not math.isfinite(timestamp):
        raise ValueError("요청 시간이 올바르지 않습니다.")

    current = time.time() if now is None else now
    age = current - timestamp
    if age < -max_age_seconds or age > max_age_seconds:
        raise ValueError("오래된 AHK 요청이라 처리하지 않았습니다.")

    return AhkBridgeRequest(command=command, hwnd=hwnd, timestamp=timestamp)


def write_timestamp_file(path: Path, *, now: float | None = None) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    tmp_path = path.with_suffix(path.suffix + ".tmp")
    tmp_path.write_text(f"{time.time() if now is None else now:.3f}\n", encoding="utf-8")
    tmp_path.replace(path)


def write_addon_capability_file(directory: Path, *, now: float | None = None) -> None:
    directory.mkdir(parents=True, exist_ok=True)
    path = directory / ADDON_CAPABILITY_FILENAME
    tmp_path = path.with_suffix(path.suffix + ".tmp")
    timestamp = time.time() if now is None else now
    tmp_path.write_text(f"{ADDON_CAPABILITY_VERSION}\n{timestamp:.3f}\n", encoding="utf-8")
    tmp_path.replace(path)


def claim_request(paths: AhkBridgePaths) -> Path | None:
    try:
        paths.directory.mkdir(parents=True, exist_ok=True)
        paths.request.replace(paths.processing)
        return paths.processing
    except FileNotFoundError:
        return None
    except OSError:
        return None


def acquire_bridge_lease(paths: AhkBridgePaths) -> AhkBridgeLease | None:
    if msvcrt is None:
        return None
    paths.directory.mkdir(parents=True, exist_ok=True)
    handle = paths.lock.open("a+b")
    try:
        handle.seek(0)
        if handle.read(1) != b"1":
            handle.seek(0)
            handle.write(b"1")
            handle.truncate(1)
            handle.flush()
        handle.seek(0)
        msvcrt.locking(handle.fileno(), msvcrt.LK_NBLCK, 1)
        return AhkBridgeLease(paths.lock, handle)
    except OSError:
        handle.close()
        return None


def release_bridge_lease(lease: AhkBridgeLease | None) -> None:
    if lease is None:
        return
    lease.release()


def clear_path(path: Path) -> None:
    try:
        path.unlink()
    except FileNotFoundError:
        pass
