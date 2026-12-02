import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
import hwp_style_mvp as app


class NativeStyleSettingsRoundTrip(unittest.TestCase):
    def test_python_and_native_round_trip(self):
        executable = Path(__file__).resolve().parents[2] / 'test-output/native-style-step1/style_model_test.exe'
        with tempfile.TemporaryDirectory() as temporary:
            folder = Path(temporary) / 'BUFS-HWP-Editor'
            folder.mkdir()
            path = folder / 'style-sets.json'
            previous = app.STYLE_SETS_FILE
            app.STYLE_SETS_FILE = path
            try:
                sets = [
                    app.StyleSet('first', [app.StyleEntry('개요1', outline_markers=('1.',))], [], [], {}),
                    app.StyleSet('second', [], [app.StyleEntry('굵게', roles=('body_bold',))], [], {}),
                ]
                app.save_style_sets('first', sets)
                data = json.loads(path.read_text(encoding='utf-8'))
                data['unknown'] = {'keep': 123}
                data['style_sets'][0]['custom'] = 'preserved'
                path.write_text(json.dumps(data, ensure_ascii=False), encoding='utf-8')
                env = dict(os.environ, APPDATA=temporary)
                subprocess.run([str(executable), '--set-active-second'], env=env, check=True)
                subprocess.run([str(executable), '--add-rule'], env=env, check=True)
                data = json.loads(path.read_text(encoding='utf-8'))
                self.assertEqual(data['unknown'], {'keep': 123})
                self.assertEqual(data['style_sets'][0]['custom'], 'preserved')
                active, loaded = app.load_style_sets()
                self.assertEqual(active, 'second')
                self.assertEqual(loaded[0].paragraph_styles[0].outline_markers, ('1.',))
                self.assertEqual(loaded[1].character_styles[0].roles, ('body_bold',))
                self.assertEqual((loaded[1].inline_rules[0].name, loaded[1].inline_rules[0].target, loaded[1].inline_rules[0].remove_markers), ('roundtrip', 'all', True))
                app.save_style_sets(active, loaded)
                self.assertEqual(app.load_style_sets()[0], 'second')
            finally:
                app.STYLE_SETS_FILE = previous


if __name__ == '__main__':
    unittest.main()
