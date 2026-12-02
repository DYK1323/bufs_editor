#include "../HwpUserAction/UserActions.cpp"
#include <cassert>
int wmain(int argc,wchar_t** argv){
 assert(argc==2);assert(SUCCEEDED(CoInitialize(nullptr)));
 std::vector<std::wstring> p,c;assert(readHwpxStyles(argv[1],p,c));assert(!p.empty());
 StyleEntryEditor editor;editor.adding=true;WNDCLASSW wc={};wc.lpfnWndProc=styleEntryProc;wc.hInstance=GetModuleHandleW(nullptr);wc.lpszClassName=L"BUFSStyleEntryTest";assert(RegisterClassW(&wc));
 HWND window=CreateWindowExW(0,wc.lpszClassName,L"test",WS_OVERLAPPED,0,0,490,370,nullptr,nullptr,wc.hInstance,&editor);assert(window);
 assert(SendMessageW(editor.roles,CB_GETCOUNT,0,0)==2);assert(SendMessageW(editor.group,CB_GETCOUNT,0,0)>=8);assert(!IsWindowEnabled(editor.templateFile));
 SendMessageW(editor.kind,CB_SETCURSEL,1,0);SendMessageW(window,WM_COMMAND,MAKEWPARAM(201,CBN_SELCHANGE),0);assert(SendMessageW(editor.roles,CB_GETCOUNT,0,0)==3);
 SendMessageW(editor.kind,CB_SETCURSEL,0,0);SendMessageW(window,WM_COMMAND,MAKEWPARAM(201,CBN_SELCHANGE),0);SendMessageW(editor.roles,CB_SETCURSEL,1,0);SendMessageW(window,WM_COMMAND,MAKEWPARAM(202,CBN_SELCHANGE),0);assert(IsWindowEnabled(editor.templateFile));
 DestroyWindow(window);UnregisterClassW(wc.lpszClassName,wc.hInstance);
 InlineRuleEditor rule;rule.adding=true;rule.roles={L"body_bold",L"table_bold"};wc.lpfnWndProc=inlineRuleProc;wc.lpszClassName=L"BUFSInlineRuleTest";assert(RegisterClassW(&wc));
 window=CreateWindowExW(0,wc.lpszClassName,L"test",WS_OVERLAPPED,0,0,470,270,nullptr,nullptr,wc.hInstance,&rule);assert(window);
 assert(SendMessageW(rule.type,CB_GETCOUNT,0,0)==3);assert(SendMessageW(rule.target,CB_GETCOUNT,0,0)==3);assert(SendMessageW(rule.role,CB_GETCOUNT,0,0)==2);
 assert(SendMessageW(rule.wrapper,BM_GETCHECK,0,0)==BST_CHECKED);assert(SendMessageW(rule.enabled,BM_GETCHECK,0,0)==BST_CHECKED);
 DestroyWindow(window);UnregisterClassW(wc.lpszClassName,wc.hInstance);CoUninitialize();return 0;
}
