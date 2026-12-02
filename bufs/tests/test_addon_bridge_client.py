import tempfile
import unittest
from pathlib import Path

from bufs import addon_bridge_client as client
from bufs import ahk_bridge


class AddonBridgeClientTests(unittest.TestCase):
    def test_capability_requires_supported_version_and_recent_timestamp(self):
        with tempfile.TemporaryDirectory() as tmp:
            capability = Path(tmp) / "capability.txt"
            capability.write_text("1\n100.0\n", encoding="utf-8")
            self.assertTrue(client.addon_capability_is_fresh(capability, now=102))
            self.assertFalse(client.addon_capability_is_fresh(capability, now=104))
            capability.write_text("2\n100.0\n", encoding="utf-8")
            self.assertFalse(client.addon_capability_is_fresh(capability, now=100))

    def test_ready_timestamp_must_be_fresh(self):
        with tempfile.TemporaryDirectory() as tmp:
            ready = Path(tmp) / "ready.txt"
            ready.write_text("100.0\n", encoding="utf-8")
            self.assertTrue(client.bridge_is_ready(ready, now=102.0))
            self.assertFalse(client.bridge_is_ready(ready, now=104.0))
            self.assertFalse(client.bridge_is_ready(ready, now=99.0))

    def test_publish_valid_request_without_overwriting_pending(self):
        with tempfile.TemporaryDirectory() as tmp:
            paths = ahk_bridge.bridge_paths(Path(tmp))
            client.publish_request(paths, "table-auto", 123, now=1000)
            self.assertEqual(ahk_bridge.parse_request_text(paths.request.read_text(encoding="utf-8"), now=1000).hwnd, 123)
            with self.assertRaises(RuntimeError):
                client.publish_request(paths, "table-auto", 456, now=1000)
            self.assertIn("123", paths.request.read_text(encoding="utf-8"))

    def test_busy_and_invalid_commands_are_rejected(self):
        with tempfile.TemporaryDirectory() as tmp:
            paths = ahk_bridge.bridge_paths(Path(tmp))
            paths.directory.mkdir(parents=True)
            paths.busy.touch()
            with self.assertRaises(RuntimeError):
                client.publish_request(paths, "table-auto", 123)
            with self.assertRaises(ValueError):
                client.publish_request(paths, "unknown", 123)


if __name__ == "__main__":
    unittest.main()
