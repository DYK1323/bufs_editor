#include "../Objects/HwpObjects/CHInsertFile.h"
#include "resource.h"
#include "native_title_zip.h"
#include <set>
#include <fstream>
#include <iterator>
#include <wincrypt.h>
#pragma comment(lib,"advapi32.lib")
namespace {
struct BoxFiles {
 std::wstring dir,filled,detail;
 ~BoxFiles(){if(!filled.empty())DeleteFileW(filled.c_str());if(!dir.empty())RemoveDirectoryW(dir.c_str());}
 bool create(){wchar_t base[MAX_PATH],name[MAX_PATH];if(!GetTempPathW(MAX_PATH,base)||!GetTempFileNameW(base,L"bxb",0,name))return false;DeleteFileW(name);if(!CreateDirectoryW(name,nullptr))return false;dir=name;filled=dir+L"\\filled.hwpx";return true;}
};
std::wstring boxNormalizePath(std::wstring value){while(!value.empty()&&iswspace(value.front()))value.erase(value.begin());while(!value.empty()&&iswspace(value.back()))value.pop_back();std::replace(value.begin(),value.end(),L'\\',L'/');const auto base=NativeConfigFolder();std::wstring normalized=base;std::replace(normalized.begin(),normalized.end(),L'\\',L'/');if(value.size()>normalized.size()&&_wcsnicmp(value.c_str(),normalized.c_str(),normalized.size())==0&&value[normalized.size()]==L'/')value=value.substr(normalized.size()+1);return value;}
std::wstring boxResolvePath(std::wstring path){if(path.size()>2&&path[1]==L':'||path.size()>1&&path[0]==L'/'&&path[1]==L'/')return path;if(path.rfind(L"templates/",0)==0&&path.rfind(L"templates/builtin/",0)!=0&&path.rfind(L"templates/custom/",0)!=0)path=L"templates/builtin/"+path.substr(10);return NativeConfigFolder()+L"/"+path;}
std::wstring boxMarker(const std::wstring& source){int n=WideCharToMultiByte(CP_UTF8,WC_ERR_INVALID_CHARS,source.data(),(int)source.size(),nullptr,0,nullptr,nullptr);if(n<=0)throw std::runtime_error("title box key");std::string data(n,' ');WideCharToMultiByte(CP_UTF8,WC_ERR_INVALID_CHARS,source.data(),(int)source.size(),&data[0],n,nullptr,nullptr);HCRYPTPROV provider=0;HCRYPTHASH hash=0;BYTE digest[20];DWORD size=sizeof(digest);bool ok=CryptAcquireContextW(&provider,nullptr,nullptr,PROV_RSA_FULL,CRYPT_VERIFYCONTEXT)&&CryptCreateHash(provider,CALG_SHA1,0,0,&hash)&&CryptHashData(hash,(BYTE*)data.data(),(DWORD)data.size(),0)&&CryptGetHashParam(hash,HP_HASHVAL,digest,&size,0);if(hash)CryptDestroyHash(hash);if(provider)CryptReleaseContext(provider,0);if(!ok||size!=20)throw std::runtime_error("title box hash");static const wchar_t hex[]=L"0123456789abcdef";std::wstring marker=L"{{bufs_title}}::";for(int i=0;i<6;++i){marker+=hex[digest[i]>>4];marker+=hex[digest[i]&15];}return marker;}
std::wstring boxTitle(const std::wstring& text){std::wstring out;bool space=false;for(wchar_t c:text){if(iswspace(c)){if(!out.empty())space=true;}else{if(space)out+=L' ';space=false;out+=c;}}return out;}
bool boxPrepare(const std::wstring& source,const std::wstring& title,const std::wstring& marker,int number,BoxFiles& files){
 if(!files.create()){files.detail=L"임시 폴더를 만들지 못했습니다. (Windows 오류 "+std::to_wstring(GetLastError())+L")";return false;}
 return titlezip::build(source,files.filled,title,marker,number,files.detail);
}
bool boxReadNumbers(const VARIANT& value,const std::wstring& marker,std::vector<int>& numbers){
 if(value.vt!=VT_BSTR||!value.bstrVal)return false;CComPtr<IXMLDOMDocument> xml;if(FAILED(xml.CoCreateInstance(__uuidof(DOMDocument60))))return false;xml->put_async(VARIANT_FALSE);xml->put_resolveExternals(VARIANT_FALSE);xml->put_validateOnParse(VARIANT_FALSE);VARIANT_BOOL loaded=VARIANT_FALSE;if(FAILED(xml->loadXML(value.bstrVal,&loaded))||loaded!=VARIANT_TRUE)return false;
 CComPtr<IXMLDOMNodeList> tables;if(FAILED(xml->selectNodes(CComBSTR(L"//*[local-name()='TABLE' or local-name()='table' or local-name()='tbl' or local-name()='TBL']"),&tables))||!tables)return false;long count=0;tables->get_length(&count);for(long i=0;i<count;++i){CComPtr<IXMLDOMNode> table;tables->get_item(i,&table);CComBSTR all;if(!table||FAILED(table->get_text(&all))||!all||std::wstring(all,all.Length()).find(marker)==std::wstring::npos)continue;CComPtr<IXMLDOMNodeList> cells;table->selectNodes(CComBSTR(L".//*[local-name()='CELL' or local-name()='cell' or local-name()='tc' or local-name()='TC']"),&cells);long n=0;if(!cells||FAILED(cells->get_length(&n))||n<2)continue;CComPtr<IXMLDOMNode> first;cells->get_item(0,&first);CComBSTR text;if(!first||FAILED(first->get_text(&text))||!text)continue;std::wstring s(text,text.Length());while(!s.empty()&&iswspace(s.front()))s.erase(s.begin());while(!s.empty()&&iswspace(s.back()))s.pop_back();if(s.empty()||s.size()>3||s.find_first_not_of(L"0123456789")!=std::wstring::npos)continue;numbers.push_back(_wtoi(s.c_str()));}return true;
}
bool boxNumbersBefore(CHwpObject& hwp,long list,long para,const std::wstring& marker,std::vector<int>& out){
 if(para<=0)return true;batchRun(hwp,L"Cancel");if(!hwp.SetPos(list,0,0))return false;BatchPosition begin;hwp.GetPos(&begin.list,&begin.para,&begin.pos);if(begin.list!=list||begin.para!=0)return false;if(!hwp.SetPos(list,para,0))return false;BatchPosition end;hwp.GetPos(&end.list,&end.para,&end.pos);if(end.list!=list||end.para!=para||!hwp.SetPos(list,0,begin.pos)||!hwp.SelectText(0,begin.pos,para,end.pos))return false;COleVariant xml(hwp.GetTextFile(L"HWPML2X",L"saveblock"));bool ok=boxReadNumbers(xml,marker,out);batchRun(hwp,L"Cancel");return ok;
}
std::wstring boxError(const BoxFiles& files){return files.detail.empty()?L"양식 처리 오류의 상세 내용을 읽지 못했습니다.":files.detail;}
bool boxInsert(CHwpObject& hwp,const std::wstring& path){CHAction action(hwp.get_HAction());CHParameterSet params(hwp.get_HParameterSet());CHInsertFile insert(params.get_HInsertFile());CDHwpParameterSet set(insert.get_HSet());if(!action.GetDefault(L"InsertFile",set))return false;insert.put_filename(path.c_str());insert.put_KeepSection(0);insert.put_KeepCharshape(1);insert.put_KeepParashape(1);insert.put_KeepStyle(1);return action.Execute(L"InsertFile",set)!=FALSE;}
}
