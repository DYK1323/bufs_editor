#pragma once
#include <string>
#include <regex>

struct NativeCaptionParts { std::wstring kind, prefix, number, suffix; };
inline bool ParseNativeCaption(const std::wstring& input, NativeCaptionParts& parts) {
 parts={};if(input.empty()||input.find_first_of(L"\r\n")!=std::wstring::npos)return false;
 size_t start=input.find_first_not_of(L" \t");if(start==std::wstring::npos)return false;
 size_t body=start,close=std::wstring::npos;wchar_t closing=0;
 switch(input[start]){case L'[':closing=L']';break;case L'<':closing=L'>';break;case L'〈':closing=L'〉';break;case L'(':closing=L')';break;case L'【':closing=L'】';break;default:break;}
 if(closing){body=start+1;close=input.find(closing,body);if(close==std::wstring::npos)return false;}
 size_t kindPos=input.find_first_not_of(L" \t",body);if(kindPos==std::wstring::npos)return false;
 size_t kindEnd=kindPos;if(input.compare(kindPos,1,L"표")==0){parts.kind=L"표";++kindEnd;}else if(input.compare(kindPos,2,L"그림")==0){parts.kind=L"그림";kindEnd+=2;}else return false;
 size_t numberStart=input.find_first_not_of(L" \t",kindEnd);if(numberStart==std::wstring::npos)return false;
 size_t numberEnd=std::wstring::npos;
 if(closing){
  if(numberStart>=close)return false;std::wstring numberText=input.substr(numberStart,close-numberStart);
  static const std::wregex numeric(L"^(-?[0-9]+(?:[.\\-][0-9]+)*)[ \\t]*$");
  std::wsmatch match;if(!std::regex_match(numberText,match,numeric))return false;
  if(numberStart==kindEnd&&input[numberStart]!=L'-')return false;numberEnd=numberStart+match.length(1);
 }else{
  if(numberStart==kindEnd)return false;
  static const std::wregex numeric(L"^([0-9]+(?:[.\\-][0-9]+)*)([.:：])(?:[ \\t]+|$)");
  std::wsmatch match;std::wstring tail=input.substr(numberStart);if(!std::regex_search(tail,match,numeric))return false;numberEnd=numberStart+match.length(1);
 }
 size_t last=numberEnd;while(last>numberStart&&input[last-1]>=L'0'&&input[last-1]<=L'9')--last;if(last==numberEnd)return false;
 parts.prefix=input.substr(0,last);parts.number=input.substr(last,numberEnd-last);parts.suffix=input.substr(numberEnd);return true;
}
