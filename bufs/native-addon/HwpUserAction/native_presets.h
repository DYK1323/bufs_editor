#pragma once

#include <windows.h>

#include <string>

#include <vector>

struct NativeLine {
 std::wstring type=L"solid", width=L"0.12mm";
 COLORREF color=RGB(85,85,85);
};
struct NativePreset {

 std::wstring name, paragraphStyle, tableStyle, titleParagraphStyle, titleCharacterStyle, lineWidthMm=L"0.12mm";

 bool applyContentStyle = true, fitWidth = true;

 double cellLeft=2,cellRight=2,cellTop=2,cellBottom=2;

 double outsideLeft=0,outsideRight=0,outsideTop=0,outsideBottom=3;

 COLORREF titleFill=RGB(220,221,221), titleText=RGB(0,0,0), lineColor=RGB(85,85,85);

 int lineWidth=0, titleRows=1;
 NativeLine lines[5];
 std::wstring titleBorders[6]={L"thin",L"thin",L"thin",L"thin",L"thin",L"thin"};
 COLORREF titleBorderColors[6]={CLR_INVALID,CLR_INVALID,CLR_INVALID,CLR_INVALID,CLR_INVALID,CLR_INVALID};

};

NativePreset ActiveNativePreset();

std::vector<std::wstring> NativePresetNames();

bool SelectNativePreset(size_t index);

bool ManageNativePresets(HWND owner);


void SetNativeDocumentStyles(const std::vector<std::wstring>& paragraphs,const std::vector<std::wstring>& characters);
