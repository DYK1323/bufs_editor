import copy
import json
import sys
import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import hwp_style_mvp as app


class TablePresetTests(unittest.TestCase):
    def test_migration_uses_existing_settings_without_writing(self):
        settings = copy.deepcopy(app.DEFAULT_TABLE_SETTINGS)
        settings["table_margins"]["cell_left"] = "7"
        with tempfile.TemporaryDirectory() as tmp, patch.object(app, "TABLE_PRESETS_FILE", Path(tmp) / "presets.json"):
            data = app.load_table_presets(settings, False)
            self.assertFalse(app.TABLE_PRESETS_FILE.exists())
        self.assertEqual(data["presets"]["기본"]["settings"]["table_margins"]["cell_left"], "7")
        self.assertFalse(data["presets"]["기본"]["apply_content_style"])

    def test_snapshot_is_independent_and_preserves_unrelated_settings(self):
        settings = copy.deepcopy(app.DEFAULT_TABLE_SETTINGS)
        preset = app.table_preset_snapshot(settings)
        preset["settings"]["table_margins"]["cell_left"] = "8"
        result = app.apply_table_preset_snapshot(settings, preset)
        self.assertEqual(result["table_margins"]["cell_left"], "8")
        self.assertNotEqual(settings["table_margins"]["cell_left"], "8")
        self.assertEqual(result["caption_parser"], settings["caption_parser"])
        result["table_margins"]["cell_left"] = "9"
        self.assertEqual(preset["settings"]["table_margins"]["cell_left"], "8")

    def test_invalid_preset_file_is_not_overwritten(self):
        with tempfile.TemporaryDirectory() as tmp, patch.object(app, "TABLE_PRESETS_FILE", Path(tmp) / "presets.json"):
            app.TABLE_PRESETS_FILE.write_text(json.dumps({"presets": {}}), encoding="utf-8")
            with self.assertRaises(ValueError):
                app.load_table_presets(app.DEFAULT_TABLE_SETTINGS)
            self.assertEqual(json.loads(app.TABLE_PRESETS_FILE.read_text(encoding="utf-8")), {"presets": {}})

    def test_fit_width_is_independent_between_presets(self):
        settings = copy.deepcopy(app.DEFAULT_TABLE_SETTINGS)
        settings["table_auto"]["fit_width"] = False
        old_preset = app.table_preset_snapshot(settings)
        del old_preset["settings"]["table_auto"]
        self.assertTrue(app.apply_table_preset_snapshot(settings, old_preset)["table_auto"]["fit_width"])
        preset = app.table_preset_snapshot(settings)
        self.assertFalse(app.apply_table_preset_snapshot(app.DEFAULT_TABLE_SETTINGS, preset)["table_auto"]["fit_width"])

    def test_disabling_width_fit_skips_table_replacement(self):
        settings = copy.deepcopy(app.DEFAULT_TABLE_SETTINGS)
        settings["table_auto"]["fit_width"] = False
        fake = SimpleNamespace(
            table_settings=settings,
            select_current_table_all_cells=lambda *_: True,
            set_table_cell_margins=lambda: ("cell", True),
            apply_table_style_preset_steps=lambda _: ([], True, None),
            clear_hwp_selection=lambda: None,
            select_current_table_object=lambda: True,
            set_table_outside_margins=lambda: ("outer", True),
            set_table_page_width=lambda: self.fail("width fitting should be skipped"),
            debug=lambda _: None,
        )
        results = app.MvpApp.apply_default_table_formatting(fake, "test")
        self.assertTrue(all(ok for _, ok in results))

    def test_table_style_applies_configured_header_text_color(self):
        settings = copy.deepcopy(app.DEFAULT_TABLE_SETTINGS)
        settings["title_cell"]["text_color"] = "흰색"
        colors = []
        fake = SimpleNamespace(
            table_settings=settings,
            select_current_table_all_cells=lambda: True,
            set_table_border_preset=lambda _: ("border", True),
            select_current_table_first_row=lambda: (True, []),
            set_selected_cells_as_header=lambda: ("header", True, True),
            apply_style_by_name=lambda _: True,
            set_title_cell_borders=lambda: ("title", True),
            palette_color=lambda name: name,
            set_cell_fill_color=lambda _: ("fill", True, True),
            set_text_color=lambda color: (colors.append(color) or True, True),
            debug=lambda _: None,
        )
        _, ok, _ = app.MvpApp.apply_table_style_preset_steps(fake, "thin_all")
        self.assertTrue(ok)
        self.assertEqual(colors, ["흰색"])


if __name__ == "__main__":
    unittest.main()
