#include "../HwpUserAction/native_presets.cpp"
#include "../HwpUserAction/document_style_match.h"
#include "../HwpUserAction/native_outline.h"
#include <cassert>
int main(int argc, char** argv){
 if(argc>1 && std::string(argv[1])=="--add-rule"){auto snapshot=ReadNativeStyleSettingsSnapshot();NativeInlineRuleData rule;rule.name=L"roundtrip";rule.typeKey=L"markdown_bold";rule.targetKey=L"all";rule.role=L"body_bold";rule.removeMarkers=true;return SaveNativeInlineRule(snapshot,L"second",nullptr,rule,false)==NativeStyleSaveResult::Saved?0:1;}
 if(argc>1 && std::string(argv[1])=="--set-active-second"){auto snapshot=ReadNativeStyleSettingsSnapshot();NativeStyleSettingsPatch patch{{L"active_set"},L"\"second\""};return SaveNativeStyleSettings(snapshot,{patch})==NativeStyleSaveResult::Saved?0:1;}
 assert(MatchDocumentStyle(L"Title",{L"Title"},{},true)==DocumentStyleMatch::Exact);
 assert(MatchDocumentStyle(L"Title - 1",{L"ｔｉｔｌｅ−１"},{},true)==DocumentStyleMatch::Normalized);
 assert(MatchDocumentStyle(L"missing",{L"other"},{},true)==DocumentStyleMatch::Missing);
 assert(MatchDocumentStyle(L"same",{}, {L"SAME"},true)==DocumentStyleMatch::WrongType);
 assert(MatchDocumentStyle(L"a b",{L"A B",L"ab"},{},true)==DocumentStyleMatch::Ambiguous);
 assert(MatchDocumentStyle(L"name",{}, {},false)==DocumentStyleMatch::Unavailable);
 NativeStyleSetData outline;NativeStyleEntryData a,b,t;a.name=L"짧음";a.markerValues={L"-"};b.name=L"김";b.markerValues={L"--"};t.name=L"표";t.tableStyle=true;t.markerValues={L"---"};outline.paragraphEntries={a,b,t};
 auto match=FindNativeOutlineRule(L"\u200b  --  내용",outline);assert(match.entry&&match.entry->name==L"김"&&match.prefixLength==7);
 assert(!FindNativeOutlineRule(L"내용 --",outline).entry);assert(FindNativeOutlineRule(L"--- 내용",outline).entry->name==L"김");
 Json set=Parser{std::wstring(L"{}")}.parse();
 set[L"name"]=Json::str(L" test ");
 Json entries; entries.type=Json::Array;
 entries.arr.push_back(Json::str(L" 개요번호2 "));
 Json title;title[L"name"]=Json::str(L"대제목");title[L"outline_markers"].type=Json::Array;title[L"outline_markers"].arr.push_back(Json::str(L"대제목"));entries.arr.push_back(title);
 entries.arr.push_back(Json::str(L"개요번호2"));set[L"paragraph_styles"]=entries;
 auto actual=extractStyleSet(set);
 assert(actual.name==L"test" && actual.paragraphEntries.size()==2);
 assert(actual.paragraphEntries[0].numberingLevelValue==2 && actual.paragraphEntries[0].numberingGroupKey==L"body" && actual.paragraphEntries[0].numberingRestart);
 assert(actual.paragraphEntries[1].roles==L"title_number_box" && actual.rules.size()==6);
 set[L"inline_rules"].type=Json::Array; actual=extractStyleSet(set);assert(actual.rules.empty());
 Json entry;entry[L"name"]=Json::str(L"표 굵게 개요1");entry[L"table_style"]=Json::flag(true);entry[L"numbering_level"].type=Json::Number;entry[L"numbering_level"].value=L"3";entry[L"numbering_group"]=Json::str(L"표");entries.arr.clear();entries.arr.push_back(entry);set[L"character_styles"]=entries;
 actual=extractStyleSet(set);assert(actual.characterEntries[0].numberingLevelValue==3 && actual.characterEntries[0].numberingGroupKey==L"table" && actual.characterEntries[0].roles==L"table_bold");
 wchar_t temp[MAX_PATH];assert(GetTempPathW(MAX_PATH,temp));std::wstring root=std::wstring(temp)+L"bufs-style-model-test-"+std::to_wstring(GetCurrentProcessId());assert(CreateDirectoryW(root.c_str(),nullptr));
 assert(SetEnvironmentVariableW(L"APPDATA",root.c_str()));std::wstring dir=root+L"\\BUFS-HWP-Editor";assert(CreateDirectoryW(dir.c_str(),nullptr));std::wstring file=dir+L"\\style-sets.json";
 const std::string original="{\"active_set\":\"legacy\",\"style_sets\":[{\"name\":\"legacy\",\"paragraph_styles\":[\"old\"]}],\"unknown\":42}";
 {std::ofstream out(file,std::ios::binary);out<<original;assert(out.good());}
 auto loaded=LoadNativeStyleSet();assert(loaded.name==L"legacy" && loaded.rules.size()==6);
 std::ifstream in(file,std::ios::binary);std::string after((std::istreambuf_iterator<char>(in)),{});in.close();assert(after==original);
 auto snapshot=ReadNativeStyleSettingsSnapshot();
 NativeStyleSettingsPatch change{{L"style_sets",L"0",L"name"},L"\"renamed\""};
 assert(SaveNativeStyleSettings(snapshot,{change})==NativeStyleSaveResult::Saved);
 auto saved=parseBytes(readStyleBytes(file));assert(saved.get(L"unknown").text()==L"42");assert(saved.get(L"style_sets").arr[0].get(L"paragraph_styles").arr[0].text()==L"old");assert(saved.get(L"style_sets").arr[0].get(L"name").text()==L"renamed");
 const auto stable=readStyleBytes(file);NativeStyleSettingsPatch invalid{{L"style_sets",L"8",L"name"},L"\"bad\""};
 assert(SaveNativeStyleSettings(snapshot,{invalid})==NativeStyleSaveResult::InvalidPatch);assert(readStyleBytes(file)==stable);
 {std::ofstream out(file,std::ios::binary|std::ios::trunc);out<<original;assert(out.good());}
 assert(SaveNativeStyleSettings(snapshot,{change})==NativeStyleSaveResult::Conflict);assert(readStyleBytes(file)==original);
 snapshot=ReadNativeStyleSettingsSnapshot();HANDLE lock=CreateFileW(file.c_str(),GENERIC_READ,0,nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);assert(lock!=INVALID_HANDLE_VALUE);
 assert(SaveNativeStyleSettings(snapshot,{change})==NativeStyleSaveResult::IoError);CloseHandle(lock);assert(readStyleBytes(file)==original);
 assert(SaveNativeStyleSettings(snapshot,{change})==NativeStyleSaveResult::Saved);
 snapshot=ReadNativeStyleSettingsSnapshot();
 assert(ChangeNativeStyleSet(snapshot,NativeStyleSetOperation::Add,L"",L"new")==NativeStyleSaveResult::Saved);
 auto changed=parseBytes(readStyleBytes(file));assert(changed.get(L"unknown").text()==L"42");assert(changed.get(L"style_sets").arr.size()==2 && changed.get(L"active_set").text()==L"new");
 assert(ChangeNativeStyleSet(snapshot,NativeStyleSetOperation::Add,L"",L"new")==NativeStyleSaveResult::InvalidPatch);
 assert(ChangeNativeStyleSet(snapshot,NativeStyleSetOperation::Rename,L"new",L" new-name ")==NativeStyleSaveResult::Saved);
 changed=parseBytes(readStyleBytes(file));assert(changed.get(L"style_sets").arr[1].get(L"name").text()==L"new-name" && changed.get(L"active_set").text()==L"new-name");
 assert(ChangeNativeStyleSet(snapshot,NativeStyleSetOperation::Delete,L"new-name",L"")==NativeStyleSaveResult::Saved);
 assert(ChangeNativeStyleSet(snapshot,NativeStyleSetOperation::Delete,L"renamed",L"")==NativeStyleSaveResult::InvalidPatch);
 assert(ImportNativeStyleSet(snapshot,L"imported",{L"대제목",L"표내용-개요1"},{L"굵게"},L"C:/template.hwpx")==NativeStyleSaveResult::Saved);
 auto imported=LoadNativeStyleSet();assert(imported.name==L"imported" && imported.paragraphEntries.size()==2 && imported.characterEntries.size()==1);
 assert(imported.paragraphEntries[1].tableStyle && imported.characterEntries[0].roles==L"body_bold");
 assert(imported.roleTemplates[L"title_number_box"]==L"C:/template.hwpx" && imported.rules.size()==6);
 assert(ImportNativeStyleSet(snapshot,L"empty",{},{},L"")==NativeStyleSaveResult::InvalidPatch);
 NativeStyleEntryData newEntry;newEntry.name=L"테스트";newEntry.markerValues={L"가."};newEntry.numberingLevelValue=2;
 assert(SaveNativeStyleEntry(snapshot,L"imported",false,L"",newEntry,false)==NativeStyleSaveResult::Saved);
 auto edited=LoadNativeStyleSet();assert(edited.paragraphEntries.back().name==L"테스트" && edited.paragraphEntries.back().numberingGroupKey==L"body");
 newEntry.name=L"변경";assert(SaveNativeStyleEntry(snapshot,L"imported",false,L"테스트",newEntry,false)==NativeStyleSaveResult::Saved);
 assert(SaveNativeStyleEntry(snapshot,L"imported",false,L"변경",newEntry,true)==NativeStyleSaveResult::Saved);
 NativeStyleSettingsPatch legacyRoles{{L"style_sets",L"1",L"paragraph_styles",L"0",L"roles"},L"[\"unknown_role\",\"title_number_box\"]"};
 assert(SaveNativeStyleSettings(snapshot,{legacyRoles})==NativeStyleSaveResult::Saved);
 auto legacy=LoadNativeStyleSet().paragraphEntries[0];legacy.captionStyle=true;
 assert(SaveNativeStyleEntry(snapshot,L"imported",false,legacy.name,legacy,false)==NativeStyleSaveResult::Saved);
 assert(LoadNativeStyleSet().paragraphEntries[0].roleValues==legacy.roleValues);
 auto initialRules=LoadNativeStyleSet().rules;assert(initialRules.size()==6);
 auto rule=initialRules[0];rule.enabled=false;
 assert(SaveNativeInlineRule(snapshot,L"imported",&initialRules[0],rule,false)==NativeStyleSaveResult::Saved);
 auto savedRules=LoadNativeStyleSet().rules;assert(savedRules.size()==6&&!savedRules[0].enabled);
 NativeInlineRuleData added;added.name=L"추가 규칙";added.typeKey=L"markdown_bold";added.targetKey=L"body";added.role=L"body_bold";
 assert(SaveNativeInlineRule(snapshot,L"imported",nullptr,added,false)==NativeStyleSaveResult::Saved);
 assert(SaveNativeInlineRule(snapshot,L"imported",nullptr,added,false)==NativeStyleSaveResult::InvalidPatch);
 auto addedRule=LoadNativeStyleSet().rules.back();assert(addedRule.name==L"추가 규칙");
 assert(SaveNativeInlineRule(snapshot,L"imported",&addedRule,addedRule,true)==NativeStyleSaveResult::Saved);
 added.name=L"없는 역할";added.role=L"not_present";assert(SaveNativeInlineRule(snapshot,L"imported",nullptr,added,false)==NativeStyleSaveResult::InvalidPatch);
 assert(DeleteFileW(file.c_str()));assert(RemoveDirectoryW(dir.c_str()));assert(RemoveDirectoryW(root.c_str()));
 return 0;
}
