#include "../HwpUserAction/stdafx.h"
#include <cstdio>
#include <tlhelp32.h>
bool hwpRunning(){HANDLE snapshot=CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS,0);if(snapshot==INVALID_HANDLE_VALUE)return true;PROCESSENTRY32W entry={sizeof(entry)};bool found=false;if(Process32FirstW(snapshot,&entry)){do{if(_wcsicmp(entry.szExeFile,L"Hwp.exe")==0){found=true;break;}}while(Process32NextW(snapshot,&entry));}CloseHandle(snapshot);return found;}
int WINAPI BatchTestMessageBox(HWND,LPCWSTR message,LPCWSTR title,UINT){fwprintf(stderr,L"[%s] %s\n",title,message);return IDOK;}
#define MessageBoxW BatchTestMessageBox
#include "../HwpUserAction/UserActions.cpp"
#undef MessageBoxW
#include <fstream>
#include "../Objects/HwpObjects/CHInsertText.h"
std::string utf8(const std::wstring& s){int n=WideCharToMultiByte(CP_UTF8,0,s.data(),(int)s.size(),nullptr,0,nullptr,nullptr);std::string out(n,' ');WideCharToMultiByte(CP_UTF8,0,s.data(),(int)s.size(),&out[0],n,nullptr,nullptr);return out;}
std::wstring jsonQuote(const std::wstring& s){std::wstring out=L"\"";for(auto c:s){if(c==L'\\'||c==L'\"')out+=L'\\';out+=c;}return out+L"\"";}
int main(){
 if(hwpRunning()){fprintf(stderr,"Hwp is already running; test skipped.\n");return 2;}
 if(!AfxWinInit(GetModuleHandleW(nullptr),nullptr,GetCommandLineW(),0)||FAILED(CoInitialize(nullptr)))return 1;
 wchar_t temp[MAX_PATH];GetTempPathW(MAX_PATH,temp);std::wstring root=std::wstring(temp)+L"bufs-batch-test-"+std::to_wstring(GetCurrentProcessId());CreateDirectoryW(root.c_str(),nullptr);std::wstring dir=root+L"\\BUFS-HWP-Editor";CreateDirectoryW(dir.c_str(),nullptr);SetEnvironmentVariableW(L"APPDATA",root.c_str());
 CHwpObject hwp;bool created=false;int rc=1;
 try{
  if(!hwp.CreateDispatch(L"HWPFrame.HwpObject"))throw std::runtime_error("CreateDispatch");created=true;
  std::vector<BatchDocStyle> styles;if(!batchStyles(hwp,styles))throw std::runtime_error("styles");
  auto file=dir+L"\\style-sets.json";std::wstring json=L"{\"active_set\":\"test\",\"style_sets\":[{\"name\":\"test\",\"paragraph_styles\":[{\"name\":"+jsonQuote(styles[0].name)+L",\"outline_markers\":[\"-\"]}],\"character_styles\":[],\"inline_rules\":[]}]}";{std::ofstream out(file,std::ios::binary);out<<utf8(json);}
  COleVariant text(L"- 테스트");if(!hwp.SetTextFile(text,L"TEXT",L""))throw std::runtime_error("SetTextFile");
  if(!OnBatchOutline(hwp))throw std::runtime_error("OnBatchOutline");
  COleVariant after(hwp.GetTextFile(L"TEXT",L""));if(after.vt!=VT_BSTR||!after.bstrVal||std::wstring(after.bstrVal).find(L"- 테스트")!=std::wstring::npos||std::wstring(after.bstrVal).find(L"테스트")==std::wstring::npos)throw std::runtime_error("wrong text");
  COleVariant multiple(L"- 첫째\r\n- 둘째\r\n- 셋째");if(!hwp.SetTextFile(multiple,L"TEXT",L""))throw std::runtime_error("SetTextFile multiple");
  if(!hwp.SetPos(0,0,0))throw std::runtime_error("SetPos");BatchPosition first;hwp.GetPos(&first.list,&first.para,&first.pos);
  if(!hwp.SelectText(0,first.pos,1,4))throw std::runtime_error("SelectText multiple");
  if(!OnBatchOutline(hwp))throw std::runtime_error("OnBatchOutline multiple");
  COleVariant result(hwp.GetTextFile(L"TEXT",L""));if(result.vt!=VT_BSTR||!result.bstrVal)throw std::runtime_error("read multiple");std::wstring content(result.bstrVal);
  if(content.find(L"- 첫째")!=std::wstring::npos||content.find(L"- 둘째")!=std::wstring::npos||content.find(L"- 셋째")==std::wstring::npos)throw std::runtime_error("wrong multiple text");
  wchar_t templatePath[32768];if(!GetFullPathNameW(L"bufs/templates/일반보고_양식.hwpx",32768,templatePath,nullptr))throw std::runtime_error("template path");
  COleVariant format(L"HWPX"),args(L"forceopen:true");if(!hwp.Open(templatePath,format,args))throw std::runtime_error("open report template");
  if(!batchRun(hwp,L"SelectAll")||!batchRun(hwp,L"Delete"))throw std::runtime_error("clear report document");
  CHAction action(hwp.get_HAction());CHParameterSet parameters(hwp.get_HParameterSet());CHInsertText insert(parameters.get_HInsertText());CDHwpParameterSet insertSet(insert.get_HSet());
  if(!action.GetDefault(L"InsertText",insertSet))throw std::runtime_error("insert defaults");insert.put_Text(L"### 3. 문서 스타일 조회\r\n- 스타일 관리 목록에서 문서에 없음 열을 확인한다.\r\n- 다음 문단도 처리한다.");if(!action.Execute(L"InsertText",insertSet))throw std::runtime_error("insert text");
  json=L"{\"active_set\":\"test\",\"style_sets\":[{\"name\":\"test\",\"paragraph_styles\":[{\"name\":\"소제목\",\"outline_markers\":[\"###\"]},{\"name\":\"본문2\",\"outline_markers\":[\"-\"]}]}]}";{std::ofstream out(file,std::ios::binary|std::ios::trunc);out<<utf8(json);}
  if(!hwp.SetPos(0,0,0))throw std::runtime_error("report SetPos");hwp.GetPos(&first.list,&first.para,&first.pos);if(!hwp.SelectText(0,first.pos,2,13))throw std::runtime_error("report SelectText");
  if(!OnBatchOutline(hwp))throw std::runtime_error("report batch");COleVariant report(hwp.GetTextFile(L"TEXT",L""));if(report.vt!=VT_BSTR||!report.bstrVal)throw std::runtime_error("read report");std::wstring reportText(report.bstrVal);fwprintf(stderr,L"report text: [%s]\n",reportText.c_str());
  std::wstring firstText,secondText,thirdText;if(!batchParagraph(hwp,0,0,firstText)||!batchParagraph(hwp,0,1,secondText)||!batchParagraph(hwp,0,2,thirdText))throw std::runtime_error("read report paragraphs");
  if(firstText!=L"3. 문서 스타일 조회"||secondText!=L"스타일 관리 목록에서 문서에 없음 열을 확인한다."||thirdText!=L"다음 문단도 처리한다.")throw std::runtime_error("report marker remains or contents changed");
  rc=0;DeleteFileW(file.c_str());
 }catch(CException* error){error->Delete();}catch(const std::exception& e){fprintf(stderr,"error: %s\n",e.what());}
 if(created){try{hwp.Quit();}catch(CException* error){error->Delete();}catch(...){}}hwp.ReleaseDispatch();RemoveDirectoryW(dir.c_str());RemoveDirectoryW(root.c_str());CoUninitialize();return rc;
}
