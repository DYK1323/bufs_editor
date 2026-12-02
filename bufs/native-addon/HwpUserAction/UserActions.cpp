#include "stdafx.h"
#include "document_style_match.h"

#include "native_presets.h"

#include "native_tables.h"
#include "native_caption_parser.h"
#include "../Objects/HwpObjects/CDHwpAction.h"


#include <vector>
#include <tuple>
#include <stdexcept>
#include <regex>
#include <algorithm>
#include <atlbase.h>
#include <msxml6.h>
#include <commctrl.h>
#include <commdlg.h>
#pragma comment(lib,"comdlg32.lib")
#pragma comment(lib,"comctl32.lib")

BOOL OnInitialLoad(CHwpObject&) { NativePresetNames(); InitializeNativeStyleSets(); if(!InitializeNativeTitleBoxTemplate()) MessageBoxW(nullptr,L"기본 대제목 번호박스 양식을 사용자 설정 폴더에 만들지 못했습니다.",L"BUFS 추가기능",MB_OK|MB_ICONWARNING); return TRUE; }

BOOL OnLoad(CHwpObject& hwp) {

 CXHwpWindows windows; CXHwpWindow window; CXHwpToolbarLayout layout;

 windows.AttachDispatch(hwp.get_XHwpWindows(),TRUE);

 window.AttachDispatch(windows.get_Active_XHwpWindow(),TRUE);

 layout.AttachDispatch(window.get_XHwpToolbarLayout(),TRUE);

 CStringW layoutPath; layoutPath.Format(L"%s\\%lu", _T(USERACTION_SERIALIZE_PATH), GetCurrentProcessId());
 layout.ChangeSerializePath(layoutPath);

 if(!layout.IsNewSerializePath()) return TRUE;

 CXHncToolBoxToolbar toolbox; toolbox.AttachDispatch(layout.GetToolBoxToolBar());

 CXHncToolBoxTab tab; tab.AttachDispatch(toolbox.InsertToolBoxTab(-1,_T(USERTOOLBOXTAB_UID),L"BUFS"));

 CXHncToolBox box; box.AttachDispatch(tab.InsertToolBox(-1,_T(USERTOOLBOX_UID),L"표 작업"));

 CXHncToolBoxLayout boxLayout; boxLayout.AttachDispatch(box.GetLayout(0));

 CXHncToolBoxGroup group; group.AttachDispatch(boxLayout.InsertGroup(-1,_T(USERTOOLBOXGROUP_UID),HFTBDT_GROUP_LARGEICON,1,4));

 const wchar_t* labels[]={L"표 설정",L"표 자동화",L"Markdown → 표"};

 const wchar_t* ids[]={_T(BUFS_SETTINGS),_T(BUFS_AUTO),_T(BUFS_MARKDOWN)};

 for(int i=0;i<3;++i){LPDISPATCH b=toolbox.CreateToolBoxItemButtonEx(labels[i],ids[i],STDTB_BTN,3);if(b){group.InsertItem(-1,b);b->Release();}}
 LPDISPATCH applyCaptionButton=toolbox.CreateToolBoxItemButtonEx(L"캡션 원클릭",_T(BUFS_CAPTION_APPLY),STDTB_BTN,3);
 if(applyCaptionButton){group.InsertItem(-1,applyCaptionButton);applyCaptionButton->Release();}
 CXHncToolBoxGroup numberGroup;numberGroup.AttachDispatch(boxLayout.InsertGroup(-1,_T(USERNUMBERGROUP_UID),HFTBDT_GROUP_ROW_COL,2,1));
 LPDISPATCH tableNumber=toolbox.CreateToolBoxItemButtonEx(L"표 번호",_T(BUFS_CAPTION_CHECK),STDTB_BTN,3);
 if(tableNumber){numberGroup.InsertItem(-1,tableNumber);tableNumber->Release();}
 LPDISPATCH figureNumber=toolbox.CreateToolBoxItemButtonEx(L"그림 번호",_T(BUFS_FIGURE_NUMBER),STDTB_BTN,3);
 if(figureNumber){numberGroup.InsertItem(-1,figureNumber);figureNumber->Release();}

 CXHncToolBox styleBox; styleBox.AttachDispatch(tab.InsertToolBox(-1,_T(USERSTYLEBOX_UID),L"스타일"));
 CXHncToolBoxLayout styleLayout; styleLayout.AttachDispatch(styleBox.GetLayout(0));
 CXHncToolBoxGroup styleGroup; styleGroup.AttachDispatch(styleLayout.InsertGroup(-1,_T(USERSTYLEGROUP_UID),HFTBDT_GROUP_LARGEICON,1,2));
 LPDISPATCH styleButton=toolbox.CreateToolBoxItemButtonEx(L"스타일 관리",_T(BUFS_STYLE_COMPARE),STDTB_BTN,3);
 if(styleButton){styleGroup.InsertItem(-1,styleButton);styleButton->Release();}
 LPDISPATCH batchButton=toolbox.CreateToolBoxItemButtonEx(L"일괄처리",_T(BUFS_BATCH_OUTLINE),STDTB_BTN,3);
 if(batchButton){styleGroup.InsertItem(-1,batchButton);batchButton->Release();}

 return TRUE;

}

BOOL OnUserAction1(CHwpObject&){return TRUE;}

BOOL OnPRESET(CHwpObject&){return TRUE;}

BOOL OnSETTINGS(CHwpObject& hwp){
 std::vector<std::wstring> paragraphs, characters;
 COleVariant doc(hwp.GetTextFile(L"HWPML2X",L""));
 if(doc.vt==VT_BSTR && doc.bstrVal){
  std::wstring xml(doc.bstrVal);
  std::wregex tag(L"<STYLE\\s[^>]*>",std::regex::icase), attr(L"([A-Za-z]+)=\"([^\"]*)\"");
  for(std::wsregex_iterator i(xml.begin(),xml.end(),tag),end;i!=end;++i){
   std::wstring element=i->str(),name,type;
   for(std::wsregex_iterator a(element.begin(),element.end(),attr);a!=end;++a){
    if((*a)[1].str()==L"Name")name=(*a)[2].str();
    if((*a)[1].str()==L"Type")type=(*a)[2].str();
   }
   if(!name.empty()){if(type==L"Char")characters.push_back(name);else if(type==L"Para")paragraphs.push_back(name);}
  }
 }
 SetNativeDocumentStyles(paragraphs,characters);
 ManageNativePresets(GetForegroundWindow());return TRUE;
}

BOOL OnAUTO(CHwpObject& hwp){return ApplyNativeTable(hwp,ActiveNativePreset());}

BOOL OnMARKDOWN(CHwpObject& hwp){return ConvertNativeMarkdown(hwp,ActiveNativePreset());}

namespace {
struct StyleComparison {
 std::vector<NativeStyleSetData> sets;
 std::wstring activeName;
 std::vector<std::wstring> paragraphs, characters;
 bool documentAvailable=false;
 CHwpObject* hwp=nullptr;
 HWND setsList=nullptr, tabs=nullptr, table=nullptr, setName=nullptr;
 NativeStyleSettingsSnapshot snapshot;
};

bool parseDocumentStyles(BSTR document, StyleComparison& data){
 if(!document)return false;
 CComPtr<IXMLDOMDocument> xml;
 if(FAILED(xml.CoCreateInstance(__uuidof(DOMDocument60))))return false;
 xml->put_async(VARIANT_FALSE);
 xml->put_resolveExternals(VARIANT_FALSE);
 xml->put_validateOnParse(VARIANT_FALSE);
 VARIANT_BOOL loaded=VARIANT_FALSE;
 if(FAILED(xml->loadXML(document,&loaded))||loaded!=VARIANT_TRUE)return false;
 CComPtr<IXMLDOMNodeList> styles;
 if(FAILED(xml->getElementsByTagName(CComBSTR(L"STYLE"),&styles))||!styles)return false;
 long count=0;styles->get_length(&count);
 for(long i=0;i<count;++i){
  CComPtr<IXMLDOMNode> node;styles->get_item(i,&node);
  CComQIPtr<IXMLDOMElement> element(node);if(!element)continue;
  CComVariant name,type;
  if(FAILED(element->getAttribute(CComBSTR(L"Name"),&name))||FAILED(element->getAttribute(CComBSTR(L"Type"),&type)))continue;
  if(name.vt!=VT_BSTR||!name.bstrVal||type.vt!=VT_BSTR||!type.bstrVal)continue;
  if(wcscmp(type.bstrVal,L"Para")==0)data.paragraphs.emplace_back(name.bstrVal,SysStringLen(name.bstrVal));
  else if(wcscmp(type.bstrVal,L"Char")==0)data.characters.emplace_back(name.bstrVal,SysStringLen(name.bstrVal));
 }
 if(!data.paragraphs.empty()||!data.characters.empty())return true;
 CComPtr<IXMLDOMNodeList> containers;
 if(FAILED(xml->getElementsByTagName(CComBSTR(L"STYLES"),&containers))||!containers)return false;
 long containerCount=0;return SUCCEEDED(containers->get_length(&containerCount))&&containerCount>0;
}

bool readDocumentStyles(CHwpObject& hwp, StyleComparison& data){
 data.paragraphs.clear();data.characters.clear();
 try {COleVariant document(hwp.GetTextFile(L"HWPML2X",L""));return document.vt==VT_BSTR&&parseDocumentStyles(document.bstrVal,data);}
 catch(CException* error){error->Delete();return false;}catch(...){return false;}
}

bool readHwpxHeader(const std::wstring& path,std::wstring& xmlText){
 wchar_t system[MAX_PATH];if(!GetSystemDirectoryW(system,MAX_PATH))return false;
 std::wstring executable=std::wstring(system)+L"\\tar.exe";
 std::wstring command=L"\""+executable+L"\" -xOf \""+path+L"\" Contents/header.xml";
 SECURITY_ATTRIBUTES security={sizeof(security),nullptr,TRUE};HANDLE readPipe=nullptr,writePipe=nullptr;
 if(!CreatePipe(&readPipe,&writePipe,&security,0))return false;
 SetHandleInformation(readPipe,HANDLE_FLAG_INHERIT,0);
 HANDLE nullFile=CreateFileW(L"NUL",GENERIC_WRITE,FILE_SHARE_READ|FILE_SHARE_WRITE,&security,OPEN_EXISTING,0,nullptr);
 STARTUPINFOW startup={sizeof(startup)};startup.dwFlags=STARTF_USESTDHANDLES;startup.hStdOutput=writePipe;startup.hStdError=nullFile;startup.hStdInput=GetStdHandle(STD_INPUT_HANDLE);
 PROCESS_INFORMATION process={};std::vector<wchar_t> mutableCommand(command.begin(),command.end());mutableCommand.push_back(0);
 bool started=nullFile!=INVALID_HANDLE_VALUE&&CreateProcessW(executable.c_str(),mutableCommand.data(),nullptr,nullptr,TRUE,CREATE_NO_WINDOW,nullptr,nullptr,&startup,&process);
 CloseHandle(writePipe);if(nullFile!=INVALID_HANDLE_VALUE)CloseHandle(nullFile);if(!started){CloseHandle(readPipe);return false;}
 std::string bytes;bool valid=true,finished=false;ULONGLONG deadline=GetTickCount64()+15000;
 while(valid){DWORD available=0;if(!PeekNamedPipe(readPipe,nullptr,0,nullptr,&available,nullptr)){valid=false;break;}
  if(available){char buffer[4096];DWORD got=0;if(!ReadFile(readPipe,buffer,(std::min)(available,(DWORD)sizeof(buffer)),&got,nullptr)){valid=false;break;}bytes.append(buffer,got);if(bytes.size()>8*1024*1024){valid=false;break;}continue;}
  if(WaitForSingleObject(process.hProcess,10)==WAIT_OBJECT_0){finished=true;break;}
  if(GetTickCount64()>deadline){valid=false;break;}
 }
 if(!finished)TerminateProcess(process.hProcess,1);WaitForSingleObject(process.hProcess,1000);DWORD exitCode=1;GetExitCodeProcess(process.hProcess,&exitCode);
 CloseHandle(process.hThread);CloseHandle(process.hProcess);CloseHandle(readPipe);
 if(!valid||exitCode!=0||bytes.empty())return false;
 int size=MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,bytes.data(),(int)bytes.size(),nullptr,0);if(size<=0)return false;
 xmlText.resize(size);return MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,bytes.data(),(int)bytes.size(),&xmlText[0],size)==size;
}
bool readHwpxStyles(const std::wstring& path,std::vector<std::wstring>& paragraphs,std::vector<std::wstring>& characters){
 std::wstring header;if(!readHwpxHeader(path,header))return false;
 CComPtr<IXMLDOMDocument> xml;if(FAILED(xml.CoCreateInstance(__uuidof(DOMDocument60))))return false;
 xml->put_async(VARIANT_FALSE);xml->put_resolveExternals(VARIANT_FALSE);xml->put_validateOnParse(VARIANT_FALSE);
 VARIANT_BOOL loaded=VARIANT_FALSE;if(FAILED(xml->loadXML(CComBSTR(header.c_str()),&loaded))||loaded!=VARIANT_TRUE)return false;
 CComPtr<IXMLDOMNodeList> styles;if(FAILED(xml->getElementsByTagName(CComBSTR(L"hh:style"),&styles))||!styles)return false;
 long count=0;styles->get_length(&count);
 for(long i=0;i<count;++i){CComPtr<IXMLDOMNode> node;styles->get_item(i,&node);CComQIPtr<IXMLDOMElement> element(node);if(!element)continue;
  CComVariant id,name,type;if(FAILED(element->getAttribute(CComBSTR(L"id"),&id))||FAILED(element->getAttribute(CComBSTR(L"name"),&name))||FAILED(element->getAttribute(CComBSTR(L"type"),&type)))continue;
  if(id.vt!=VT_BSTR||name.vt!=VT_BSTR||!name.bstrVal||!SysStringLen(name.bstrVal)||type.vt!=VT_BSTR||!type.bstrVal)continue;
  if(wcscmp(type.bstrVal,L"PARA")==0)paragraphs.emplace_back(name.bstrVal,SysStringLen(name.bstrVal));else if(wcscmp(type.bstrVal,L"CHAR")==0)characters.emplace_back(name.bstrVal,SysStringLen(name.bstrVal));
 }
 return !paragraphs.empty()||!characters.empty();
}
HWND comparisonControl(HWND parent,const wchar_t* type,const wchar_t* text,DWORD style,int x,int y,int width,int height,int id=0){
 DWORD edge=(wcscmp(type,L"LISTBOX")==0||wcscmp(type,WC_LISTVIEWW)==0)?WS_EX_CLIENTEDGE:0;
 HWND control=CreateWindowExW(edge,type,text,WS_CHILD|WS_VISIBLE|style,x,y,width,height,parent,(HMENU)(INT_PTR)id,GetModuleHandleW(nullptr),nullptr);
 SendMessageW(control,WM_SETFONT,(WPARAM)GetStockObject(DEFAULT_GUI_FONT),TRUE);
 return control;
}

void addColumn(HWND table,int index,const wchar_t* label,int width){
 LVCOLUMNW column={};column.mask=LVCF_TEXT|LVCF_WIDTH|LVCF_SUBITEM;column.pszText=const_cast<wchar_t*>(label);column.cx=width;column.iSubItem=index;
 ListView_InsertColumn(table,index,&column);
}
void addRow(HWND table,const std::vector<std::wstring>& cells){
 LVITEMW item={};item.mask=LVIF_TEXT;item.iItem=ListView_GetItemCount(table);item.pszText=const_cast<wchar_t*>(cells[0].c_str());
 int row=ListView_InsertItem(table,&item);
 for(size_t i=1;i<cells.size();++i)ListView_SetItemText(table,row,(int)i,const_cast<wchar_t*>(cells[i].c_str()));
}
void refreshStyleTable(StyleComparison& data){
 ListView_DeleteAllItems(data.table);
 while(Header_GetItemCount(ListView_GetHeader(data.table))>0)ListView_DeleteColumn(data.table,0);
 int selected=(int)SendMessageW(data.setsList,LB_GETCURSEL,0,0);
 if(selected<0||selected>=(int)data.sets.size())return;
 const auto& set=data.sets[selected];
 if(TabCtrl_GetCurSel(data.tabs)==1){
  const wchar_t* labels[]={L"규칙 이름",L"찾을 형식",L"대상",L"글자 역할",L"옵션"};
  int widths[]={180,250,90,120,180};
  for(int i=0;i<5;++i)addColumn(data.table,i,labels[i],widths[i]);
  for(const auto& rule:set.rules)addRow(data.table,{rule.name,rule.type,rule.target,rule.role,rule.options});
  return;
 }
 const wchar_t* labels[]={L"스타일 이름",L"구분",L"표",L"캡션",L"식별자",L"역할",L"번호그룹",L"수준",L"새번호",L"문서에 없음"};
 int widths[]={180,50,35,45,125,110,85,45,55,110};
 for(int i=0;i<10;++i)addColumn(data.table,i,labels[i],widths[i]);
 for(int kind=0;kind<2;++kind){
  const auto& entries=kind?set.characterEntries:set.paragraphEntries;
  const auto& document=kind?data.characters:data.paragraphs;
  const auto& other=kind?data.paragraphs:data.characters;
  for(const auto& entry:entries){
   auto match=MatchDocumentStyle(entry.name,document,other,data.documentAvailable);
   std::wstring missing;
   switch(match){case DocumentStyleMatch::Exact:break;case DocumentStyleMatch::Normalized:missing=L"이름 정규화 일치";break;case DocumentStyleMatch::Missing:missing=L"✓";break;case DocumentStyleMatch::WrongType:missing=L"유형 다름";break;case DocumentStyleMatch::Ambiguous:missing=L"후보 중복";break;case DocumentStyleMatch::Unavailable:missing=L"확인 불가";break;}
   addRow(data.table,{entry.name,kind?L"글자":L"문단",entry.tableStyle?L"✓":L"",entry.captionStyle?L"✓":L"",entry.markers,entry.roles,entry.numberingGroup,entry.numberingLevel,entry.numberingRestart?L"✓":L"",missing});
  }
 }
}

void refreshSetSelection(StyleComparison& data,const std::wstring& desired){
 SendMessageW(data.setsList,LB_RESETCONTENT,0,0);int selected=0;
 for(size_t i=0;i<data.sets.size();++i){SendMessageW(data.setsList,LB_ADDSTRING,0,(LPARAM)data.sets[i].name.c_str());if(data.sets[i].name==desired)selected=(int)i;}
 SendMessageW(data.setsList,LB_SETCURSEL,selected,0);
 if(!data.sets.empty())SetWindowTextW(data.setName,data.sets[selected].name.c_str());refreshStyleTable(data);
}
void changeStyleSet(HWND window,StyleComparison& data,NativeStyleSetOperation operation){
 int index=(int)SendMessageW(data.setsList,LB_GETCURSEL,0,0);if(index<0||index>=(int)data.sets.size())return;
 std::wstring oldName=data.sets[index].name,name;
 if(operation==NativeStyleSetOperation::Add){name=L"새 세트";for(int n=2;;++n){bool exists=false;for(const auto& set:data.sets)if(set.name==name){exists=true;break;}if(!exists)break;name=L"새 세트 "+std::to_wstring(n);}}
 else if(operation==NativeStyleSetOperation::Rename){int length=GetWindowTextLengthW(data.setName);std::vector<wchar_t> buffer(length+1);GetWindowTextW(data.setName,buffer.data(),(int)buffer.size());name=buffer.data();}
 else {if(data.sets.size()<=1){MessageBoxW(window,L"스타일 세트는 최소 1개가 필요합니다.",L"삭제 불가",MB_OK|MB_ICONWARNING);return;}if(MessageBoxW(window,(L"'"+oldName+L"' 세트를 삭제하시겠습니까?").c_str(),L"세트 삭제",MB_YESNO|MB_ICONQUESTION)!=IDYES)return;}
 auto result=ChangeNativeStyleSet(data.snapshot,operation,oldName,name);
 if(result==NativeStyleSaveResult::Conflict){
  if(MessageBoxW(window,L"다른 프로그램에서 설정을 변경했습니다. 설정을 다시 읽으시겠습니까?",L"설정 변경 확인",MB_YESNO|MB_ICONWARNING)==IDYES){
   try{data.snapshot=ReadNativeStyleSettingsSnapshot();data.sets=LoadNativeStyleSets();data.activeName=LoadNativeStyleSet().name;refreshSetSelection(data,data.activeName);}catch(...){MessageBoxW(window,L"설정을 다시 읽지 못했습니다.",L"오류",MB_OK|MB_ICONERROR);}
  }return;
 }
 if(result==NativeStyleSaveResult::InvalidPatch){MessageBoxW(window,L"이름이 비어 있거나 중복되었는지 확인해 주세요. 같은 이름의 세트가 여러 개면 변경할 수 없습니다.",L"세트 변경 불가",MB_OK|MB_ICONWARNING);return;}
 if(result!=NativeStyleSaveResult::Saved){MessageBoxW(window,L"설정을 저장하지 못했습니다. 다시 시도해 주세요.",L"저장 실패",MB_OK|MB_ICONERROR);return;}
 try{data.sets=LoadNativeStyleSets();data.activeName=LoadNativeStyleSet().name;refreshSetSelection(data,data.activeName);}catch(...){MessageBoxW(window,L"저장 후 설정을 다시 읽지 못했습니다. 창을 닫고 다시 열어 주세요.",L"오류",MB_OK|MB_ICONERROR);}
}
void saveImportedStyles(HWND window,StyleComparison& data,const std::vector<std::wstring>& paragraphs,const std::vector<std::wstring>& characters,const std::wstring& base,const std::wstring& path){
 std::wstring name=base;
 for(int n=2;;++n){bool exists=false;for(const auto& set:data.sets)if(set.name==name){exists=true;break;}if(!exists)break;name=base+L" "+std::to_wstring(n);}
 auto result=ImportNativeStyleSet(data.snapshot,name,paragraphs,characters,path);
 if(result==NativeStyleSaveResult::Conflict){
  if(MessageBoxW(window,L"다른 프로그램에서 설정을 변경했습니다. 설정을 다시 읽으시겠습니까?",L"설정 변경 확인",MB_YESNO|MB_ICONWARNING)==IDYES){try{data.snapshot=ReadNativeStyleSettingsSnapshot();data.sets=LoadNativeStyleSets();data.activeName=LoadNativeStyleSet().name;refreshSetSelection(data,data.activeName);}catch(...){MessageBoxW(window,L"설정을 다시 읽지 못했습니다.",L"오류",MB_OK|MB_ICONERROR);}}return;
 }
 if(result!=NativeStyleSaveResult::Saved){MessageBoxW(window,L"스타일 세트를 저장하지 못했습니다. 다시 시도해 주세요.",L"가져오기 실패",MB_OK|MB_ICONERROR);return;}
 try{data.sets=LoadNativeStyleSets();data.activeName=LoadNativeStyleSet().name;refreshSetSelection(data,data.activeName);}catch(...){MessageBoxW(window,L"저장 후 설정을 다시 읽지 못했습니다. 창을 닫고 다시 열어 주세요.",L"오류",MB_OK|MB_ICONERROR);}
}
void importCurrentDocument(HWND window,StyleComparison& data){
 data.documentAvailable=readDocumentStyles(*data.hwp,data);refreshStyleTable(data);
 if(!data.documentAvailable||(data.paragraphs.empty()&&data.characters.empty())){MessageBoxW(window,L"현재 문서에서 스타일을 읽지 못했습니다.",L"가져오기 실패",MB_OK|MB_ICONWARNING);return;}
 saveImportedStyles(window,data,data.paragraphs,data.characters,L"현재 문서",L"");
}
void importHwpxFile(HWND window,StyleComparison& data){
 wchar_t file[32768]={};OPENFILENAMEW dialog={sizeof(dialog)};dialog.hwndOwner=window;dialog.lpstrFilter=L"HWPX 문서 (*.hwpx)\0*.hwpx\0\0";dialog.lpstrFile=file;dialog.nMaxFile=32768;dialog.Flags=OFN_FILEMUSTEXIST|OFN_PATHMUSTEXIST|OFN_NOCHANGEDIR;dialog.lpstrTitle=L"스타일을 가져올 HWPX 파일 선택";
 if(!GetOpenFileNameW(&dialog))return;
 std::vector<std::wstring> paragraphs,characters;if(!readHwpxStyles(file,paragraphs,characters)){MessageBoxW(window,L"HWPX 파일에서 스타일을 읽지 못했습니다.",L"가져오기 실패",MB_OK|MB_ICONWARNING);return;}
 std::wstring path=file;auto slash=path.find_last_of(L"\\/");std::wstring base=path.substr(slash==std::wstring::npos?0:slash+1);auto dot=base.find_last_of(L'.');if(dot!=std::wstring::npos)base.resize(dot);if(base.empty())base=L"가져온 스타일";
 saveImportedStyles(window,data,paragraphs,characters,base,path);
}
struct StyleEntryEditor {
 StyleComparison* comparison=nullptr;std::wstring setName,originalName,initialRole;bool character=false,adding=false,changed=false,roleChanged=false;
 NativeStyleEntryData entry;HWND name=nullptr,kind=nullptr,table=nullptr,caption=nullptr,markers=nullptr,roles=nullptr,group=nullptr,level=nullptr,restart=nullptr,templateFile=nullptr,templateBrowse=nullptr;
};
std::wstring controlText(HWND control){int length=GetWindowTextLengthW(control);std::vector<wchar_t> buffer(length+1);GetWindowTextW(control,buffer.data(),(int)buffer.size());return buffer.data();}
std::vector<std::wstring> commaValues(const std::wstring& text){std::vector<std::wstring> result;size_t start=0;while(start<=text.size()){size_t end=text.find(L',',start);auto item=text.substr(start,end==std::wstring::npos?end:end-start);size_t a=item.find_first_not_of(L" \t\r\n"),b=item.find_last_not_of(L" \t\r\n");if(a!=std::wstring::npos){item=item.substr(a,b-a+1);if(std::find(result.begin(),result.end(),item)==result.end())result.push_back(item);}if(end==std::wstring::npos)break;start=end+1;}return result;}
void selectComboText(HWND combo,const std::wstring& value){
 LRESULT index=SendMessageW(combo,CB_FINDSTRINGEXACT,(WPARAM)-1,(LPARAM)value.c_str());
 if(index==CB_ERR)index=SendMessageW(combo,CB_ADDSTRING,0,(LPARAM)value.c_str());SendMessageW(combo,CB_SETCURSEL,index,0);
}
void updateStyleTemplateControls(StyleEntryEditor& editor){
 bool enabled=SendMessageW(editor.kind,CB_GETCURSEL,0,0)==0&&controlText(editor.roles)==L"title_number_box";
 EnableWindow(editor.templateFile,enabled);EnableWindow(editor.templateBrowse,enabled);
}
void populateStyleRoles(StyleEntryEditor& editor,const std::wstring& value){
 SendMessageW(editor.roles,CB_RESETCONTENT,0,0);SendMessageW(editor.roles,CB_ADDSTRING,0,(LPARAM)L"(없음)");
 if(SendMessageW(editor.kind,CB_GETCURSEL,0,0)==1){SendMessageW(editor.roles,CB_ADDSTRING,0,(LPARAM)L"body_bold");SendMessageW(editor.roles,CB_ADDSTRING,0,(LPARAM)L"table_bold");}
 else SendMessageW(editor.roles,CB_ADDSTRING,0,(LPARAM)L"title_number_box");
 selectComboText(editor.roles,value.empty()?L"(없음)":value);updateStyleTemplateControls(editor);
}
LRESULT CALLBACK styleEntryProc(HWND window,UINT message,WPARAM wparam,LPARAM lparam){
 auto editor=reinterpret_cast<StyleEntryEditor*>(GetWindowLongPtrW(window,GWLP_USERDATA));
 if(message==WM_CREATE){editor=static_cast<StyleEntryEditor*>(reinterpret_cast<CREATESTRUCTW*>(lparam)->lpCreateParams);SetWindowLongPtrW(window,GWLP_USERDATA,(LONG_PTR)editor);
  auto label=[&](const wchar_t* text,int y){comparisonControl(window,L"STATIC",text,0,14,y,110,22);};
  auto edit=[&](const std::wstring& value,int y){return comparisonControl(window,L"EDIT",value.c_str(),WS_BORDER|WS_TABSTOP|ES_AUTOHSCROLL,125,y,330,23);};
  label(L"스타일 이름",15);editor->name=edit(editor->entry.name,12);
  label(L"구분",45);editor->kind=comparisonControl(window,L"COMBOBOX",L"",CBS_DROPDOWNLIST|WS_TABSTOP,125,42,150,200,201);SendMessageW(editor->kind,CB_ADDSTRING,0,(LPARAM)L"문단");SendMessageW(editor->kind,CB_ADDSTRING,0,(LPARAM)L"글자");SendMessageW(editor->kind,CB_SETCURSEL,editor->character?1:0,0);if(!editor->adding)EnableWindow(editor->kind,FALSE);
  editor->table=comparisonControl(window,L"BUTTON",L"표 스타일",BS_AUTOCHECKBOX|WS_TABSTOP,125,73,110,22);editor->caption=comparisonControl(window,L"BUTTON",L"캡션 스타일",BS_AUTOCHECKBOX|WS_TABSTOP,245,73,120,22);
  SendMessageW(editor->table,BM_SETCHECK,editor->entry.tableStyle?BST_CHECKED:BST_UNCHECKED,0);SendMessageW(editor->caption,BM_SETCHECK,editor->entry.captionStyle?BST_CHECKED:BST_UNCHECKED,0);
  label(L"식별자 (쉼표)",105);editor->markers=edit(editor->entry.markers,102);
  label(L"역할",135);editor->roles=comparisonControl(window,L"COMBOBOX",L"",CBS_DROPDOWNLIST|WS_TABSTOP|WS_VSCROLL,125,132,230,180,202);
  label(L"번호 그룹",165);editor->group=comparisonControl(window,L"COMBOBOX",L"",CBS_DROPDOWNLIST|WS_TABSTOP|WS_VSCROLL,125,162,180,220);
  const wchar_t* groups[]={L"",L"본문",L"표",L"주석",L"증빙",L"별첨",L"기타1",L"기타2"};for(const auto* value:groups)SendMessageW(editor->group,CB_ADDSTRING,0,(LPARAM)value);
  selectComboText(editor->group,editor->entry.numberingGroup);label(L"번호 수준",195);editor->level=edit(editor->entry.numberingLevel,192);
  editor->restart=comparisonControl(window,L"BUTTON",L"상위 수준 뒤 새 번호",BS_AUTOCHECKBOX|WS_TABSTOP,125,222,220,22);SendMessageW(editor->restart,BM_SETCHECK,editor->entry.numberingRestart?BST_CHECKED:BST_UNCHECKED,0);
  label(L"번호박스 템플릿",255);editor->templateFile=comparisonControl(window,L"EDIT",editor->entry.templateFile.c_str(),WS_BORDER|WS_TABSTOP|ES_AUTOHSCROLL,125,252,240,23);
  editor->templateBrowse=comparisonControl(window,L"BUTTON",L"찾아보기",WS_TABSTOP,370,250,85,26,203);
  editor->initialRole=editor->entry.roleValues.empty()?L"":editor->entry.roleValues[0];populateStyleRoles(*editor,editor->initialRole);
  comparisonControl(window,L"BUTTON",L"저장",BS_DEFPUSHBUTTON|WS_TABSTOP,265,292,90,30,IDOK);comparisonControl(window,L"BUTTON",L"취소",WS_TABSTOP,365,292,90,30,IDCANCEL);return 0;
 }
 if(editor&&message==WM_COMMAND&&LOWORD(wparam)==201&&HIWORD(wparam)==CBN_SELCHANGE){editor->roleChanged=true;populateStyleRoles(*editor,L"");return 0;}
 if(editor&&message==WM_COMMAND&&LOWORD(wparam)==202&&HIWORD(wparam)==CBN_SELCHANGE){editor->roleChanged=true;updateStyleTemplateControls(*editor);return 0;}
 if(editor&&message==WM_COMMAND&&LOWORD(wparam)==203&&HIWORD(wparam)==BN_CLICKED){
  wchar_t path[32768]={};OPENFILENAMEW dialog={sizeof(dialog)};dialog.hwndOwner=window;dialog.lpstrFilter=L"한글 문서 (*.hwpx;*.hwp)\0*.hwpx;*.hwp\0HWPX (*.hwpx)\0*.hwpx\0HWP (*.hwp)\0*.hwp\0\0";dialog.lpstrFile=path;dialog.nMaxFile=32768;dialog.Flags=OFN_FILEMUSTEXIST|OFN_PATHMUSTEXIST|OFN_NOCHANGEDIR;dialog.lpstrTitle=L"번호박스 템플릿 선택";if(GetOpenFileNameW(&dialog))SetWindowTextW(editor->templateFile,path);return 0;
 }
 if(editor&&message==WM_COMMAND&&LOWORD(wparam)==IDOK){
  auto entry=editor->entry;entry.name=controlText(editor->name);entry.tableStyle=SendMessageW(editor->table,BM_GETCHECK,0,0)==BST_CHECKED;entry.captionStyle=SendMessageW(editor->caption,BM_GETCHECK,0,0)==BST_CHECKED;entry.markerValues=commaValues(controlText(editor->markers));if(editor->roleChanged){entry.roleValues.clear();auto role=controlText(editor->roles);if(role!=L"(없음)"&&!role.empty())entry.roleValues.push_back(role);}entry.numberingGroupKey=controlText(editor->group);entry.templateFile=controlText(editor->templateFile);entry.numberingRestart=SendMessageW(editor->restart,BM_GETCHECK,0,0)==BST_CHECKED;
  auto level=controlText(editor->level);entry.numberingLevelValue=0;try{if(!level.empty()){size_t end=0;entry.numberingLevelValue=std::stoi(level,&end);if(end!=level.size()||entry.numberingLevelValue<0)throw 1;}}catch(...){MessageBoxW(window,L"번호 수준은 0 이상의 정수여야 합니다.",L"입력 확인",MB_OK|MB_ICONWARNING);return 0;}
  bool character=SendMessageW(editor->kind,CB_GETCURSEL,0,0)==1;auto result=SaveNativeStyleEntry(editor->comparison->snapshot,editor->setName,character,editor->originalName,entry,false);
  if(result==NativeStyleSaveResult::Conflict){MessageBoxW(window,L"다른 프로그램에서 설정이 변경되었습니다. 편집을 취소하고 스타일 관리 창을 다시 열어 주세요.",L"설정 변경",MB_OK|MB_ICONWARNING);return 0;}
  if(result!=NativeStyleSaveResult::Saved){MessageBoxW(window,L"스타일 이름과 중복 여부를 확인해 주세요. 저장에 실패했다면 다시 시도해 주세요.",L"저장 실패",MB_OK|MB_ICONWARNING);return 0;}
  editor->changed=true;DestroyWindow(window);return 0;
 }
 if(message==WM_COMMAND&&LOWORD(wparam)==IDCANCEL){DestroyWindow(window);return 0;}if(message==WM_CLOSE){DestroyWindow(window);return 0;}return DefWindowProcW(window,message,wparam,lparam);
}
void editStyleEntry(HWND parent,StyleComparison& data,int action){
 if(TabCtrl_GetCurSel(data.tabs)!=0){MessageBoxW(parent,L"스타일 탭에서 사용해 주세요.",L"스타일 편집",MB_OK);return;}
 int setIndex=(int)SendMessageW(data.setsList,LB_GETCURSEL,0,0);if(setIndex<0||setIndex>=(int)data.sets.size())return;const auto& set=data.sets[setIndex];
 int row=ListView_GetNextItem(data.table,-1,LVNI_SELECTED);StyleEntryEditor editor;editor.comparison=&data;editor.setName=set.name;editor.adding=action==0;
 if(action!=0){if(row<0){MessageBoxW(parent,L"목록에서 스타일을 선택해 주세요.",L"스타일 편집",MB_OK);return;}editor.character=row>=(int)set.paragraphEntries.size();size_t index=editor.character?row-set.paragraphEntries.size():row;const auto& entries=editor.character?set.characterEntries:set.paragraphEntries;if(index>=entries.size())return;editor.entry=entries[index];editor.originalName=editor.entry.name;}
 if(action==2){if(MessageBoxW(parent,(L"'"+editor.originalName+L"' 스타일을 세트에서 삭제하시겠습니까?").c_str(),L"스타일 삭제",MB_YESNO|MB_ICONQUESTION)!=IDYES)return;auto result=SaveNativeStyleEntry(data.snapshot,editor.setName,editor.character,editor.originalName,editor.entry,true);if(result!=NativeStyleSaveResult::Saved){MessageBoxW(parent,L"설정을 저장하지 못했습니다. 외부 변경이 있었다면 창을 다시 열어 주세요.",L"삭제 실패",MB_OK|MB_ICONWARNING);return;}editor.changed=true;}
 else {HMODULE module=nullptr;GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,reinterpret_cast<LPCWSTR>(&styleEntryProc),&module);WNDCLASSW wc={};wc.lpfnWndProc=styleEntryProc;wc.hInstance=module;wc.lpszClassName=L"BUFSStyleEntryEditor";wc.hCursor=LoadCursor(nullptr,IDC_ARROW);wc.hbrBackground=(HBRUSH)(COLOR_BTNFACE+1);if(!RegisterClassW(&wc))return;HWND window=CreateWindowExW(WS_EX_DLGMODALFRAME,wc.lpszClassName,action==0?L"스타일 추가":L"스타일 수정",WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU,CW_USEDEFAULT,CW_USEDEFAULT,490,370,parent,nullptr,module,&editor);if(window){EnableWindow(parent,FALSE);ShowWindow(window,SW_SHOW);MSG msg;while(IsWindow(window)&&GetMessageW(&msg,nullptr,0,0)>0){if(!IsDialogMessageW(window,&msg)){TranslateMessage(&msg);DispatchMessageW(&msg);}}EnableWindow(parent,TRUE);SetForegroundWindow(parent);}UnregisterClassW(wc.lpszClassName,module);}
 if(editor.changed){try{data.sets=LoadNativeStyleSets();data.activeName=LoadNativeStyleSet().name;refreshSetSelection(data,editor.setName);}catch(...){MessageBoxW(parent,L"저장 후 설정을 다시 읽지 못했습니다.",L"오류",MB_OK|MB_ICONERROR);}}
}

struct InlineRuleEditor {
 StyleComparison* comparison=nullptr;std::wstring setName;NativeInlineRuleData original,rule;std::vector<std::wstring> roles;
 bool adding=false,changed=false;HWND name=nullptr,type=nullptr,target=nullptr,role=nullptr,wrapper=nullptr,markers=nullptr,enabled=nullptr;
};
LRESULT CALLBACK inlineRuleProc(HWND window,UINT message,WPARAM wparam,LPARAM lparam){
 auto editor=reinterpret_cast<InlineRuleEditor*>(GetWindowLongPtrW(window,GWLP_USERDATA));
 if(message==WM_CREATE){editor=static_cast<InlineRuleEditor*>(reinterpret_cast<CREATESTRUCTW*>(lparam)->lpCreateParams);SetWindowLongPtrW(window,GWLP_USERDATA,(LONG_PTR)editor);
  auto label=[&](const wchar_t* text,int y){comparisonControl(window,L"STATIC",text,0,14,y,100,22);};
  label(L"규칙 이름",16);editor->name=comparisonControl(window,L"EDIT",editor->rule.name.c_str(),WS_BORDER|WS_TABSTOP|ES_AUTOHSCROLL,120,13,310,23);
  label(L"찾을 형식",50);editor->type=comparisonControl(window,L"COMBOBOX",L"",CBS_DROPDOWNLIST|WS_TABSTOP|WS_VSCROLL,120,47,310,180);
  const wchar_t* types[]={L"첫머리 괄호 키워드",L"첫머리 콜론 앞",L"마크다운 굵게"};for(auto* value:types)SendMessageW(editor->type,CB_ADDSTRING,0,(LPARAM)value);selectComboText(editor->type,editor->rule.type.empty()?types[0]:editor->rule.type);
  label(L"대상",84);editor->target=comparisonControl(window,L"COMBOBOX",L"",CBS_DROPDOWNLIST|WS_TABSTOP,120,81,160,180);
  for(auto* value:{L"본문",L"표",L"본문+표"})SendMessageW(editor->target,CB_ADDSTRING,0,(LPARAM)value);selectComboText(editor->target,editor->rule.target.empty()?L"본문":editor->rule.target);
  label(L"글자 역할",118);editor->role=comparisonControl(window,L"COMBOBOX",L"",CBS_DROPDOWNLIST|WS_TABSTOP|WS_VSCROLL,120,115,200,180);
  for(const auto& role:editor->roles)SendMessageW(editor->role,CB_ADDSTRING,0,(LPARAM)role.c_str());
  if(!editor->rule.role.empty())selectComboText(editor->role,editor->rule.role);else if(!editor->roles.empty())SendMessageW(editor->role,CB_SETCURSEL,0,0);
  editor->wrapper=comparisonControl(window,L"BUTTON",L"괄호 포함",BS_AUTOCHECKBOX|WS_TABSTOP,120,150,105,22);
  editor->markers=comparisonControl(window,L"BUTTON",L"표식 삭제",BS_AUTOCHECKBOX|WS_TABSTOP,230,150,105,22);
  editor->enabled=comparisonControl(window,L"BUTTON",L"사용",BS_AUTOCHECKBOX|WS_TABSTOP,340,150,80,22);
  SendMessageW(editor->wrapper,BM_SETCHECK,editor->rule.includeWrapper?BST_CHECKED:BST_UNCHECKED,0);SendMessageW(editor->markers,BM_SETCHECK,editor->rule.removeMarkers?BST_CHECKED:BST_UNCHECKED,0);SendMessageW(editor->enabled,BM_SETCHECK,editor->rule.enabled?BST_CHECKED:BST_UNCHECKED,0);
  comparisonControl(window,L"BUTTON",L"저장",BS_DEFPUSHBUTTON|WS_TABSTOP,240,190,90,30,IDOK);comparisonControl(window,L"BUTTON",L"취소",WS_TABSTOP,340,190,90,30,IDCANCEL);return 0;
 }
 if(editor&&message==WM_COMMAND&&LOWORD(wparam)==IDOK){
  auto rule=editor->rule;rule.name=controlText(editor->name);auto type=controlText(editor->type);
  if(type==L"첫머리 괄호 키워드")rule.typeKey=L"leading_parenthesized_after_identifier";else if(type==L"첫머리 콜론 앞")rule.typeKey=L"leading_text_before_colon_after_identifier";else if(type==L"마크다운 굵게")rule.typeKey=L"markdown_bold";else rule.typeKey=type;
  auto target=controlText(editor->target);rule.targetKey=target==L"표"?L"table":target==L"본문+표"?L"all":L"body";rule.role=controlText(editor->role);
  rule.includeWrapper=SendMessageW(editor->wrapper,BM_GETCHECK,0,0)==BST_CHECKED;rule.removeMarkers=SendMessageW(editor->markers,BM_GETCHECK,0,0)==BST_CHECKED;rule.enabled=SendMessageW(editor->enabled,BM_GETCHECK,0,0)==BST_CHECKED;
  auto result=SaveNativeInlineRule(editor->comparison->snapshot,editor->setName,editor->adding?nullptr:&editor->original,rule,false);
  if(result==NativeStyleSaveResult::Conflict){MessageBoxW(window,L"다른 프로그램에서 설정이 변경되었습니다. 편집을 취소하고 스타일 관리 창을 다시 열어 주세요.",L"설정 변경",MB_OK|MB_ICONWARNING);return 0;}
  if(result!=NativeStyleSaveResult::Saved){MessageBoxW(window,L"규칙 이름과 중복 여부를 확인하고, 현재 세트의 글자 스타일에 등록된 역할을 선택해 주세요.",L"저장 실패",MB_OK|MB_ICONWARNING);return 0;}
  editor->changed=true;DestroyWindow(window);return 0;
 }
 if(message==WM_COMMAND&&LOWORD(wparam)==IDCANCEL){DestroyWindow(window);return 0;}if(message==WM_CLOSE){DestroyWindow(window);return 0;}return DefWindowProcW(window,message,wparam,lparam);
}
void editInlineRule(HWND parent,StyleComparison& data,int action){
 int setIndex=(int)SendMessageW(data.setsList,LB_GETCURSEL,0,0);if(setIndex<0||setIndex>=(int)data.sets.size())return;const auto& set=data.sets[setIndex];
 InlineRuleEditor editor;editor.comparison=&data;editor.setName=set.name;editor.adding=action==0;
 for(const auto& entry:set.characterEntries)for(const auto& role:entry.roleValues)if(std::find(editor.roles.begin(),editor.roles.end(),role)==editor.roles.end())editor.roles.push_back(role);
 if(action!=0){int row=ListView_GetNextItem(data.table,-1,LVNI_SELECTED);if(row<0||row>=(int)set.rules.size()){MessageBoxW(parent,L"목록에서 규칙을 선택해 주세요.",L"규칙 편집",MB_OK);return;}editor.original=set.rules[row];editor.rule=editor.original;}
 if(action==2){if(MessageBoxW(parent,(L"'"+editor.original.name+L"' 규칙을 삭제하시겠습니까?").c_str(),L"규칙 삭제",MB_YESNO|MB_ICONQUESTION)!=IDYES)return;auto result=SaveNativeInlineRule(data.snapshot,editor.setName,&editor.original,editor.rule,true);if(result!=NativeStyleSaveResult::Saved){MessageBoxW(parent,L"설정을 저장하지 못했습니다. 외부 변경이 있었다면 창을 다시 열어 주세요.",L"삭제 실패",MB_OK|MB_ICONWARNING);return;}editor.changed=true;}
 else {HMODULE module=nullptr;GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,reinterpret_cast<LPCWSTR>(&inlineRuleProc),&module);WNDCLASSW wc={};wc.lpfnWndProc=inlineRuleProc;wc.hInstance=module;wc.lpszClassName=L"BUFSInlineRuleEditor";wc.hCursor=LoadCursor(nullptr,IDC_ARROW);wc.hbrBackground=(HBRUSH)(COLOR_BTNFACE+1);if(!RegisterClassW(&wc))return;HWND window=CreateWindowExW(WS_EX_DLGMODALFRAME,wc.lpszClassName,editor.adding?L"규칙 추가":L"규칙 수정",WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU,CW_USEDEFAULT,CW_USEDEFAULT,470,270,parent,nullptr,module,&editor);if(window){EnableWindow(parent,FALSE);ShowWindow(window,SW_SHOW);MSG msg;while(IsWindow(window)&&GetMessageW(&msg,nullptr,0,0)>0){if(!IsDialogMessageW(window,&msg)){TranslateMessage(&msg);DispatchMessageW(&msg);}}EnableWindow(parent,TRUE);SetForegroundWindow(parent);}UnregisterClassW(wc.lpszClassName,module);}
 if(editor.changed){try{data.sets=LoadNativeStyleSets();data.activeName=LoadNativeStyleSet().name;refreshSetSelection(data,editor.setName);}catch(...){MessageBoxW(parent,L"저장 후 설정을 다시 읽지 못했습니다.",L"오류",MB_OK|MB_ICONERROR);}}
}
LRESULT CALLBACK comparisonProc(HWND window,UINT message,WPARAM wparam,LPARAM lparam){
 auto data=reinterpret_cast<StyleComparison*>(GetWindowLongPtrW(window,GWLP_USERDATA));
 if(message==WM_CREATE){
  data=static_cast<StyleComparison*>(reinterpret_cast<CREATESTRUCTW*>(lparam)->lpCreateParams);
  SetWindowLongPtrW(window,GWLP_USERDATA,(LONG_PTR)data);
  comparisonControl(window,L"STATIC",L"스타일 세트",0,12,14,180,22);
  data->setsList=comparisonControl(window,L"LISTBOX",L"",LBS_NOTIFY|WS_VSCROLL|WS_TABSTOP,12,38,175,380,101);
  data->setName=comparisonControl(window,L"EDIT",L"",WS_TABSTOP|WS_BORDER|ES_AUTOHSCROLL,12,425,175,25,105);
  SendMessageW(data->setName,EM_SETLIMITTEXT,200,0);
  comparisonControl(window,L"BUTTON",L"추가",WS_TABSTOP,12,458,53,28,106);
  comparisonControl(window,L"BUTTON",L"이름 변경",WS_TABSTOP,69,458,66,28,107);
  comparisonControl(window,L"BUTTON",L"삭제",WS_TABSTOP,139,458,48,28,108);
  comparisonControl(window,L"BUTTON",L"현재 문서에서 가져오기",WS_TABSTOP,12,492,175,28,109);
  comparisonControl(window,L"BUTTON",L"HWPX 파일에서 가져오기",WS_TABSTOP,12,525,175,28,110);
  data->tabs=comparisonControl(window,WC_TABCONTROLW,L"",WS_TABSTOP,200,14,1000,475,102);
  TCITEMW tab={};tab.mask=TCIF_TEXT;tab.pszText=const_cast<wchar_t*>(L"스타일");TabCtrl_InsertItem(data->tabs,0,&tab);
  tab.pszText=const_cast<wchar_t*>(L"규칙");TabCtrl_InsertItem(data->tabs,1,&tab);
  data->table=comparisonControl(window,WC_LISTVIEWW,L"",LVS_REPORT|LVS_SINGLESEL|LVS_SHOWSELALWAYS|WS_TABSTOP,210,44,980,435,103);
  ListView_SetExtendedListViewStyle(data->table,LVS_EX_FULLROWSELECT|LVS_EX_GRIDLINES|LVS_EX_DOUBLEBUFFER);
  comparisonControl(window,L"BUTTON",L"추가",WS_TABSTOP,210,495,105,30,111);
  comparisonControl(window,L"BUTTON",L"수정",WS_TABSTOP,320,495,75,30,112);
  comparisonControl(window,L"BUTTON",L"삭제",WS_TABSTOP,400,495,75,30,113);
  comparisonControl(window,L"BUTTON",L"문서 새로고침",WS_TABSTOP,950,495,130,30,104);
  comparisonControl(window,L"BUTTON",L"닫기",WS_TABSTOP|BS_DEFPUSHBUTTON,1090,495,100,30,IDCANCEL);
  refreshSetSelection(*data,data->activeName);return 0;
 }
 if(data&&message==WM_COMMAND&&HIWORD(wparam)==BN_CLICKED&&LOWORD(wparam)>=111&&LOWORD(wparam)<=113){int action=(int)LOWORD(wparam)-111;if(TabCtrl_GetCurSel(data->tabs)==1)editInlineRule(window,*data,action);else editStyleEntry(window,*data,action);return 0;}
 if(data&&message==WM_COMMAND&&LOWORD(wparam)==110&&HIWORD(wparam)==BN_CLICKED){importHwpxFile(window,*data);return 0;}
 if(data&&message==WM_COMMAND&&LOWORD(wparam)==109&&HIWORD(wparam)==BN_CLICKED){importCurrentDocument(window,*data);return 0;}
 if(data&&message==WM_COMMAND&&HIWORD(wparam)==BN_CLICKED&&LOWORD(wparam)>=106&&LOWORD(wparam)<=108){changeStyleSet(window,*data,LOWORD(wparam)==106?NativeStyleSetOperation::Add:LOWORD(wparam)==107?NativeStyleSetOperation::Rename:NativeStyleSetOperation::Delete);return 0;}
 if(data&&message==WM_COMMAND&&LOWORD(wparam)==104&&HIWORD(wparam)==BN_CLICKED){data->documentAvailable=readDocumentStyles(*data->hwp,*data);refreshStyleTable(*data);return 0;}
 if(data&&message==WM_COMMAND&&LOWORD(wparam)==101&&HIWORD(wparam)==LBN_SELCHANGE){int index=(int)SendMessageW(data->setsList,LB_GETCURSEL,0,0);if(index>=0&&index<(int)data->sets.size())SetWindowTextW(data->setName,data->sets[index].name.c_str());refreshStyleTable(*data);return 0;}
 if(data&&message==WM_NOTIFY&&reinterpret_cast<NMHDR*>(lparam)->idFrom==102&&reinterpret_cast<NMHDR*>(lparam)->code==TCN_SELCHANGE){refreshStyleTable(*data);return 0;}
 if(message==WM_COMMAND&&LOWORD(wparam)==IDCANCEL){DestroyWindow(window);return 0;}
 if(message==WM_CLOSE){DestroyWindow(window);return 0;}
 return DefWindowProcW(window,message,wparam,lparam);
}
}

BOOL OnStyleCompare(CHwpObject& hwp){
 StyleComparison data;data.hwp=&hwp;data.snapshot=ReadNativeStyleSettingsSnapshot();data.sets=LoadNativeStyleSets();data.activeName=LoadNativeStyleSet().name;
 data.documentAvailable=readDocumentStyles(hwp,data);
 INITCOMMONCONTROLSEX controls={sizeof(controls),ICC_LISTVIEW_CLASSES|ICC_TAB_CLASSES};
 if(!InitCommonControlsEx(&controls))return FALSE;
 HMODULE module=nullptr;
 if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,reinterpret_cast<LPCWSTR>(&comparisonProc),&module))return FALSE;
 WNDCLASSW wc={};wc.lpfnWndProc=comparisonProc;wc.hInstance=module;wc.lpszClassName=L"BUFSStyleComparison";wc.hCursor=LoadCursor(nullptr,IDC_ARROW);wc.hbrBackground=(HBRUSH)(COLOR_BTNFACE+1);
 if(!RegisterClassW(&wc))return FALSE;
 HWND owner=GetForegroundWindow();
 HWND window=CreateWindowExW(WS_EX_DLGMODALFRAME,wc.lpszClassName,L"스타일 관리",WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU,CW_USEDEFAULT,CW_USEDEFAULT,1235,615,owner,nullptr,module,&data);
 if(!window){UnregisterClassW(wc.lpszClassName,module);return FALSE;}
 if(owner)EnableWindow(owner,FALSE);
 ShowWindow(window,SW_SHOW);
 MSG message;
 while(IsWindow(window)&&GetMessageW(&message,nullptr,0,0)>0){if(!IsDialogMessageW(window,&message)){TranslateMessage(&message);DispatchMessageW(&message);}}
 if(owner){EnableWindow(owner,TRUE);SetForegroundWindow(owner);}
 UnregisterClassW(wc.lpszClassName,module);
 return TRUE;
}



BOOL Pick0(CHwpObject&){return TRUE;}

BOOL Pick1(CHwpObject&){return TRUE;}

BOOL Pick2(CHwpObject&){return TRUE;}

BOOL Pick3(CHwpObject&){return TRUE;}

BOOL Pick4(CHwpObject&){return TRUE;}

BOOL Pick5(CHwpObject&){return TRUE;}

BOOL Pick6(CHwpObject&){return TRUE;}

BOOL Pick7(CHwpObject&){return TRUE;}

BOOL Pick8(CHwpObject&){return TRUE;}

BOOL Pick9(CHwpObject&){return TRUE;}

BOOL Pick10(CHwpObject&){return TRUE;}

BOOL Pick11(CHwpObject&){return TRUE;}

BOOL Pick12(CHwpObject&){return TRUE;}

BOOL Pick13(CHwpObject&){return TRUE;}

BOOL Pick14(CHwpObject&){return TRUE;}

BOOL Pick15(CHwpObject&){return TRUE;}

#include "native_batch.inc"
#include "../Objects/HwpObjects/CDHwpCtrlCode.h"

namespace {
BOOL insertCaptionNumber(CHwpObject& hwp,long numberType,const wchar_t* title){
 try{
  BatchPosition first,last;
  if((hwp.get_SelectionMode()&0x0f)==3||batchSelected(hwp,first,last)){
   MessageBoxW(nullptr,L"선택을 해제하고 번호를 넣을 위치에 커서를 놓아 주세요.",title,MB_OK|MB_ICONWARNING);return FALSE;
  }
  CDHwpAction action(hwp.CreateAction(L"NewNumber"));
  if(!action.m_lpDispatch)throw std::runtime_error("AutoNum action");
  CDHwpParameterSet set(action.CreateSet());
  if(!set.m_lpDispatch||!action.GetDefault(set))throw std::runtime_error("AutoNum parameter set");
  COleVariant type(numberType);set.SetItem(L"NumType",type);
  CComVariant params(set.m_lpDispatch);
  CDHwpCtrlCode inserted(hwp.InsertCtrl(L"atno",params));
  if(!inserted.m_lpDispatch){MessageBoxW(nullptr,L"번호 개체를 넣지 못했습니다.",title,MB_OK|MB_ICONWARNING);return FALSE;}
  return TRUE;
 }catch(CException* e){e->Delete();}catch(...){}
 MessageBoxW(nullptr,L"번호 개체를 넣지 못했습니다. 문서에서 실행 취소가 필요한지 확인해 주세요.",title,MB_OK|MB_ICONWARNING);return FALSE;
}
}
BOOL OnCaptionCheck(CHwpObject& hwp){return insertCaptionNumber(hwp,4,L"표 번호");}
BOOL OnFigureNumber(CHwpObject& hwp){return insertCaptionNumber(hwp,3,L"그림 번호");}

namespace {
bool captionInsertText(CHwpObject& hwp,const std::wstring& value){
 if(value.empty())return true;
 CDHwpAction action(hwp.CreateAction(L"InsertText"));if(!action.m_lpDispatch)return false;
 CDHwpParameterSet set(action.CreateSet());if(!set.m_lpDispatch||!action.GetDefault(set))return false;
 COleVariant text(value.c_str());set.SetItem(L"Text",text);return action.Execute(set)!=FALSE;
}
bool captionNumberType(CDHwpCtrlCode& control,long expected){
 CDHwpParameterSet props(control.get_Properties());if(!props.m_lpDispatch)return false;
 COleVariant value(props.Item(L"NumberingType"));if(value.vt==VT_EMPTY||value.vt==VT_NULL)return false;value.ChangeType(VT_I4);
 if(value.lVal!=expected){COleVariant replacement(expected);props.SetItem(L"NumberingType",replacement);control.put_Properties(props);}
 CDHwpParameterSet verify(control.get_Properties());if(!verify.m_lpDispatch)return false;
 COleVariant after(verify.Item(L"NumberingType"));if(after.vt==VT_EMPTY||after.vt==VT_NULL)return false;after.ChangeType(VT_I4);return after.lVal==expected;
}
bool captionAutoNumberType(CDHwpCtrlCode& object,long expected){
 for(int direction=0;direction<2;++direction){
  CComPtr<IDispatch> next;next.Attach(direction?object.get_Prev():object.get_Next());
  for(int i=0;i<8&&next;++i){
   CDHwpCtrlCode ctrl;ctrl.AttachDispatch(next.Detach());CStringW id=ctrl.get_CtrlID();
   if(id==L"atno"){
    CDHwpParameterSet props(ctrl.get_Properties());if(!props.m_lpDispatch)return false;COleVariant old(props.Item(L"NumType"));if(old.vt==VT_EMPTY||old.vt==VT_NULL)return false;old.ChangeType(VT_I4);
    return old.lVal==expected;
   }
   next.Attach(direction?ctrl.get_Prev():ctrl.get_Next());
  }
 }
 return false;
}
}

BOOL OnCaptionApply(CHwpObject& hwp){
 BatchPosition start,end;bool captured=false,changed=false;
 auto restore=[&](){if(!captured)return;try{batchRun(hwp,L"Cancel");if(hwp.SetPos(start.list,start.para,start.pos))hwp.SelectText(start.para,start.pos,end.para,end.pos);}catch(CException* e){e->Delete();}catch(...){}};
 auto fail=[&](const wchar_t* reason){restore();std::wstring message=reason;if(changed)message+=L"\n\n제목 원문은 남겨두었습니다. 개체 설정 또는 캡션이 일부 변경되었을 수 있으니 문서를 확인하고 필요하면 실행 취소해 주세요.";MessageBoxW(nullptr,message.c_str(),L"캡션 원클릭",MB_OK|MB_ICONWARNING);return FALSE;};
 try{
  if((hwp.get_SelectionMode()&0x0f)==3||!batchSelected(hwp,start,end)||start.list!=end.list||start.para!=end.para)return fail(L"표나 그림 바로 위 캡션 제목 한 줄만 선택해 주세요.");
  captured=true;CComPtr<IDispatch> selectedCtrl;selectedCtrl.Attach(hwp.get_CurSelectedCtrl());if(selectedCtrl)return fail(L"제목 텍스트만 선택해 주세요.");
  COleVariant selectionXml(hwp.GetTextFile(L"HWPML2X",L"saveblock"));if(selectionXml.vt!=VT_BSTR||!selectionXml.bstrVal)return fail(L"선택 영역을 확인하지 못했습니다.");
  std::wstring selectedXml(selectionXml.bstrVal,SysStringLen(selectionXml.bstrVal));if(std::regex_search(selectedXml,std::wregex(L"<(?:TABLE|PICTURE)(?:\\s|>)",std::regex::icase)))return fail(L"개체를 제외하고 제목 텍스트만 선택해 주세요.");
  COleVariant value(hwp.GetTextFile(L"TEXT",L"saveblock"));std::wstring source=value.vt==VT_BSTR&&value.bstrVal?std::wstring(value.bstrVal,SysStringLen(value.bstrVal)):L"";
  NativeCaptionParts parts;if(!ParseNativeCaption(source,parts))return fail(L"표 또는 그림과 번호가 포함된 캡션 제목을 인식하지 못했습니다.");
  auto styleSet=LoadNativeStyleSet();std::vector<BatchDocStyle> styles;bool stylesRead=batchStyles(hwp,styles);
  batchRun(hwp,L"Cancel");if(!hwp.SetPos(end.list,end.para,end.pos))return fail(L"제목 위치를 확인하지 못했습니다.");
  CComPtr<IDispatch> target;std::wstring kind;
  for(int i=0;i<8;++i){bool moved=batchRun(hwp,L"MoveDown");batchRun(hwp,L"SelectCtrlReverse");CComPtr<IDispatch> candidate;candidate.Attach(hwp.get_CurSelectedCtrl());
   if(candidate){CDHwpCtrlCode ctrl;ctrl.AttachDispatch(candidate.Detach());std::wstring id=static_cast<LPCWSTR>(ctrl.get_CtrlID()),desc=static_cast<LPCWSTR>(ctrl.get_UserDesc());std::transform(desc.begin(),desc.end(),desc.begin(),towlower);
    if(id==L"tbl"||desc.find(L"table")!=std::wstring::npos||desc.find(L"표")!=std::wstring::npos)kind=L"표";
    else if(id==L"pic"||id==L"pict"||id==L"img"||desc.find(L"picture")!=std::wstring::npos||desc.find(L"image")!=std::wstring::npos||desc.find(L"그림")!=std::wstring::npos)kind=L"그림";
    if(!kind.empty()){target.Attach(ctrl.DetachDispatch());break;}}
   batchRun(hwp,L"Cancel");if(!moved)break;
  }
  if(!target)return fail(L"아래에서 표 또는 그림을 찾지 못했습니다.");
  COleVariant objectXml(hwp.GetTextFile(L"HWPML2X",L"saveblock"));if(objectXml.vt!=VT_BSTR||!objectXml.bstrVal)return fail(L"대상 개체와 기존 캡션을 확인하지 못했습니다.");
  CComPtr<IXMLDOMDocument> document;if(FAILED(document.CoCreateInstance(__uuidof(DOMDocument60)))||!document)return fail(L"대상 개체를 확인하지 못했습니다.");document->put_async(VARIANT_FALSE);document->put_resolveExternals(VARIANT_FALSE);document->put_validateOnParse(VARIANT_FALSE);VARIANT_BOOL valid=VARIANT_FALSE;if(FAILED(document->loadXML(objectXml.bstrVal,&valid))||valid!=VARIANT_TRUE)return fail(L"대상 개체를 확인하지 못했습니다.");
  std::wstring xml(objectXml.bstrVal,SysStringLen(objectXml.bstrVal));if(!std::regex_search(xml,std::wregex(kind==L"표"?L"<TABLE(?:\\s|>)":L"<PICTURE(?:\\s|>)",std::regex::icase)))return fail(L"선택한 개체의 내용을 확인하지 못했습니다.");
  if(std::regex_search(xml,std::wregex(L"<CAPTION(?:\\s|>)",std::regex::icase)))return fail(L"이 개체에는 이미 캡션이 있습니다. 기존 캡션은 변경하지 않았습니다.");
  CDHwpCtrlCode ctrl;ctrl.AttachDispatch(target.Detach());changed=true;
  if(!captionNumberType(ctrl,parts.kind==L"그림"?1:2))return fail(L"개체의 번호 종류를 설정하거나 확인하지 못했습니다.");
  if(!batchRun(hwp,L"ShapeObjCaption"))return fail(L"캡션을 만들지 못했습니다.");
  batchRun(hwp,L"CaptionPosTop");
  if(!captionAutoNumberType(ctrl,parts.kind==L"그림"?3:4))return fail(L"생성된 캡션의 자동번호 종류를 확인하지 못했습니다.");
  CComPtr<IDispatch> captionPosition;captionPosition.Attach(hwp.GetPosBySet());if(!captionPosition)return fail(L"생성된 캡션 위치를 확인하지 못했습니다.");
  BatchPosition cap;hwp.GetPos(&cap.list,&cap.para,&cap.pos);std::wstring captionText;if(!batchParagraph(hwp,cap.list,cap.para,captionText)||!hwp.SetPosBySet(captionPosition))return fail(L"캡션 기본 표기를 확인하지 못했습니다.");
  const int labelLength=captionText.rfind(L"그림 ",0)==0?3:captionText.rfind(L"표 ",0)==0?2:0;if(!labelLength)return fail(L"캡션 기본 표기가 예상과 달라 원문을 변경하지 않았습니다.");
  if(!batchRun(hwp,L"DeleteBack")||!captionInsertText(hwp,parts.suffix)||!batchRun(hwp,L"MoveLineBegin"))return fail(L"캡션 뒷부분을 조립하지 못했습니다.");
  for(int i=0;i<labelLength;++i)if(!batchRun(hwp,L"Delete"))return fail(L"캡션 기본 표기를 바꾸지 못했습니다.");
  if(!captionInsertText(hwp,parts.prefix))return fail(L"캡션 앞부분을 조립하지 못했습니다.");
  bool styleApplied=false;if(stylesRead){for(const auto& entry:styleSet.paragraphEntries)if(entry.captionStyle){if(const auto* match=batchResolve(styles,entry.name)){styleApplied=batchApplyStyle(hwp,match->id);break;}}}
  batchRun(hwp,L"Cancel");if(!hwp.SetPos(start.list,start.para,start.pos)||!hwp.SelectText(start.para,start.pos,end.para,end.pos))return fail(L"원래 제목 위치를 다시 선택하지 못했습니다.");
  BatchPosition checkStart,checkEnd;if(!batchSelected(hwp,checkStart,checkEnd)||std::tie(checkStart.list,checkStart.para,checkStart.pos,checkEnd.list,checkEnd.para,checkEnd.pos)!=std::tie(start.list,start.para,start.pos,end.list,end.para,end.pos))return fail(L"원래 제목의 선택 범위가 달라져 삭제하지 않았습니다.");
  COleVariant check(hwp.GetTextFile(L"TEXT",L"saveblock"));if(check.vt!=VT_BSTR||!check.bstrVal||std::wstring(check.bstrVal,SysStringLen(check.bstrVal))!=source)return fail(L"원래 제목이 달라져 삭제하지 않았습니다.");
  if(!batchRun(hwp,L"Delete"))return fail(L"캡션은 만들었지만 원래 제목을 삭제하지 못했습니다.");captured=false;
  if(!styleApplied)MessageBoxW(nullptr,L"캡션은 만들었지만 캡션 스타일을 적용하지 못했습니다. 문서와 스타일 설정을 확인해 주세요.",L"캡션 원클릭",MB_OK|MB_ICONWARNING);return TRUE;
 }catch(CException* e){e->Delete();}catch(...){}
 return fail(L"캡션 처리 중 오류가 발생했습니다.");
}
