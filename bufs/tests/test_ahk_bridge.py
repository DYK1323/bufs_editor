import math
import sys
import tempfile
import unittest
from types import SimpleNamespace
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

import ahk_bridge  # noqa: E402
import hwp_style_mvp  # noqa: E402
from hwp_style_mvp import HwpCandidate  # noqa: E402


class AhkBridgeRequestTests(unittest.TestCase):
    def test_parse_request_text_accepts_supported_command(self) -> None:
        request = ahk_bridge.parse_request_text("table-auto\n1234\n1000\n", now=1003)

        self.assertEqual(request.command, "table-auto")
        self.assertEqual(request.hwnd, 1234)
        self.assertEqual(request.timestamp, 1000)

    def test_parse_request_text_rejects_bad_shape(self) -> None:
        with self.assertRaisesRegex(ValueError, "형식"):
            ahk_bridge.parse_request_text("table-auto\n1234\n1000\nextra\n", now=1000)

    def test_parse_request_text_rejects_unsupported_command(self) -> None:
        with self.assertRaisesRegex(ValueError, "지원하지"):
            ahk_bridge.parse_request_text("unknown\n1234\n1000\n", now=1000)

    def test_parse_request_text_rejects_stale_and_nonfinite_timestamp(self) -> None:
        with self.assertRaisesRegex(ValueError, "오래된"):
            ahk_bridge.parse_request_text("table-auto\n1234\n900\n", now=1000)

        with self.assertRaisesRegex(ValueError, "올바르지"):
            ahk_bridge.parse_request_text(f"table-auto\n1234\n{math.nan}\n", now=1000)

    def test_bridge_paths_stay_under_config_root(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            paths = ahk_bridge.bridge_paths(Path(tmp))

            self.assertEqual(paths.directory, Path(tmp) / "ahk-bridge")
            self.assertEqual(paths.request.parent, paths.directory)
            self.assertEqual(paths.ready.parent, paths.directory)

    def test_bridge_lease_blocks_second_owner_and_releases(self) -> None:
        if ahk_bridge.msvcrt is None:
            self.skipTest("msvcrt locking is Windows-only")
        with tempfile.TemporaryDirectory() as tmp:
            paths = ahk_bridge.bridge_paths(Path(tmp))
            first = ahk_bridge.acquire_bridge_lease(paths)
            self.assertIsNotNone(first)
            try:
                self.assertIsNone(ahk_bridge.acquire_bridge_lease(paths))
            finally:
                ahk_bridge.release_bridge_lease(first)

            second = ahk_bridge.acquire_bridge_lease(paths)
            try:
                self.assertIsNotNone(second)
            finally:
                ahk_bridge.release_bridge_lease(second)


class AhkBridgeTargetSelectionTests(unittest.TestCase):
    def patch_lookup(self, *, candidates, windows):
        original_candidates = hwp_style_mvp.list_hwp_candidates
        original_windows = hwp_style_mvp.list_visible_window_titles
        original_image = hwp_style_mvp.window_process_image_path
        hwp_style_mvp.list_hwp_candidates = lambda: candidates
        hwp_style_mvp.list_visible_window_titles = lambda: windows
        hwp_style_mvp.window_process_image_path = lambda _hwnd: r"C:\Program Files\Hwp.exe"

        def restore() -> None:
            hwp_style_mvp.list_hwp_candidates = original_candidates
            hwp_style_mvp.list_visible_window_titles = original_windows
            hwp_style_mvp.window_process_image_path = original_image

        return restore

    def candidate(self, path: str, *, documents: str = "1", windows: str = "1") -> HwpCandidate:
        return HwpCandidate(
            display_name="candidate",
            hwp=object(),
            score=0,
            visible=True,
            path=path,
            documents=documents,
            windows=windows,
        )

    def test_unique_hwp_candidate_matches_saved_document_title(self) -> None:
        candidate = self.candidate(r"D:\work\보고서.hwpx")
        restore = self.patch_lookup(candidates=[candidate], windows=[])
        try:
            match, reason = hwp_style_mvp.unique_hwp_candidate_for_window_title("보고서.hwpx - 한글")
        finally:
            restore()

        self.assertIs(match, candidate)
        self.assertEqual(reason, "")

    def test_unique_hwp_candidate_allows_single_unsaved_window(self) -> None:
        candidate = self.candidate("")
        restore = self.patch_lookup(candidates=[candidate], windows=[(100, "빈 문서 1 - 한글")])
        try:
            match, reason = hwp_style_mvp.unique_hwp_candidate_for_window_title("빈 문서 1 - 한글")
        finally:
            restore()

        self.assertIs(match, candidate)
        self.assertEqual(reason, "")

    def test_unique_hwp_candidate_rejects_ambiguous_unsaved_windows(self) -> None:
        candidate = self.candidate("")
        restore = self.patch_lookup(
            candidates=[candidate],
            windows=[(100, "빈 문서 1 - 한글"), (101, "빈 문서 2 - 한글")],
        )
        try:
            match, reason = hwp_style_mvp.unique_hwp_candidate_for_window_title("빈 문서 1 - 한글")
        finally:
            restore()

        self.assertIsNone(match)
        self.assertIn("저장되지 않은", reason)


class AhkBridgeCapabilityTests(unittest.TestCase):
    def test_capability_marker_records_version_and_fresh_timestamp(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            directory = Path(tmp) / "bridge"
            ahk_bridge.write_addon_capability_file(directory, now=1000.25)
            marker = directory / ahk_bridge.ADDON_CAPABILITY_FILENAME
            self.assertEqual(marker.read_text(encoding="utf-8"), "1\n1000.250\n")
            ahk_bridge.write_addon_capability_file(directory, now=1002.5)
            self.assertEqual(marker.read_text(encoding="utf-8"), "1\n1002.500\n")


class AhkBridgeDispatchTests(unittest.TestCase):
    def run_dispatch(self, command: str, *, target_ok: bool = True) -> list[str]:
        calls: list[str] = []
        with tempfile.TemporaryDirectory() as tmp:
            original_paths = hwp_style_mvp.AHK_BRIDGE_PATHS
            hwp_style_mvp.AHK_BRIDGE_PATHS = ahk_bridge.bridge_paths(Path(tmp))
            fake_app = SimpleNamespace(
                _ahk_bridge_busy=False,
                log=lambda line: calls.append(line),
                prepare_ahk_bridge_target=lambda request: target_ok,
                insert_general_report_template=lambda: calls.append("report"),
                apply_default_table_preset=lambda: calls.append("table"),
                open_table_preset_selector=lambda: calls.append("preset-select"),
                open_table_preset_manager=lambda: calls.append("preset-settings"),
                convert_selected_markdown_table=lambda: calls.append("markdown"),
                apply_configured_outline_styles_to_selection=lambda: calls.append("batch"),
                cut_title_and_apply_to_next_table_caption=lambda: calls.append("caption"),
            )
            try:
                hwp_style_mvp.MvpApp.execute_ahk_bridge_request(
                    fake_app,
                    ahk_bridge.AhkBridgeRequest(command=command, hwnd=100, timestamp=1000),
                )
            finally:
                hwp_style_mvp.AHK_BRIDGE_PATHS = original_paths
        return calls

    def test_execute_ahk_bridge_request_dispatches_each_command(self) -> None:
        cases = {
            "report-template": "report",
            "table-auto": "table",
            "table-preset-select": "preset-select",
            "table-settings": "preset-settings",
            "markdown-table": "markdown",
            "batch-process": "batch",
            "caption-one-click": "caption",
        }
        for command, expected_call in cases.items():
            with self.subTest(command=command):
                self.assertEqual(ahk_bridge.parse_request_text(f"{command}\n100\n1000\n", now=1000).command, command)
                calls = self.run_dispatch(command)
                self.assertEqual([call for call in calls if call in cases.values()], [expected_call])
                self.assertTrue(any("처리 종료" in call for call in calls))

    def test_execute_ahk_bridge_request_does_not_dispatch_when_target_rejected(self) -> None:
        for command in ahk_bridge.SUPPORTED_COMMANDS:
            with self.subTest(command=command):
                calls = self.run_dispatch(command, target_ok=False)
                self.assertEqual(len(calls), 1)
                self.assertFalse(any("처리 종료" in call for call in calls))


if __name__ == "__main__":
    unittest.main()
