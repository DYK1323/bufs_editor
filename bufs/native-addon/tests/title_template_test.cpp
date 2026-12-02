#include "../HwpUserAction/stdafx.h"
#include "../HwpUserAction/native_presets.h"
#include <fstream>
#include <iterator>
#include <cassert>
std::string readFile(const std::wstring& path){std::ifstream f(path,std::ios::binary);return std::string((std::istreambuf_iterator<char>(f)),{});}
int main(){
 wchar_t temp[MAX_PATH];assert(GetTempPathW(MAX_PATH,temp));std::wstring root=std::wstring(temp)+L"bufs-title-test-"+std::to_wstring(GetCurrentProcessId());assert(CreateDirectoryW(root.c_str(),nullptr));assert(SetEnvironmentVariableW(L"APPDATA",root.c_str()));
 std::wstring base=root+L"\\BUFS-HWP-Editor", templates=base+L"\\templates", builtin=templates+L"\\builtin", target=builtin+L"\\대제목_번호박스.hwpx";
 assert(InitializeNativeTitleBoxTemplate());std::string data=readFile(target);assert(!data.empty()&&data==readFile(L"bufs/templates/대제목_번호박스.hwpx"));
 {std::ofstream f(target,std::ios::binary|std::ios::trunc);f<<"사용자 양식";}assert(InitializeNativeTitleBoxTemplate());assert(readFile(target)=="사용자 양식");
 assert(DeleteFileW(target.c_str()));assert(RemoveDirectoryW(builtin.c_str()));assert(RemoveDirectoryW(templates.c_str()));assert(RemoveDirectoryW(base.c_str()));assert(RemoveDirectoryW(root.c_str()));
}
