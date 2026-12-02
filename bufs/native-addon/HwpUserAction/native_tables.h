#pragma once
#include "native_presets.h"
BOOL ApplyNativeTable(CHwpObject& hwp, const NativePreset& preset);
BOOL ConvertNativeMarkdown(CHwpObject& hwp, const NativePreset& preset);
void SetNativeTableTestMode(bool enabled);
std::wstring NativeTableLastError();
