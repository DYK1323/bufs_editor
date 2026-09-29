# -*- mode: python ; coding: utf-8 -*-
from PyInstaller.utils.hooks import collect_submodules

hiddenimports = ['pythoncom', 'pywintypes', 'win32timezone']
hiddenimports += collect_submodules('win32com')


a = Analysis(
    ['D:\\기획_업무폴더\\bufs_editor\\bufs\\hwp_style_mvp.py'],
    pathex=[],
    binaries=[],
    datas=[('D:\\기획_업무폴더\\bufs_editor\\bufs\\style-sets.json', 'bufs'), ('D:\\기획_업무폴더\\bufs_editor\\bufs\\table-settings.json', 'bufs'), ('D:\\기획_업무폴더\\bufs_editor\\bufs\\update-settings.json', 'bufs'), ('D:\\기획_업무폴더\\bufs_editor\\bufs\\style-order.json', 'bufs'), ('D:\\기획_업무폴더\\bufs_editor\\bufs\\templates', 'bufs\\templates'), ('D:\\기획_업무폴더\\bufs_editor\\bufs\\icons', 'bufs\\icons'), ('D:\\기획_업무폴더\\bufs_editor\\bufs\\logos', 'bufs\\logos')],
    hiddenimports=hiddenimports,
    hookspath=[],
    hooksconfig={},
    runtime_hooks=[],
    excludes=[],
    noarchive=False,
    optimize=0,
)
pyz = PYZ(a.pure)

exe = EXE(
    pyz,
    a.scripts,
    [],
    exclude_binaries=True,
    name='BUFS-HWP-Editor',
    debug=False,
    bootloader_ignore_signals=False,
    strip=False,
    upx=True,
    console=False,
    disable_windowed_traceback=False,
    argv_emulation=False,
    target_arch=None,
    codesign_identity=None,
    entitlements_file=None,
    icon=['D:\\기획_업무폴더\\bufs_editor\\bufs\\icons\\app.ico'],
)
coll = COLLECT(
    exe,
    a.binaries,
    a.datas,
    strip=False,
    upx=True,
    upx_exclude=[],
    name='BUFS-HWP-Editor',
)
