#pragma once
#include <windows.h>
#include <algorithm>
#include <string>
#include <vector>

#pragma comment(lib, "Normaliz.lib")

enum class DocumentStyleMatch { Exact, Normalized, Missing, WrongType, Ambiguous, Unavailable };

inline std::wstring NormalizeDocumentStyleName(const std::wstring& input){
 if(input.empty())return {};
 int size=NormalizeString(NormalizationKC,input.data(),(int)input.size(),nullptr,0);
 std::wstring normalized=input;
 if(size>0){std::wstring buffer(size,L'\0');int written=NormalizeString(NormalizationKC,input.data(),(int)input.size(),&buffer[0],size);if(written>0){buffer.resize(written);normalized=buffer;}}
 size=LCMapStringEx(LOCALE_NAME_INVARIANT,LCMAP_LOWERCASE,normalized.data(),(int)normalized.size(),nullptr,0,nullptr,nullptr,0);
 if(size>0){std::wstring buffer(size,L'\0');int written=LCMapStringEx(LOCALE_NAME_INVARIANT,LCMAP_LOWERCASE,normalized.data(),(int)normalized.size(),&buffer[0],size,nullptr,nullptr,0);if(written>0){buffer.resize(written);normalized=buffer;}}
 std::wstring result;
 for(wchar_t c:normalized){
  WORD type=0;GetStringTypeW(CT_CTYPE1,&c,1,&type);
  if((type&C1_SPACE)||c==0xfeff||c==0x200b||c==0x200c||c==0x200d)continue;
  if((c>=0x2010&&c<=0x2015)||c==0x2212||c==0xff0d)c=L'-';
  if(c==0x00df){result+=L"ss";continue;}if(c==0x03c2)c=0x03c3;
  result+=c;
 }
 return result;
}

inline DocumentStyleMatch MatchDocumentStyle(const std::wstring& name,const std::vector<std::wstring>& same,const std::vector<std::wstring>& other,bool available){
 if(!available)return DocumentStyleMatch::Unavailable;
 auto exact=std::count(same.begin(),same.end(),name);
 if(exact>1)return DocumentStyleMatch::Ambiguous;if(exact==1)return DocumentStyleMatch::Exact;
 const auto normalized=NormalizeDocumentStyleName(name);size_t matches=0;
 for(const auto& candidate:same)if(NormalizeDocumentStyleName(candidate)==normalized)++matches;
 if(matches>1)return DocumentStyleMatch::Ambiguous;if(matches==1)return DocumentStyleMatch::Normalized;
 for(const auto& candidate:other)if(candidate==name||NormalizeDocumentStyleName(candidate)==normalized)return DocumentStyleMatch::WrongType;
 return DocumentStyleMatch::Missing;
}
