#include "stdafx.h"
#include "native_presets.h"
#include "native_caption_parser.h"
#include "resource.h"
#include <map>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <algorithm>
#include <cmath>
#include <set>
#include <cwctype>
#pragma comment(lib, "Normaliz.lib")

namespace {
struct Json {
 enum Type {Null,Object,Array,String,Number,Bool} type=Null;
 std::map<std::wstring,Json> obj; std::vector<Json> arr; std::wstring value;
 Json& operator[](const std::wstring& key) { type=Object; return obj[key]; }
 const Json& get(const std::wstring& key) const { static Json empty; auto p=obj.find(key); return p==obj.end()?empty:p->second; }
 std::wstring text(const wchar_t* fallback=L"") const { return type==String||type==Number?value:fallback; }
 bool boolean(bool fallback=true) const { return type==Bool?value==L"true":fallback; }
 static Json str(const std::wstring& v) { Json j;j.type=String;j.value=v;return j; }
 static Json num(double v) { Json j;j.type=Number;j.value=std::to_wstring(v);return j; }
 static Json flag(bool v) {Json j;j.type=Bool;j.value=v?L"true":L"false";return j;}
};
struct Parser {
 const std::wstring& s; size_t p=0; int depth=0;
 void ws(){while(p<s.size()&&iswspace(s[p]))++p;}
 wchar_t take(){if(p>=s.size())throw std::runtime_error("Unexpected JSON end");return s[p++];}
 std::wstring string(){if(take()!=L'"')throw std::runtime_error("Expected JSON string"); std::wstring r; for(;;){wchar_t c=take();if(c==L'"')return r;if(c==L'\\'){c=take();if(c==L'u'){unsigned v=0;for(int i=0;i<4;i++){wchar_t h=take();v=v*16+(h>=L'0'&&h<=L'9'?h-L'0':h>=L'a'&&h<=L'f'?h-L'a'+10:h>=L'A'&&h<=L'F'?h-L'A'+10:throw std::runtime_error("Bad JSON escape"));}c=(wchar_t)v;}else if(c==L'n')c=L'\n';else if(c==L'r')c=L'\r';else if(c==L't')c=L'\t';else if(c==L'b')c=L'\b';else if(c==L'f')c=L'\f';else if(c!=L'"'&&c!=L'\\'&&c!=L'/')throw std::runtime_error("Bad JSON escape");}r+=c;}}
 Json parse(){ws();if(++depth>64)throw std::runtime_error("JSON nesting too deep");Json j;wchar_t c=p<s.size()?s[p]:0;
 if(c==L'{'){j.type=Json::Object;++p;ws();if(p<s.size()&&s[p]==L'}')++p;else for(;;){ws();auto key=string();ws();if(take()!=L':')throw std::runtime_error("Bad JSON object");j.obj[key]=parse();ws();c=take();if(c==L'}')break;if(c!=L',')throw std::runtime_error("Bad JSON object");}}
 else if(c==L'['){j.type=Json::Array;++p;ws();if(p<s.size()&&s[p]==L']')++p;else for(;;){j.arr.push_back(parse());ws();c=take();if(c==L']')break;if(c!=L',')throw std::runtime_error("Bad JSON array");}}
 else if(c==L'"'){j.type=Json::String;j.value=string();}
 else {size_t b=p;while(p<s.size()&&!iswspace(s[p])&&s[p]!=L','&&s[p]!=L'}'&&s[p]!=L']')++p;j.value=s.substr(b,p-b);if(j.value==L"true"||j.value==L"false")j.type=Json::Bool;else if(j.value==L"null")j.type=Json::Null;else {if(j.value.empty()||j.value.find_first_not_of(L"0123456789.-+eE")!=std::wstring::npos)throw std::runtime_error("Invalid JSON token");wchar_t* end=nullptr;double n=wcstod(j.value.c_str(),&end);if(!end||*end||!std::isfinite(n))throw std::runtime_error("Bad JSON number");j.type=Json::Number;}}
 --depth;return j;}
};
std::wstring quote(const std::wstring& s){std::wstring r=L"\"";for(wchar_t c:s){if(c==L'"'||c==L'\\'){r+=L'\\';r+=c;}else if(c==L'\n')r+=L"\\n";else if(c==L'\r')r+=L"\\r";else if(c==L'\t')r+=L"\\t";else if(c<32){wchar_t b[8];swprintf_s(b,L"\\u%04x",c);r+=b;}else r+=c;}return r+L"\"";}
std::wstring dump(const Json& j){if(j.type==Json::String)return quote(j.value);if(j.type==Json::Null)return L"null";if(j.type==Json::Number||j.type==Json::Bool)return j.value;std::wstring r=j.type==Json::Object?L"{":L"[";bool first=true;if(j.type==Json::Object){for(auto& x:j.obj){if(!first)r+=L",";first=false;r+=quote(x.first)+L":"+dump(x.second);}}else for(auto& x:j.arr){if(!first)r+=L",";first=false;r+=dump(x);}return r+(j.type==Json::Object?L"}":L"]");}
std::wstring folder(){wchar_t b[32768];DWORD n=GetEnvironmentVariableW(L"APPDATA",b,32768);if(!n||n>=32768)throw std::runtime_error("APPDATA unavailable");std::wstring r=std::wstring(b)+L"\\BUFS-HWP-Editor";CreateDirectoryW(r.c_str(),NULL);return r;}
Json parseBytes(std::string bytes){if(bytes.size()>8*1024*1024)throw std::runtime_error("Settings too large");if(bytes.substr(0,3)=="\xef\xbb\xbf")bytes.erase(0,3);int n=MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,bytes.data(),(int)bytes.size(),NULL,0);if(n<=0)throw std::runtime_error("Invalid settings UTF-8");std::wstring s(n,L' ');MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,bytes.data(),(int)bytes.size(),&s[0],n);Parser p{s};Json j=p.parse();p.ws();if(p.p!=s.size())throw std::runtime_error("Trailing settings data");return j;}
Json read(const std::wstring& path){std::ifstream f(path,std::ios::binary);if(!f)throw std::runtime_error("Cannot open settings");return parseBytes(std::string((std::istreambuf_iterator<char>(f)),{}));}
Json defaultResource(int resourceId){
 HMODULE module=nullptr;
 if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,reinterpret_cast<LPCWSTR>(&defaultResource),&module))throw std::runtime_error("Cannot find settings module");
 HRSRC resource=FindResourceW(module,MAKEINTRESOURCEW(resourceId),RT_RCDATA);
 if(!resource)throw std::runtime_error("Default settings resource missing");
 HGLOBAL data=LoadResource(module,resource);const char* bytes=static_cast<const char*>(LockResource(data));DWORD size=SizeofResource(module,resource);
 if(!bytes||!size)throw std::runtime_error("Cannot load default settings");
 return parseBytes(std::string(bytes,size));
}
void createIfMissing(const std::wstring& path,const Json& value){
 if(GetFileAttributesW(path.c_str())!=INVALID_FILE_ATTRIBUTES)return;
 std::wstring s=dump(value);int n=WideCharToMultiByte(CP_UTF8,0,s.data(),(int)s.size(),NULL,0,NULL,NULL);
 if(n<=0)throw std::runtime_error("Cannot encode settings");
 std::string bytes(n,' ');WideCharToMultiByte(CP_UTF8,0,s.data(),(int)s.size(),&bytes[0],n,NULL,NULL);
 auto directory=path.substr(0,path.find_last_of(L"\\/"));wchar_t temporary[MAX_PATH];
 if(!GetTempFileNameW(directory.c_str(),L"buf",0,temporary))throw std::runtime_error("Cannot create temporary settings");
 try {
  std::ofstream file(temporary,std::ios::binary|std::ios::trunc);file.write(bytes.data(),bytes.size());file.close();
  if(!file)throw std::runtime_error("Settings write failed");
  if(!MoveFileExW(temporary,path.c_str(),MOVEFILE_WRITE_THROUGH)){
   DWORD error=GetLastError();if(error!=ERROR_ALREADY_EXISTS&&error!=ERROR_FILE_EXISTS)throw std::runtime_error("Settings creation failed");
  }
 } catch(...) {DeleteFileW(temporary);throw;}
 DeleteFileW(temporary);
}
void write(const std::wstring& path,const Json& j){std::wstring s=dump(j);int n=WideCharToMultiByte(CP_UTF8,0,s.data(),(int)s.size(),NULL,0,NULL,NULL);std::string b(n,' ');WideCharToMultiByte(CP_UTF8,0,s.data(),(int)s.size(),&b[0],n,NULL,NULL);auto tmp=path+L".native.tmp";{std::ofstream f(tmp,std::ios::binary|std::ios::trunc);f.write(b.data(),b.size());if(!f)throw std::runtime_error("Settings write failed");}if(!MoveFileExW(tmp.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))throw std::runtime_error("Settings replace failed");}
Json config, library, styleLibrary;bool loaded=false;
void mergeNamed(Json& target,const Json& source,const wchar_t* key){
 const Json& incoming=source.get(key); if(incoming.type!=Json::Array)return;
 if(target.type!=Json::Array){target.type=Json::Array;target.arr.clear();}
 for(const auto& item:incoming.arr){auto name=item.get(L"name").text();if(name.empty())continue;bool found=false;for(auto& old:target.arr)if(old.get(L"name").text()==name){old=item;found=true;break;}if(!found)target.arr.push_back(item);}
}
void load(){if(loaded)return;auto f=folder();
 const auto configPath=f+L"\\table-settings.json";
 const auto presetPath=f+L"\\table-presets.json";
 if(GetFileAttributesW(configPath.c_str())!=INVALID_FILE_ATTRIBUTES)config=read(configPath);
 if(GetFileAttributesW((f+L"\\table-presets.json").c_str())!=INVALID_FILE_ATTRIBUTES){library=read(f+L"\\table-presets.json");if(library.get(L"presets").obj.empty())throw std::runtime_error("No table presets");}
 else{if(config.type==Json::Null)config=defaultResource(IDR_DEFAULT_TABLE_SETTINGS);library[L"active"]=Json::str(L"기본");library[L"presets"][L"기본"][L"settings"]=config;library[L"presets"][L"기본"][L"apply_content_style"]=Json::flag(true);}
 auto active=library.get(L"active").text();if(!library.get(L"presets").obj.count(active))throw std::runtime_error("Invalid active preset");
 if(config.type==Json::Null)config=library.get(L"presets").get(active).get(L"settings");
 const auto stylePath=f+L"\\table-style-library.json";
 if(GetFileAttributesW(stylePath.c_str())!=INVALID_FILE_ATTRIBUTES) styleLibrary=read(stylePath);
 else {
  const auto& settings=library.get(L"presets").get(active).get(L"settings");
  styleLibrary[L"palette"]=settings.get(L"palette").type==Json::Array?settings.get(L"palette"):config.get(L"palette");
  styleLibrary[L"line_presets"]=settings.get(L"line_presets").type==Json::Object?settings.get(L"line_presets"):config.get(L"line_presets");
 }
 createIfMissing(configPath,config);createIfMissing(presetPath,library);createIfMissing(stylePath,styleLibrary);
 loaded=true;}
double number(const Json& j,double fallback){try{auto t=j.text();size_t end=0;double v=std::stod(t,&end);return end==t.size()&&std::isfinite(v)?v:fallback;}catch(...){return fallback;}}
COLORREF color(const Json& settings,const std::wstring& name,COLORREF fallback){for(auto& c:settings.get(L"palette").arr)if(c.get(L"name").text()==name){auto& a=c.get(L"rgb").arr;if(a.size()==3)return RGB((int)number(a[0],0),(int)number(a[1],0),(int)number(a[2],0));}return fallback;}
NativePreset extract(){
 load(); NativePreset p;
 p.name=library.get(L"active").text();
 const auto& entry=library.get(L"presets").get(p.name);
 const auto& s=entry.get(L"settings"); const auto& m=s.get(L"table_margins");
 p.cellLeft=number(m.get(L"cell_left"),2);p.cellRight=number(m.get(L"cell_right"),2);
 p.cellTop=number(m.get(L"cell_top"),2);p.cellBottom=number(m.get(L"cell_bottom"),2);
 p.outsideLeft=number(m.get(L"outside_left"),0);p.outsideRight=number(m.get(L"outside_right"),0);
 p.outsideTop=number(m.get(L"outside_top"),0);p.outsideBottom=number(m.get(L"outside_bottom"),3);
 p.paragraphStyle=s.get(L"markdown_table").get(L"paragraph_style").text();
 p.tableStyle=s.get(L"markdown_table").get(L"table_style_preset").text(L"thin_top_bottom");
 p.applyContentStyle=entry.get(L"apply_content_style").boolean();
 p.fitWidth=s.get(L"table_auto").get(L"fit_width").boolean();
 const auto& title=s.get(L"title_cell");
 p.titleFill=color(styleLibrary,title.get(L"background_color").text(),p.titleFill);
 p.titleText=color(styleLibrary,title.get(L"text_color").text(),p.titleText);
 p.titleParagraphStyle=title.get(L"paragraph_style").text();
 p.titleCharacterStyle=title.get(L"character_style").text();
 const wchar_t* names[]={L"thin",L"thick",L"double",L"dotted",L"none"};
 const wchar_t* defaults[]={L"solid",L"solid",L"double",L"dot",L"none"};
 const wchar_t* widths[]={L"0.12mm",L"0.3mm",L"0.7mm",L"0.12mm",L"0.12mm"};
 for(int i=0;i<5;++i){
  const auto& line=styleLibrary.get(L"line_presets").get(names[i]);
  p.lines[i].type=line.get(L"type").text(defaults[i]);
  p.lines[i].width=line.get(L"width").text(widths[i]);
  p.lines[i].color=color(styleLibrary,line.get(L"color").text(),p.lineColor);
 }
 p.lineColor=p.lines[0].color;p.lineWidthMm=p.lines[0].width;
 const wchar_t* edges[]={L"top",L"bottom",L"left",L"right",L"inside_horz",L"inside_vert"};
 for(int i=0;i<6;++i){
  p.titleBorders[i]=title.get(L"borders").get(edges[i]).text(L"thin");
  const auto name=title.get(L"border_colors").get(edges[i]).text();
  p.titleBorderColors[i]=(name.empty()||name==L"기본값")?CLR_INVALID:color(styleLibrary,name,CLR_INVALID);
 }
 return p;
}
void backupOnce(const std::wstring& path){
 if(GetFileAttributesW(path.c_str())==INVALID_FILE_ATTRIBUTES)return;
 auto backup=path+L".before-native-migration.bak";
 if(GetFileAttributesW(backup.c_str())==INVALID_FILE_ATTRIBUTES && !CopyFileW(path.c_str(),backup.c_str(),TRUE) && GetLastError()!=ERROR_FILE_EXISTS)
  throw std::runtime_error("Could not back up existing settings");
}
void persist(){auto& entry=library[L"presets"][library.get(L"active").text()];for(auto& x:entry[L"settings"].obj)config[x.first]=x.second;config[L"palette"]=styleLibrary.get(L"palette");config[L"line_presets"]=styleLibrary.get(L"line_presets");auto f=folder();
 backupOnce(f+L"\\table-presets.json");backupOnce(f+L"\\table-settings.json");
 write(f+L"\\table-style-library.json",styleLibrary);write(f+L"\\table-presets.json",library);write(f+L"\\table-settings.json",config);}
#include "native_settings_ui.inc"

}
NativePreset ActiveNativePreset(){return extract();}
std::wstring NativeConfigFolder(){return folder();}
std::wstring NativeTitleBoxDefaultTemplate(){const auto path=folder()+L"\\table-settings.json";if(GetFileAttributesW(path.c_str())!=INVALID_FILE_ATTRIBUTES){auto value=read(path).get(L"title_number_box").get(L"template_file").text();if(!value.empty())return value;}return L"templates/builtin/대제목_번호박스.hwpx";}
bool NativeTitleBoxEnabled(){const auto path=folder()+L"\\table-settings.json";if(GetFileAttributesW(path.c_str())!=INVALID_FILE_ATTRIBUTES)return read(path).get(L"title_number_box").get(L"enabled").boolean(true);return true;}
bool InitializeNativeTitleBoxTemplate(){
 try{
  const auto base=folder()+L"\\templates";if(!CreateDirectoryW(base.c_str(),nullptr)&&GetLastError()!=ERROR_ALREADY_EXISTS)return false;
  const auto builtin=base+L"\\builtin";if(!CreateDirectoryW(builtin.c_str(),nullptr)&&GetLastError()!=ERROR_ALREADY_EXISTS)return false;
  const auto target=builtin+L"\\대제목_번호박스.hwpx";
  DWORD attributes=GetFileAttributesW(target.c_str());if(attributes!=INVALID_FILE_ATTRIBUTES)return (attributes&FILE_ATTRIBUTE_DIRECTORY)==0;
  HMODULE module=nullptr;if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,reinterpret_cast<LPCWSTR>(&InitializeNativeTitleBoxTemplate),&module))return false;
  HRSRC resource=FindResourceW(module,MAKEINTRESOURCEW(IDR_DEFAULT_TITLE_BOX),RT_RCDATA);if(!resource)return false;
  HGLOBAL loadedResource=LoadResource(module,resource);const void* bytes=LockResource(loadedResource);DWORD size=SizeofResource(module,resource);if(!bytes||!size)return false;
  wchar_t temporary[MAX_PATH];if(!GetTempFileNameW(builtin.c_str(),L"buf",0,temporary))return false;
  HANDLE file=CreateFileW(temporary,GENERIC_WRITE,0,nullptr,TRUNCATE_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);bool success=false;
  if(file!=INVALID_HANDLE_VALUE){DWORD written=0;success=WriteFile(file,bytes,size,&written,nullptr)&&written==size&&FlushFileBuffers(file);CloseHandle(file);}
  if(success&&!MoveFileExW(temporary,target.c_str(),MOVEFILE_WRITE_THROUGH)){DWORD error=GetLastError();success=error==ERROR_ALREADY_EXISTS||error==ERROR_FILE_EXISTS;}
  DeleteFileW(temporary);return success;
 }catch(...){return false;}
}
void InitializeNativeStyleSets(){
 const auto path=folder()+L"\\style-sets.json";
 if(GetFileAttributesW(path.c_str())==INVALID_FILE_ATTRIBUTES)createIfMissing(path,defaultResource(IDR_DEFAULT_STYLE_SETS));
}
static std::wstring trimStyle(std::wstring value){
 size_t first=0,last=value.size();while(first<last&&iswspace(value[first]))++first;while(last>first&&iswspace(value[last-1]))--last;
 return value.substr(first,last-first);
}
static std::wstring styleText(const Json& value){return trimStyle(value.text());}
static bool styleBool(const Json& value,bool fallback){
 if(value.type==Json::Null)return fallback;if(value.type==Json::Bool)return value.value==L"true";
 if(value.type==Json::String)return !value.value.empty();if(value.type==Json::Number)return number(value,0)!=0;
 if(value.type==Json::Array)return !value.arr.empty();if(value.type==Json::Object)return !value.obj.empty();return fallback;
}
static std::vector<std::wstring> styleValues(const Json& value){
 std::vector<std::wstring> result;std::set<std::wstring> seen;
 if(value.type==Json::Array)for(const auto& item:value.arr){auto text=styleText(item);if(!text.empty()&&seen.insert(text).second)result.push_back(text);}
 return result;
}
static std::wstring joinStyleValues(const std::vector<std::wstring>& values){
 std::wstring result;for(const auto& value:values){if(!result.empty())result+=L", ";result+=value;}return result;
}
static std::wstring normalizedStyleName(const std::wstring& name){
 int n=NormalizeString(NormalizationKC,name.data(),(int)name.size(),nullptr,0);std::wstring result;
 if(n>0){result.resize(n);n=NormalizeString(NormalizationKC,name.data(),(int)name.size(),&result[0],n);if(n>0)result.resize(n);else result=name;}else result=name;
 std::wstring clean;for(wchar_t c:result){if(iswspace(c)||c==0xfeff||c==0x200b||c==0x200c||c==0x200d)continue;clean+=towlower(c);}return clean;
}
static int inferredLevel(const std::wstring& name){
 auto normalized=normalizedStyleName(name);auto pos=normalized.find(L"개요");if(pos==std::wstring::npos)return 0;
 pos+=2;while(pos<normalized.size()&&(normalized[pos]<L'0'||normalized[pos]>L'9'))++pos;
 int level=0;while(pos<normalized.size()&&normalized[pos]>=L'0'&&normalized[pos]<=L'9'){level=level>100000?100000:level*10+(normalized[pos]-L'0');++pos;}return level;
}
static std::wstring groupKey(std::wstring value){
 value=trimStyle(value);const std::pair<const wchar_t*,const wchar_t*> aliases[]={{L"본문",L"body"},{L"표",L"table"},{L"주석",L"note"},{L"증빙",L"proof"},{L"별첨",L"appendix"},{L"기타1",L"custom1"},{L"기타2",L"custom2"}};
 for(const auto& alias:aliases)if(value==alias.first)return alias.second;return value;
}
static std::wstring groupLabel(const std::wstring& value){
 const std::pair<const wchar_t*,const wchar_t*> labels[]={{L"body",L"본문"},{L"table",L"표"},{L"note",L"주석"},{L"proof",L"증빙"},{L"appendix",L"별첨"},{L"custom1",L"기타1"},{L"custom2",L"기타2"}};
 for(const auto& label:labels)if(value==label.first)return label.second;return value;
}
static const Json& fieldOrLegacy(const Json& object,const wchar_t* field,const Json& legacy,const wchar_t* oldField){
 return object.obj.count(field)?object.get(field):legacy.get(oldField);
}
static int styleLevel(const Json& value){try{auto t=styleText(value);if(t.empty())return 0;size_t end=0;int n=std::stoi(t,&end);return end==t.size()?(n > 0 ? n : 0):0;}catch(...){return 0;}}
static NativeInlineRuleData extractRule(const Json& source){
 NativeInlineRuleData rule;rule.sourceJson=dump(source);rule.name=styleText(source.get(L"name"));
 rule.typeKey=styleText(source.obj.count(L"type")?source.get(L"type"):source.get(L"rule_type"));rule.role=styleText(source.get(L"style_role"));
 rule.targetKey=styleText(source.get(L"target"));std::transform(rule.targetKey.begin(),rule.targetKey.end(),rule.targetKey.begin(),towlower);
 if(rule.targetKey==L"table"||rule.targetKey==L"표")rule.targetKey=L"table";
 else if(rule.targetKey==L"all"||rule.targetKey==L"both"||rule.targetKey==L"body_table"||rule.targetKey==L"본문+표"||rule.targetKey==L"전체")rule.targetKey=L"all";else rule.targetKey=L"body";
 rule.includeWrapper=styleBool(source.get(L"include_wrapper"),true);rule.removeMarkers=styleBool(source.get(L"remove_markers"),false);rule.enabled=styleBool(source.get(L"enabled"),true);
 rule.type=rule.typeKey;if(rule.type==L"leading_parenthesized_after_identifier")rule.type=L"첫머리 괄호 키워드";else if(rule.type==L"leading_text_before_colon_after_identifier")rule.type=L"첫머리 콜론 앞";else if(rule.type==L"markdown_bold")rule.type=L"마크다운 굵게";
 rule.target=rule.targetKey==L"table"?L"표":rule.targetKey==L"all"?L"본문+표":L"본문";
 if(rule.includeWrapper)rule.options=L"괄호포함";if(rule.removeMarkers){if(!rule.options.empty())rule.options+=L", ";rule.options+=L"표식삭제";}if(!rule.enabled){if(!rule.options.empty())rule.options+=L", ";rule.options+=L"꺼짐";}
 return rule;
}
static NativeStyleSetData extractStyleSet(const Json& set){
 NativeStyleSetData result;result.name=styleText(set.get(L"name"));result.sourceJson=dump(set);
 result.paragraphStylesJson=dump(set.get(L"paragraph_styles"));result.characterStylesJson=dump(set.get(L"character_styles"));result.inlineRulesJson=dump(set.get(L"inline_rules"));result.roleConfigsJson=dump(set.get(L"role_configs"));
 for(const auto& role:set.get(L"role_configs").obj){auto name=trimStyle(role.first), path=styleText(role.second.get(L"template_file"));if(!name.empty()&&!path.empty()){std::replace(path.begin(),path.end(),L'\\',L'/');result.roleTemplates[name]=path;}}
 for(int kind=0;kind<2;++kind){
  const auto& values=set.get(kind?L"character_styles":L"paragraph_styles");auto& names=kind?result.characterStyles:result.paragraphStyles;auto& entries=kind?result.characterEntries:result.paragraphEntries;std::set<std::wstring> seen;
  if(values.type!=Json::Array)continue;
  for(const auto& source:values.arr){
   NativeStyleEntryData entry;entry.sourceJson=dump(source);entry.name=source.type==Json::Object?styleText(source.get(L"name")):styleText(source);if(entry.name.empty()||!seen.insert(entry.name).second)continue;
   entry.tableStyle=styleBool(source.get(L"table_style"),false);entry.captionStyle=styleBool(source.get(L"caption_style"),false);entry.markerValues=styleValues(source.get(L"outline_markers"));entry.roleValues=styleValues(source.get(L"roles"));
   if(!source.obj.count(L"roles")&&normalizedStyleName(entry.name).find(L"굵게")!=std::wstring::npos)entry.roleValues.push_back(entry.tableStyle?L"table_bold":L"body_bold");
   if(!kind&&entry.name==L"대제목"&&std::find(entry.markerValues.begin(),entry.markerValues.end(),L"대제목")!=entry.markerValues.end()&&std::find(entry.roleValues.begin(),entry.roleValues.end(),L"title_number_box")==entry.roleValues.end())entry.roleValues.push_back(L"title_number_box");
   const auto& numbering=source.get(L"numbering");entry.numberingLevelValue=styleLevel(fieldOrLegacy(numbering,L"level",source,L"numbering_level"));if(!entry.numberingLevelValue)entry.numberingLevelValue=inferredLevel(entry.name);
   entry.numberingGroupKey=groupKey(styleText(fieldOrLegacy(numbering,L"group",source,L"numbering_group")));if(entry.numberingGroupKey.empty()&&inferredLevel(entry.name))entry.numberingGroupKey=entry.tableStyle?L"table":L"body";
   const auto& restart=fieldOrLegacy(numbering,L"restart_after_higher_level",source,L"restart_after_higher_level");entry.numberingRestart=styleBool(restart,entry.numberingLevelValue!=0);
   entry.templateFile=styleText(source.get(L"template_file"));std::replace(entry.templateFile.begin(),entry.templateFile.end(),L'\\',L'/');
   entry.markers=joinStyleValues(entry.markerValues);entry.roles=joinStyleValues(entry.roleValues);entry.numberingGroup=groupLabel(entry.numberingGroupKey);if(entry.numberingLevelValue)entry.numberingLevel=std::to_wstring(entry.numberingLevelValue);
   names.push_back(entry.name);entries.push_back(entry);
  }
 }
 Json defaults;const Json* rules=&set.get(L"inline_rules");
 if(!set.obj.count(L"inline_rules")){
  const wchar_t* names[]={L"첫머리 괄호 키워드",L"마크다운 굵게",L"첫머리 콜론 앞"};const wchar_t* types[]={L"leading_parenthesized_after_identifier",L"markdown_bold",L"leading_text_before_colon_after_identifier"};defaults.type=Json::Array;
  for(int target=0;target<2;++target)for(int i=0;i<3;++i){Json item;item[L"name"]=Json::str(names[i]);item[L"type"]=Json::str(types[i]);item[L"target"]=Json::str(target?L"table":L"body");item[L"style_role"]=Json::str(target?L"table_bold":L"body_bold");item[L"include_wrapper"]=Json::flag(i!=2);item[L"remove_markers"]=Json::flag(i==1);defaults.arr.push_back(item);}rules=&defaults;
 }
 std::set<std::wstring> seenRules;if(rules->type==Json::Array)for(const auto& source:rules->arr){if(source.type!=Json::Object)continue;auto rule=extractRule(source);if(rule.name.empty()||rule.typeKey.empty()||rule.role.empty())continue;auto key=rule.name+L"\x1f"+rule.typeKey+L"\x1f"+rule.role;if(seenRules.insert(key).second)result.rules.push_back(rule);}
 return result;
}
std::vector<NativeStyleSetData> LoadNativeStyleSets(){
 InitializeNativeStyleSets();Json document=read(folder()+L"\\style-sets.json");
 const auto& sets=document.get(L"style_sets");if(sets.type!=Json::Array)throw std::runtime_error("Invalid style sets");
 std::vector<NativeStyleSetData> result;
 for(const auto& set:sets.arr)if(set.type==Json::Object&&!styleText(set.get(L"name")).empty())result.push_back(extractStyleSet(set));
 if(result.empty())throw std::runtime_error("No style sets");return result;
}
NativeStyleSetData LoadNativeStyleSet(){
 auto sets=LoadNativeStyleSets();Json document=read(folder()+L"\\style-sets.json");auto active=styleText(document.get(L"active_set"));
 for(const auto& set:sets)if(set.name==active)return set;
 return sets.front();
}
static std::string readStyleBytes(const std::wstring& path){
 std::ifstream file(path,std::ios::binary);if(!file)throw std::runtime_error("Cannot open style settings");
 std::string bytes((std::istreambuf_iterator<char>(file)),{});if(file.bad())throw std::runtime_error("Cannot read style settings");return bytes;
}
NativeStyleSettingsSnapshot ReadNativeStyleSettingsSnapshot(){
 InitializeNativeStyleSets();NativeStyleSettingsSnapshot snapshot;snapshot.originalBytes=readStyleBytes(folder()+L"\\style-sets.json");
 const auto document=parseBytes(snapshot.originalBytes);if(document.type!=Json::Object||document.get(L"style_sets").type!=Json::Array)throw std::runtime_error("Invalid style settings");return snapshot;
}
static bool patchStyleSettings(Json& document,const NativeStyleSettingsPatch& patch){
 if(patch.path.empty())return false;Parser parser{patch.valueJson};Json replacement=parser.parse();parser.ws();if(parser.p!=patch.valueJson.size())return false;
 Json* current=&document;
 for(size_t i=0;i<patch.path.size();++i){
  const auto& key=patch.path[i];const bool last=i+1==patch.path.size();
  if(current->type==Json::Object){
   if(last){current->obj[key]=replacement;return true;}
   auto found=current->obj.find(key);if(found==current->obj.end())return false;current=&found->second;
  }else if(current->type==Json::Array){
   if(key.empty()||key.find_first_not_of(L"0123456789")!=std::wstring::npos)return false;
   size_t index=0;try{size_t end=0;auto parsed=std::stoull(key,&end);if(end!=key.size()||parsed>=current->arr.size())return false;index=static_cast<size_t>(parsed);}catch(...){return false;}
   if(index>=current->arr.size())return false;if(last){current->arr[index]=replacement;return true;}current=&current->arr[index];
  }else return false;
 }
 return false;
}
static std::string styleUtf8(const std::wstring& value){
 int size=WideCharToMultiByte(CP_UTF8,WC_ERR_INVALID_CHARS,value.data(),(int)value.size(),nullptr,0,nullptr,nullptr);
 if(size<=0)throw std::runtime_error("Cannot encode style settings");std::string result(size,' ');
 if(WideCharToMultiByte(CP_UTF8,WC_ERR_INVALID_CHARS,value.data(),(int)value.size(),&result[0],size,nullptr,nullptr)!=size)throw std::runtime_error("Cannot encode style settings");return result;
}
NativeStyleSaveResult SaveNativeStyleSettings(NativeStyleSettingsSnapshot& snapshot,const std::vector<NativeStyleSettingsPatch>& patches){
 std::wstring temporary;
 try{
  const auto path=folder()+L"\\style-sets.json";
  if(readStyleBytes(path)!=snapshot.originalBytes)return NativeStyleSaveResult::Conflict;
  Json document=parseBytes(snapshot.originalBytes);
  try{for(const auto& patch:patches)if(!patchStyleSettings(document,patch))return NativeStyleSaveResult::InvalidPatch;}
  catch(...){return NativeStyleSaveResult::InvalidPatch;}
  if(document.type!=Json::Object||document.get(L"style_sets").type!=Json::Array)return NativeStyleSaveResult::InvalidPatch;
  const std::string bytes=styleUtf8(dump(document));
  wchar_t name[MAX_PATH];const auto directory=path.substr(0,path.find_last_of(L"\\/"));
  if(!GetTempFileNameW(directory.c_str(),L"bss",0,name))return NativeStyleSaveResult::IoError;temporary=name;
  {std::ofstream file(temporary,std::ios::binary|std::ios::trunc);if(!file)throw std::runtime_error("Cannot open temporary settings");file.write(bytes.data(),bytes.size());file.flush();if(!file)throw std::runtime_error("Cannot write temporary settings");file.close();if(!file)throw std::runtime_error("Cannot close temporary settings");}
  if(readStyleBytes(path)!=snapshot.originalBytes){DeleteFileW(temporary.c_str());return NativeStyleSaveResult::Conflict;}
  if(!MoveFileExW(temporary.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))throw std::runtime_error("Cannot replace style settings");
  snapshot.originalBytes=bytes;return NativeStyleSaveResult::Saved;
 }catch(...){if(!temporary.empty())DeleteFileW(temporary.c_str());return NativeStyleSaveResult::IoError;}
}

NativeStyleSaveResult ChangeNativeStyleSet(NativeStyleSettingsSnapshot& snapshot,NativeStyleSetOperation operation,const std::wstring& oldName,const std::wstring& requestedName){
 try{
  Json document=parseBytes(snapshot.originalBytes);Json sets=document.get(L"style_sets");if(sets.type!=Json::Array)return NativeStyleSaveResult::InvalidPatch;
  auto name=trimStyle(requestedName);size_t selected=sets.arr.size();size_t oldMatches=0;
  for(size_t i=0;i<sets.arr.size();++i){auto current=styleText(sets.arr[i].get(L"name"));if(current==oldName){selected=i;++oldMatches;}}
  if(operation!=NativeStyleSetOperation::Add&&oldMatches!=1)return NativeStyleSaveResult::InvalidPatch;
  if(operation!=NativeStyleSetOperation::Delete){if(name.empty())return NativeStyleSaveResult::InvalidPatch;for(size_t i=0;i<sets.arr.size();++i)if((operation==NativeStyleSetOperation::Add||i!=selected)&&styleText(sets.arr[i].get(L"name"))==name)return NativeStyleSaveResult::InvalidPatch;}
  std::wstring active;
  if(operation==NativeStyleSetOperation::Add){Json set;set[L"name"]=Json::str(name);set[L"paragraph_styles"].type=Json::Array;set[L"character_styles"].type=Json::Array;set[L"role_configs"].type=Json::Object;sets.arr.push_back(set);active=name;}
  else if(operation==NativeStyleSetOperation::Rename){sets.arr[selected][L"name"]=Json::str(name);active=name;}
  else {if(sets.arr.size()<=1)return NativeStyleSaveResult::InvalidPatch;sets.arr.erase(sets.arr.begin()+selected);if(selected>=sets.arr.size())selected=sets.arr.size()-1;active=styleText(sets.arr[selected].get(L"name"));if(active.empty())return NativeStyleSaveResult::InvalidPatch;}
  NativeStyleSettingsPatch setsPatch{{L"style_sets"},dump(sets)},activePatch{{L"active_set"},quote(active)};
  return SaveNativeStyleSettings(snapshot,{setsPatch,activePatch});
 }catch(...){return NativeStyleSaveResult::InvalidPatch;}
}

NativeStyleSaveResult ImportNativeStyleSet(NativeStyleSettingsSnapshot& snapshot,const std::wstring& requestedName,const std::vector<std::wstring>& paragraphs,const std::vector<std::wstring>& characters,const std::wstring& sourcePath){
 try{
  Json document=parseBytes(snapshot.originalBytes);Json sets=document.get(L"style_sets");auto name=trimStyle(requestedName);
  if(sets.type!=Json::Array||name.empty()||(paragraphs.empty()&&characters.empty()))return NativeStyleSaveResult::InvalidPatch;
  for(const auto& set:sets.arr)if(styleText(set.get(L"name"))==name)return NativeStyleSaveResult::InvalidPatch;
  Json set;set[L"name"]=Json::str(name);set[L"paragraph_styles"].type=Json::Array;set[L"character_styles"].type=Json::Array;set[L"role_configs"].type=Json::Object;
  bool title=false;
  for(int kind=0;kind<2;++kind){const auto& names=kind?characters:paragraphs;auto& entries=set[kind?L"character_styles":L"paragraph_styles"];std::set<std::wstring> seen;
   for(const auto& raw:names){auto style=trimStyle(raw);if(style.empty()||!seen.insert(style).second)continue;Json entry;entry[L"name"]=Json::str(style);
    auto normalized=normalizedStyleName(style);bool table=normalized.find(normalizedStyleName(L"표내용-"))==0;
    entry[L"table_style"]=Json::flag(table);entry[L"caption_style"]=Json::flag(style.find(L"캡션")!=std::wstring::npos);
    if(!kind&&normalized==normalizedStyleName(L"대제목")&&!sourcePath.empty()){title=true;entry[L"template_file"]=Json::str(sourcePath);}
    entries.arr.push_back(entry);
   }
  }
  if(title)set[L"role_configs"][L"title_number_box"][L"template_file"]=Json::str(sourcePath);
  sets.arr.push_back(set);NativeStyleSettingsPatch setsPatch{{L"style_sets"},dump(sets)},activePatch{{L"active_set"},quote(name)};
  return SaveNativeStyleSettings(snapshot,{setsPatch,activePatch});
 }catch(...){return NativeStyleSaveResult::InvalidPatch;}
}

NativeStyleSaveResult SaveNativeStyleEntry(NativeStyleSettingsSnapshot& snapshot,const std::wstring& setName,bool character,const std::wstring& originalName,const NativeStyleEntryData& input,bool remove){
 try{
  Json root=parseBytes(snapshot.originalBytes);Json sets=root.get(L"style_sets");if(sets.type!=Json::Array)return NativeStyleSaveResult::InvalidPatch;
  Json* set=nullptr;for(auto& candidate:sets.arr)if(styleText(candidate.get(L"name"))==setName){if(set)return NativeStyleSaveResult::InvalidPatch;set=&candidate;}if(!set)return NativeStyleSaveResult::InvalidPatch;
  auto& values=(*set)[character?L"character_styles":L"paragraph_styles"];if(values.type==Json::Null)values.type=Json::Array;if(values.type!=Json::Array)return NativeStyleSaveResult::InvalidPatch;
  size_t selected=values.arr.size();int matches=0;auto name=trimStyle(input.name);
  for(size_t i=0;i<values.arr.size();++i){auto current=values.arr[i].type==Json::Object?styleText(values.arr[i].get(L"name")):styleText(values.arr[i]);if(!originalName.empty()&&current==originalName){selected=i;++matches;}if(!remove&&current==name&&current!=originalName)return NativeStyleSaveResult::InvalidPatch;}
  if(!originalName.empty()&&matches!=1)return NativeStyleSaveResult::InvalidPatch;if(remove&&originalName.empty())return NativeStyleSaveResult::InvalidPatch;
  if(remove)values.arr.erase(values.arr.begin()+selected);else{
   if(name.empty()||input.numberingLevelValue<0)return NativeStyleSaveResult::InvalidPatch;
   auto normalized=extractStyleSet(*set);const auto& existing=character?normalized.characterEntries:normalized.paragraphEntries;
   bool rolesUnchanged=false;for(const auto& old:existing)if(old.name==originalName&&old.roleValues==input.roleValues){rolesUnchanged=true;break;}
   if(!rolesUnchanged)for(const auto& role:input.roleValues){
    if(character?(role!=L"body_bold"&&role!=L"table_bold"):(role!=L"title_number_box"))return NativeStyleSaveResult::InvalidPatch;
    if(character)for(size_t i=0;i<values.arr.size();++i)if(i!=selected){auto other=styleValues(values.arr[i].get(L"roles"));if(std::find(other.begin(),other.end(),role)!=other.end())return NativeStyleSaveResult::InvalidPatch;}
   }
   Json updated;if(selected<values.arr.size()&&values.arr[selected].type==Json::Object)updated=values.arr[selected];
   updated[L"name"]=Json::str(name);updated[L"table_style"]=Json::flag(input.tableStyle);updated[L"caption_style"]=Json::flag(input.captionStyle);
   Json markers;markers.type=Json::Array;for(const auto& item:input.markerValues)markers.arr.push_back(Json::str(item));updated[L"outline_markers"]=markers;
   Json roles;roles.type=Json::Array;for(const auto& item:input.roleValues)roles.arr.push_back(Json::str(item));updated[L"roles"]=roles;
   auto& numbering=updated[L"numbering"];auto group=groupKey(input.numberingGroupKey);if(group.empty()&&input.numberingLevelValue)group=input.tableStyle?L"table":L"body";numbering[L"group"]=Json::str(group);numbering[L"level"].type=Json::Number;numbering[L"level"].value=std::to_wstring(input.numberingLevelValue);numbering[L"restart_after_higher_level"]=Json::flag(input.numberingRestart);
   updated[L"template_file"]=Json::str(input.templateFile);
   if(selected<values.arr.size())values.arr[selected]=updated;else values.arr.push_back(updated);
  }
  return SaveNativeStyleSettings(snapshot,{{{L"style_sets"},dump(sets)},{{L"active_set"},quote(setName)}});
 }catch(...){return NativeStyleSaveResult::InvalidPatch;}
}

NativeStyleSaveResult SaveNativeInlineRule(NativeStyleSettingsSnapshot& snapshot,const std::wstring& setName,const NativeInlineRuleData* original,const NativeInlineRuleData& input,bool remove){
 try{
  Json root=parseBytes(snapshot.originalBytes);Json sets=root.get(L"style_sets");if(sets.type!=Json::Array)return NativeStyleSaveResult::InvalidPatch;
  Json* set=nullptr;for(auto& candidate:sets.arr)if(styleText(candidate.get(L"name"))==setName){if(set)return NativeStyleSaveResult::InvalidPatch;set=&candidate;}if(!set)return NativeStyleSaveResult::InvalidPatch;
  auto normalized=extractStyleSet(*set);Json rules;
  if(!set->obj.count(L"inline_rules")){rules.type=Json::Array;for(const auto& rule:normalized.rules){Parser parser{rule.sourceJson};rules.arr.push_back(parser.parse());}}
  else rules=set->get(L"inline_rules");
  if(rules.type!=Json::Array)return NativeStyleSaveResult::InvalidPatch;
  size_t selected=rules.arr.size();int matches=0;
  if(original)for(size_t i=0;i<rules.arr.size();++i){auto r=extractRule(rules.arr[i]);if(r.name==original->name&&r.typeKey==original->typeKey&&r.role==original->role){selected=i;++matches;}}
  if((original&&matches!=1)||(remove&&!original))return NativeStyleSaveResult::InvalidPatch;
  if(remove)rules.arr.erase(rules.arr.begin()+selected);
  else {
   auto name=trimStyle(input.name),type=trimStyle(input.typeKey),role=trimStyle(input.role),target=trimStyle(input.targetKey);
   if(name.empty()||type.empty()||role.empty()||(target!=L"body"&&target!=L"table"&&target!=L"all"))return NativeStyleSaveResult::InvalidPatch;
   bool roleFound=false;for(const auto& style:normalized.characterEntries)if(std::find(style.roleValues.begin(),style.roleValues.end(),role)!=style.roleValues.end()){roleFound=true;break;}if(!roleFound)return NativeStyleSaveResult::InvalidPatch;
   for(size_t i=0;i<rules.arr.size();++i)if(i!=selected){auto r=extractRule(rules.arr[i]);if(r.name==name&&r.typeKey==type&&r.role==role)return NativeStyleSaveResult::InvalidPatch;}
   Json updated;if(selected<rules.arr.size()&&rules.arr[selected].type==Json::Object)updated=rules.arr[selected];
   updated[L"name"]=Json::str(name);updated[L"type"]=Json::str(type);updated[L"target"]=Json::str(target);updated[L"style_role"]=Json::str(role);
   updated[L"include_wrapper"]=Json::flag(input.includeWrapper);updated[L"remove_markers"]=Json::flag(input.removeMarkers);updated[L"enabled"]=Json::flag(input.enabled);
   if(selected<rules.arr.size())rules.arr[selected]=updated;else rules.arr.push_back(updated);
  }
  (*set)[L"inline_rules"]=rules;return SaveNativeStyleSettings(snapshot,{{{L"style_sets"},dump(sets)},{{L"active_set"},quote(setName)}});
 }catch(...){return NativeStyleSaveResult::InvalidPatch;}
}
std::vector<std::wstring> NativePresetNames(){load();std::vector<std::wstring> r;for(auto& p:library.get(L"presets").obj)r.push_back(p.first);return r;}
bool SelectNativePreset(size_t index){auto n=NativePresetNames();if(index>=n.size())return false;library[L"active"]=Json::str(n[index]);persist();return true;}
bool ManageNativePresets(HWND owner){load();WNDCLASSW wc={};wc.lpfnWndProc=proc;GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,reinterpret_cast<LPCWSTR>(&proc),&wc.hInstance);wc.lpszClassName=L"BUFSNativePresets";wc.hCursor=LoadCursor(NULL,IDC_ARROW);wc.hbrBackground=(HBRUSH)(COLOR_BTNFACE+1);if(!RegisterClassW(&wc))throw std::runtime_error("Could not register preset window class");UI ui;HWND w=CreateWindowExW(WS_EX_DLGMODALFRAME,wc.lpszClassName,L"BUFS 표 설정",WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU, CW_USEDEFAULT,CW_USEDEFAULT,650,550,owner,NULL,wc.hInstance,&ui);if(!w){UnregisterClassW(wc.lpszClassName,wc.hInstance);return false;}EnableWindow(owner,FALSE);ShowWindow(w,SW_SHOW);MSG m;while(IsWindow(w)&&GetMessage(&m,NULL,0,0)>0){if(!IsDialogMessage(w,&m)){TranslateMessage(&m);DispatchMessage(&m);}}EnableWindow(owner,TRUE);SetForegroundWindow(owner);UnregisterClassW(wc.lpszClassName,wc.hInstance);return ui.changed;}

void SetNativeDocumentStyles(const std::vector<std::wstring>& paragraphs,const std::vector<std::wstring>& characters){paragraphStyles=paragraphs;characterStyles=characters;}
