#pragma once
#include "native_presets.h"
#include <algorithm>
#include <cwctype>

struct NativeOutlineMatch { const NativeStyleEntryData* entry=nullptr; size_t prefixLength=0; };
inline bool OutlineHorizontalSpace(wchar_t c){
 return c==0x09||c==0x0b||c==0x0c||(c>=0x1c&&c<=0x20)||c==0x85||c==0xa0||c==0x1680||(c>=0x2000&&c<=0x200a)||c==0x202f||c==0x205f||c==0x3000;
}
inline NativeOutlineMatch FindNativeOutlineRule(const std::wstring& text,const NativeStyleSetData& set,bool inTable=false){
 size_t start=0;while(start<text.size()&&(text[start]==0xfeff||text[start]==0x200b||text[start]==0x200c||text[start]==0x200d))++start;
 while(start<text.size()&&OutlineHorizontalSpace(text[start]))++start;
 NativeOutlineMatch result;size_t longest=0;
 for(const auto& entry:set.paragraphEntries){if(entry.tableStyle!=inTable)continue;for(const auto& marker:entry.markerValues){
  if(marker.empty()||marker.size()<=longest||text.compare(start,marker.size(),marker)!=0)continue;
  size_t end=start+marker.size();while(end<text.size()&&OutlineHorizontalSpace(text[end]))++end;
  result={&entry,end};longest=marker.size();
 }}
 return result;
}
