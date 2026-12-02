#include "native_presets.h"
#include <cassert>
#include <iostream>
int main(){try{auto names=NativePresetNames();assert(names.size()==2);assert(SelectNativePreset(1));auto p=ActiveNativePreset();assert(p.cellLeft==7.25);assert(p.fitWidth==false);assert(p.lineWidthMm==L"0.3mm");assert(!SelectNativePreset(99));std::cout<<"native preset load/select/save OK\n";return 0;}catch(const std::exception& e){std::cerr<<e.what()<<"\n";return 1;}}
