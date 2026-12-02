#include "stdafx.h"
#include "native_presets.h"
#include <map>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <algorithm>
#include <cmath>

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
Json read(const std::wstring& path){std::ifstream f(path,std::ios::binary);if(!f)throw std::runtime_error("Cannot open settings");std::string bytes((std::istreambuf_iterator<char>(f)),{});if(bytes.size()>8*1024*1024)throw std::runtime_error("Settings too large");if(bytes.substr(0,3)=="\xef\xbb\xbf")bytes.erase(0,3);int n=MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,bytes.data(),(int)bytes.size(),NULL,0);if(n<=0)throw std::runtime_error("Invalid settings UTF-8");std::wstring s(n,L' ');MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,bytes.data(),(int)bytes.size(),&s[0],n);Parser p{s};Json j=p.parse();p.ws();if(p.p!=s.size())throw std::runtime_error("Trailing settings data");return j;}
void write(const std::wstring& path,const Json& j){std::wstring s=dump(j);int n=WideCharToMultiByte(CP_UTF8,0,s.data(),(int)s.size(),NULL,0,NULL,NULL);std::string b(n,' ');WideCharToMultiByte(CP_UTF8,0,s.data(),(int)s.size(),&b[0],n,NULL,NULL);auto tmp=path+L".native.tmp";{std::ofstream f(tmp,std::ios::binary|std::ios::trunc);f.write(b.data(),b.size());if(!f)throw std::runtime_error("Settings write failed");}if(!MoveFileExW(tmp.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))throw std::runtime_error("Settings replace failed");}
Json config, library, styleLibrary;bool loaded=false;
void mergeNamed(Json& target,const Json& source,const wchar_t* key){
 const Json& incoming=source.get(key); if(incoming.type!=Json::Array)return;
 if(target.type!=Json::Array){target.type=Json::Array;target.arr.clear();}
 for(const auto& item:incoming.arr){auto name=item.get(L"name").text();if(name.empty())continue;bool found=false;for(auto& old:target.arr)if(old.get(L"name").text()==name){old=item;found=true;break;}if(!found)target.arr.push_back(item);}
}
void load(){if(loaded)return;auto f=folder();
 if(GetFileAttributesW((f+L"\\table-settings.json").c_str())!=INVALID_FILE_ATTRIBUTES)config=read(f+L"\\table-settings.json");
 if(GetFileAttributesW((f+L"\\table-presets.json").c_str())!=INVALID_FILE_ATTRIBUTES){library=read(f+L"\\table-presets.json");if(library.get(L"presets").obj.empty())throw std::runtime_error("No table presets");}
 else{library[L"active"]=Json::str(L"기본");library[L"presets"][L"기본"][L"settings"]=config;library[L"presets"][L"기본"][L"apply_content_style"]=Json::flag(true);}
 auto active=library.get(L"active").text();if(!library.get(L"presets").obj.count(active))throw std::runtime_error("Invalid active preset");
 const auto stylePath=f+L"\\table-style-library.json";
 if(GetFileAttributesW(stylePath.c_str())!=INVALID_FILE_ATTRIBUTES) styleLibrary=read(stylePath);
 else {
  const auto& settings=library.get(L"presets").get(active).get(L"settings");
  styleLibrary[L"palette"]=settings.get(L"palette").type==Json::Array?settings.get(L"palette"):config.get(L"palette");
  styleLibrary[L"line_presets"]=settings.get(L"line_presets").type==Json::Object?settings.get(L"line_presets"):config.get(L"line_presets");
 }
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
std::vector<std::wstring> NativePresetNames(){load();std::vector<std::wstring> r;for(auto& p:library.get(L"presets").obj)r.push_back(p.first);return r;}
bool SelectNativePreset(size_t index){auto n=NativePresetNames();if(index>=n.size())return false;library[L"active"]=Json::str(n[index]);persist();return true;}
bool ManageNativePresets(HWND owner){load();WNDCLASSW wc={};wc.lpfnWndProc=proc;GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,reinterpret_cast<LPCWSTR>(&proc),&wc.hInstance);wc.lpszClassName=L"BUFSNativePresets";wc.hCursor=LoadCursor(NULL,IDC_ARROW);wc.hbrBackground=(HBRUSH)(COLOR_BTNFACE+1);if(!RegisterClassW(&wc))throw std::runtime_error("Could not register preset window class");UI ui;HWND w=CreateWindowExW(WS_EX_DLGMODALFRAME,wc.lpszClassName,L"BUFS 표 프리셋 관리",WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU, CW_USEDEFAULT,CW_USEDEFAULT,650,550,owner,NULL,wc.hInstance,&ui);if(!w){UnregisterClassW(wc.lpszClassName,wc.hInstance);return false;}EnableWindow(owner,FALSE);ShowWindow(w,SW_SHOW);MSG m;while(IsWindow(w)&&GetMessage(&m,NULL,0,0)>0){if(!IsDialogMessage(w,&m)){TranslateMessage(&m);DispatchMessage(&m);}}EnableWindow(owner,TRUE);SetForegroundWindow(owner);UnregisterClassW(wc.lpszClassName,wc.hInstance);return ui.changed;}

void SetNativeDocumentStyles(const std::vector<std::wstring>& paragraphs,const std::vector<std::wstring>& characters){paragraphStyles=paragraphs;characterStyles=characters;}
