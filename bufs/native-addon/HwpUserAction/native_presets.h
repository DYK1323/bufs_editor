#pragma once

#include <windows.h>

#include <string>
#include <map>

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

struct NativeStyleEntryData {
 std::wstring name, markers, roles, numberingGroup, numberingLevel;
 bool tableStyle=false, captionStyle=false, numberingRestart=false;
 std::vector<std::wstring> markerValues, roleValues;
 std::wstring numberingGroupKey, templateFile, sourceJson;
 int numberingLevelValue=0;
};

struct NativeInlineRuleData {
 std::wstring name, type, target, role, options;
 std::wstring typeKey, targetKey, sourceJson;
 bool includeWrapper=true, removeMarkers=false, enabled=true;
};

struct NativeStyleSetData {
 std::wstring name;
 std::wstring sourceJson;
 std::wstring paragraphStylesJson;
 std::wstring characterStylesJson;
 std::wstring inlineRulesJson;
 std::wstring roleConfigsJson;
 std::map<std::wstring, std::wstring> roleTemplates;
 std::vector<std::wstring> paragraphStyles;
 std::vector<std::wstring> characterStyles;
 std::vector<NativeStyleEntryData> paragraphEntries, characterEntries;
 std::vector<NativeInlineRuleData> rules;
};

NativeStyleSetData LoadNativeStyleSet();
std::vector<NativeStyleSetData> LoadNativeStyleSets();
void InitializeNativeStyleSets();
bool InitializeNativeTitleBoxTemplate();
std::wstring NativeTitleBoxDefaultTemplate();
bool NativeTitleBoxEnabled();
std::wstring NativeConfigFolder();

void SetNativeDocumentStyles(const std::vector<std::wstring>& paragraphs,const std::vector<std::wstring>& characters);

// A snapshot is tied to the exact bytes observed on disk. Patches replace one
// value at a time so unrelated and unrecognized JSON fields remain intact.
struct NativeStyleSettingsSnapshot {
 std::string originalBytes;
};
struct NativeStyleSettingsPatch {
 std::vector<std::wstring> path;
 std::wstring valueJson;
};
enum class NativeStyleSaveResult { Saved, Conflict, InvalidPatch, IoError };
NativeStyleSettingsSnapshot ReadNativeStyleSettingsSnapshot();
NativeStyleSaveResult SaveNativeStyleSettings(
 NativeStyleSettingsSnapshot& snapshot, const std::vector<NativeStyleSettingsPatch>& patches);

enum class NativeStyleSetOperation { Add, Rename, Delete };
NativeStyleSaveResult ChangeNativeStyleSet(NativeStyleSettingsSnapshot& snapshot,
 NativeStyleSetOperation operation, const std::wstring& oldName, const std::wstring& newName);
NativeStyleSaveResult ImportNativeStyleSet(NativeStyleSettingsSnapshot& snapshot,
 const std::wstring& name, const std::vector<std::wstring>& paragraphs,
 const std::vector<std::wstring>& characters, const std::wstring& sourcePath);

NativeStyleSaveResult SaveNativeStyleEntry(NativeStyleSettingsSnapshot& snapshot, const std::wstring& setName, bool character, const std::wstring& originalName, const NativeStyleEntryData& entry, bool remove);

NativeStyleSaveResult SaveNativeInlineRule(NativeStyleSettingsSnapshot& snapshot, const std::wstring& setName, const NativeInlineRuleData* original, const NativeInlineRuleData& rule, bool remove);
