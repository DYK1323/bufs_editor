#include "native_presets.cpp"
#include <cassert>
#include <thread>
#include <iostream>
int main(){try{
 load();auto before=dump(library),beforeConfig=dump(config);
 HWND owner=CreateWindowW(L"STATIC",L"",WS_POPUP,0,0,10,10,NULL,NULL,GetModuleHandle(NULL),NULL);
 UI ui;ui.paragraph=control(owner,L"EDIT",L"changed",0,0,0,10,10,0);ui.style=control(owner,L"COMBOBOX",L"",CBS_DROPDOWNLIST,0,0,10,10,0);ui.apply=control(owner,L"BUTTON",L"",BS_AUTOCHECKBOX,0,0,10,10,0);ui.fit=ui.apply;
 for(int i=0;i<8;i++)ui.margins[i]=control(owner,L"EDIT",i==3?L"invalid":L"2",0,0,0,10,10,0);
 bool rejected=false;try{saveUI(ui);}catch(...){rejected=true;}
 assert(rejected&&dump(library)==before&&dump(config)==beforeConfig&&!ui.changed);
 DestroyWindow(owner);
 for(int i=0;i<2;i++){
  std::thread closer([]{for(int k=0;k<100;k++){HWND h=FindWindowW(L"BUFSNativePresets",NULL);if(h){PostMessage(h,WM_CLOSE,0,0);return;}Sleep(20);}});
  ManageNativePresets(NULL);closer.join();
  WNDCLASSW wc={};assert(!GetClassInfoW(GetModuleHandle(NULL),L"BUFSNativePresets",&wc));
 }
 std::cout<<"Invalid edit rollback and modal class cleanup OK\n";return 0;
 }catch(const std::exception& e){std::cerr<<e.what()<<"\n";return 1;}}
