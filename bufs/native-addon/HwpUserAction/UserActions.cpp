#include "stdafx.h"

#include "native_presets.h"

#include "native_tables.h"


#include <vector>
#include <regex>

static CXHncToolBoxItemMenu presetMenu;

static CXHncToolBoxToolbar presetToolbar;

static int itemCount = 0;

static void RefreshPresets() {

 if (!presetMenu.m_lpDispatch || !presetToolbar.m_lpDispatch) return;

 while (itemCount > 0) { presetMenu.DeleteMenuItem(0); --itemCount; }

 std::vector<std::wstring> names = NativePresetNames();
 presetMenu.put_Name(ActiveNativePreset().name.c_str());

 for (size_t i=0; i<names.size() && i<16; ++i) {

  CStringW aid; aid.Format(L"{BF520026-1202-4000-8000-%012u}", (unsigned)i);

  LPDISPATCH b=presetToolbar.CreateToolBoxItemButtonEx(names[i].c_str(),aid,STDTB_BTN,2);

  if(b){presetMenu.InsertMenuItem(-1,b);b->Release();++itemCount;}

 }

}

BOOL OnInitialLoad(CHwpObject&) { return TRUE; }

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

 presetToolbar.ReleaseDispatch();
 toolbox.m_lpDispatch->AddRef();
 presetToolbar.AttachDispatch(toolbox.m_lpDispatch);

 presetMenu.ReleaseDispatch();

 presetMenu.AttachDispatch(toolbox.CreateToolBoxItemMenu(L"표 프리셋",L"",2));

 itemCount=0; RefreshPresets(); group.InsertItem(-1,presetMenu.m_lpDispatch);

 const wchar_t* labels[]={L"프리셋 설정",L"표 자동화",L"Markdown → 표"};

 const wchar_t* ids[]={_T(BUFS_SETTINGS),_T(BUFS_AUTO),_T(BUFS_MARKDOWN)};

 for(int i=0;i<3;++i){LPDISPATCH b=toolbox.CreateToolBoxItemButtonEx(labels[i],ids[i],STDTB_BTN,3);if(b){group.InsertItem(-1,b);b->Release();}}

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
 ManageNativePresets(GetForegroundWindow());RefreshPresets();return TRUE;
}

BOOL OnAUTO(CHwpObject& hwp){return ApplyNativeTable(hwp,ActiveNativePreset());}

BOOL OnMARKDOWN(CHwpObject& hwp){return ConvertNativeMarkdown(hwp,ActiveNativePreset());}



BOOL Pick0(CHwpObject&){SelectNativePreset(0);RefreshPresets();return TRUE;}

BOOL Pick1(CHwpObject&){SelectNativePreset(1);RefreshPresets();return TRUE;}

BOOL Pick2(CHwpObject&){SelectNativePreset(2);RefreshPresets();return TRUE;}

BOOL Pick3(CHwpObject&){SelectNativePreset(3);RefreshPresets();return TRUE;}

BOOL Pick4(CHwpObject&){SelectNativePreset(4);RefreshPresets();return TRUE;}

BOOL Pick5(CHwpObject&){SelectNativePreset(5);RefreshPresets();return TRUE;}

BOOL Pick6(CHwpObject&){SelectNativePreset(6);RefreshPresets();return TRUE;}

BOOL Pick7(CHwpObject&){SelectNativePreset(7);RefreshPresets();return TRUE;}

BOOL Pick8(CHwpObject&){SelectNativePreset(8);RefreshPresets();return TRUE;}

BOOL Pick9(CHwpObject&){SelectNativePreset(9);RefreshPresets();return TRUE;}

BOOL Pick10(CHwpObject&){SelectNativePreset(10);RefreshPresets();return TRUE;}

BOOL Pick11(CHwpObject&){SelectNativePreset(11);RefreshPresets();return TRUE;}

BOOL Pick12(CHwpObject&){SelectNativePreset(12);RefreshPresets();return TRUE;}

BOOL Pick13(CHwpObject&){SelectNativePreset(13);RefreshPresets();return TRUE;}

BOOL Pick14(CHwpObject&){SelectNativePreset(14);RefreshPresets();return TRUE;}

BOOL Pick15(CHwpObject&){SelectNativePreset(15);RefreshPresets();return TRUE;}
