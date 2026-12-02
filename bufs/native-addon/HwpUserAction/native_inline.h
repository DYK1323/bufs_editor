#pragma once
#include "native_outline.h"
#include <cwctype>
struct NativeInlineRange {size_t start=0,end=0,markerStart=0,markerEnd=0;bool remove=false;};
inline bool InlineSpace(wchar_t c){return OutlineHorizontalSpace(c)||c==L'\r'||c==L'\n'||c==0x2028||c==0x2029;}
inline bool InlineInvisible(wchar_t c){return c==0xfeff||c==0x200b||c==0x200c||c==0x200d;}
inline size_t InlineLeading(const std::wstring& text,size_t p){while(p<text.size()&&InlineInvisible(text[p]))++p;while(p<text.size()&&OutlineHorizontalSpace(text[p]))++p;return p;}
inline size_t InlineManualOffset(const std::wstring& text){size_t p=InlineLeading(text,0),start=p;while(p<text.size()){wchar_t c=text[p];bool known=std::wstring(L"∙•·ㆍ◦○●■□▪▫▶▷▸▹►▻◆◇※*+-–—").find(c)!=std::wstring::npos;bool excluded=InlineSpace(c)||iswalnum(c)||(c>=0xac00&&c<=0xd7a3)||(c>=0x3131&&c<=0x318e)||std::wstring(L"「『〈《〔【([{“‘").find(c)!=std::wstring::npos;if(!known&&excluded)break;++p;}if(p==start)return 0;while(p<text.size()&&OutlineHorizontalSpace(text[p]))++p;return p;}
inline std::vector<NativeInlineRange> FindInlineRangesAt(const std::wstring& text,const NativeInlineRuleData& rule,size_t offset){
 std::vector<NativeInlineRange> ranges;if(!rule.enabled||offset>text.size())return ranges;
 if(rule.typeKey==L"leading_parenthesized_after_identifier"){
  size_t start=InlineLeading(text,offset);if(start>=text.size()||text[start]!=L'(')return ranges;size_t end=text.find(L')',start+1);if(end==std::wstring::npos)return ranges;size_t a=start+1,b=end;while(a<b&&InlineSpace(text[a]))++a;while(b>a&&InlineSpace(text[b-1]))--b;if(a==b)return ranges;ranges.push_back({rule.includeWrapper?start:a,rule.includeWrapper?end+1:b});return ranges;
 }
 if(rule.typeKey==L"leading_text_before_colon_after_identifier"){
  size_t start=InlineLeading(text,offset),colon=text.find_first_of(L":：\n",start);if(colon==std::wstring::npos||text[colon]==L'\n')return ranges;size_t end=colon;while(end>start&&InlineSpace(text[end-1]))--end;if(end==start)return ranges;ranges.push_back({start,rule.includeWrapper?colon+1:end});return ranges;
 }
 if(rule.typeKey==L"markdown_bold"){
  size_t p=offset;while((p=text.find(L"**",p))!=std::wstring::npos){size_t end=text.find(L"**",p+2);if(end==std::wstring::npos)break;bool valid=end>p+2&&text.find(L'*',p+2)>=end;bool nonspace=false;for(size_t i=p+2;i<end;++i)if(!InlineSpace(text[i]))nonspace=true;if(valid&&nonspace){bool inner=rule.removeMarkers||!rule.includeWrapper;ranges.push_back({inner?p+2:p,inner?end:end+2,p,end+2,rule.removeMarkers});p=end+2;}else ++p;}return ranges;
 }
 return ranges;
}
inline std::vector<NativeInlineRange> FindInlineRanges(const std::wstring& text,const NativeInlineRuleData& rule,const NativeStyleSetData& set){
 if(rule.typeKey==L"markdown_bold")return FindInlineRangesAt(text,rule,0);std::vector<size_t> offsets;
 for(const auto& entry:set.paragraphEntries)for(const auto& marker:entry.markerValues){size_t start=InlineLeading(text,0);if(!marker.empty()&&text.compare(start,marker.size(),marker)==0){size_t end=start+marker.size();while(end<text.size()&&OutlineHorizontalSpace(text[end]))++end;if(std::find(offsets.begin(),offsets.end(),end)==offsets.end())offsets.push_back(end);}}
 size_t manual=InlineManualOffset(text);if(manual&&std::find(offsets.begin(),offsets.end(),manual)==offsets.end())offsets.push_back(manual);offsets.push_back(0);for(size_t offset:offsets){auto result=FindInlineRangesAt(text,rule,offset);if(!result.empty())return result;}return {};
}
