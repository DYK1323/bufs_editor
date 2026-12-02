#include "stdafx.h"
#include "native_tables.h"
#include "../Objects/HwpObjects/CDHwpAction.h"
#include "../Objects/HwpObjects/CDHwpParameterSet.h"
#include "../Objects/HwpObjects/CXHwpDocuments.h"
#include <cstdio>


#include "../Objects/HwpObjects/CXHwpDocument.h"
int wmain() {
 AfxWinInit(GetModuleHandleW(NULL),NULL,GetCommandLineW(),0);CoInitialize(NULL);SetNativeTableTestMode(true);
 try {
  CHwpObject hwp; if(!hwp.CreateDispatch(L"HWPFrame.HwpObject"))return 2;
  // Add a dedicated blank document even if COM activation reuses a server.
  CXHwpDocuments docs(hwp.get_XHwpDocuments());CXHwpDocument fixture(docs.Add(FALSE));fixture.SetActive_XHwpDocument();CXHwpWindows windows(hwp.get_XHwpWindows());CXHwpWindow window(windows.get_Active_XHwpWindow());window.put_Visible(TRUE);Sleep(100);
  CDHwpAction insert(hwp.CreateAction(L"InsertText"));CDHwpParameterSet s(insert.CreateSet());insert.GetDefault(s);
  COleVariant text(L"| Item | Count |\r\n| --- | --- |\r\n| Alpha | 12 |\r\n| Beta | 34 |");s.SetItem(L"Text",text);if(!insert.Execute(s))return 3;
  hwp.Run(L"SelectAll"); COleVariant selected(hwp.GetTextFile(L"TEXT",L"saveblock"));wprintf(L"selection=%ld texttype=%d text=%s\n",hwp.get_SelectionMode(),selected.vt,selected.vt==VT_BSTR?selected.bstrVal:L"empty");NativePreset preset;preset.applyContentStyle=false;preset.fitWidth=true;preset.tableStyle=L"thin_all";
  bool ok=ConvertNativeMarkdown(hwp,preset)!=FALSE;
  COleVariant result(hwp.GetTextFile(L"HWPML2X",L""));std::wstring xml=result.vt==VT_BSTR?std::wstring(result.bstrVal):L"";
  bool table=xml.find(L"<TABLE")!=std::wstring::npos,alpha=xml.find(L"Alpha")!=std::wstring::npos,beta=xml.find(L"Beta")!=std::wstring::npos;
  wprintf(L"native_ok=%d table=%d alpha=%d beta=%d error=%s\n",ok,table,alpha,beta,NativeTableLastError().c_str());
  FILE* log=nullptr;_wfopen_s(&log,L"bufs/test-output/addon-native/native_fixture_error.txt",L"w, ccs=UTF-8");if(log){fwprintf(log,L"%s",NativeTableLastError().c_str());fclose(log);}
  _wfopen_s(&log,L"bufs/test-output/addon-native/native_fixture_result.xml",L"w, ccs=UTF-8");if(log){fwprintf(log,L"%s",xml.c_str());fclose(log);}
  // Leave only the newly created fixture document available for inspection.
  return ok&&table&&alpha&&beta?0:4;
 }catch(CException*e){e->Delete();fprintf(stderr,"COM exception\n");return 5;}
}
