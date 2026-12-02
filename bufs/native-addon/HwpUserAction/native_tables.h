#pragma once
#include "native_presets.h"
BOOL ApplyNativeTable(CHwpObject& hwp, const NativePreset& preset);
BOOL ConvertNativeMarkdown(CHwpObject& hwp, const NativePreset& preset);
bool ParseNativeBatchMarkdown(const std::vector<std::wstring>& lines, std::vector<std::vector<std::wstring>>& rows);
BOOL ConvertNativeMarkdownRows(CHwpObject& hwp, const NativePreset& preset, const std::vector<std::vector<std::wstring>>& rows);
void SetNativeTableTestMode(bool enabled);
std::wstring NativeTableLastError();
