#include <commctrl.h>
#pragma comment(lib,"comctl32.lib")
std::vector<std::wstring> paragraphStyles, characterStyles;
WNDPROC pageProcOriginal=nullptr;
LRESULT CALLBACK pageProc(HWND w,UINT msg,WPARAM wp,LPARAM lp){if(msg==WM_COMMAND)return SendMessageW(GetParent(w),msg,wp,lp);return CallWindowProcW(pageProcOriginal,w,msg,wp,lp);}
struct UI {
 HWND tab, pages[5], list, name, style, para, apply, fit, margins[8];
 HWND titleFill,titleText,titlePara,titleChar,edge[6],edgeColor[6];
 HWND lineWidth[5],lineType[5],lineColor[5],palette,nameColor,rgb,purpose,caption[4];
 bool changed=false;
};
const wchar_t* lineKeys[]={L"thin",L"thick",L"double",L"dotted",L"none"};
const wchar_t* edgeKeys[]={L"top",L"bottom",L"left",L"right",L"inside_horz",L"inside_vert"};
const wchar_t* marginKeys[]={L"cell_left",L"cell_right",L"cell_top",L"cell_bottom",L"outside_left",L"outside_right",L"outside_top",L"outside_bottom"};
const wchar_t* styleKeys[]={L"thin_all",L"thick_outer",L"thin_top_bottom",L"thick_top_bottom",L"thin_top_bottom_header_double",L"thick_top_bottom_header_double"};
std::wstring text(HWND h){int n=GetWindowTextLengthW(h);std::wstring s(n+1,L' ');GetWindowTextW(h,&s[0],n+1);s.resize(n);return s;}
HWND ctrl(HWND parent,LPCWSTR cls,LPCWSTR label,DWORD style,int x,int y,int w,int h,int id=0){
 DWORD edge=wcscmp(cls,L"EDIT")==0||wcscmp(cls,L"LISTBOX")==0?WS_EX_CLIENTEDGE:0;
 HWND v=CreateWindowExW(edge,cls,label,WS_CHILD|WS_VISIBLE|style,x,y,w,h,parent,(HMENU)(INT_PTR)id,GetModuleHandle(NULL),NULL);
 SendMessageW(v,WM_SETFONT,(WPARAM)GetStockObject(DEFAULT_GUI_FONT),TRUE);return v;
}
HWND combo(HWND p,int x,int y,int width){return ctrl(p,L"COMBOBOX",L"",CBS_DROPDOWNLIST|WS_VSCROLL|WS_TABSTOP,x,y,width,220);}
void add(HWND c,const std::wstring& s){SendMessageW(c,CB_ADDSTRING,0,(LPARAM)s.c_str());}
void choose(HWND c,const std::wstring& s){int i=(int)SendMessageW(c,CB_FINDSTRINGEXACT,-1,(LPARAM)s.c_str());if(i==CB_ERR&&!s.empty()){add(c,s);i=(int)SendMessageW(c,CB_FINDSTRINGEXACT,-1,(LPARAM)s.c_str());}SendMessageW(c,CB_SETCURSEL,i,0);}
void options(HWND c,const std::vector<std::wstring>& values,const std::wstring& selected){SendMessage(c,CB_RESETCONTENT,0,0);for(auto& s:values)add(c,s);choose(c,selected);}
std::vector<std::wstring> colors(){std::vector<std::wstring> v;for(auto& c:styleLibrary.get(L"palette").arr)v.push_back(c.get(L"name").text());return v;}
void tabs(UI& u,int selected){for(int i=0;i<5;i++)ShowWindow(u.pages[i],i==selected?SW_SHOW:SW_HIDE);}
void refreshPalette(UI& u){
 auto palette=colors(), borders=palette;borders.insert(borders.begin(),L"기본값");
 HWND controls[]={u.titleFill,u.titleText,u.lineColor[0],u.lineColor[1],u.lineColor[2],u.lineColor[3],u.lineColor[4]};
 for(HWND h:controls){auto old=text(h);options(h,palette,old);}
 for(HWND h:u.edgeColor){auto old=text(h);options(h,borders,old);}
 SendMessage(u.palette,LB_RESETCONTENT,0,0);for(auto& c:styleLibrary.get(L"palette").arr){auto& rgb=c.get(L"rgb").arr;std::wstring label=c.get(L"name").text();if(rgb.size()==3)label+=L"   "+rgb[0].text()+L", "+rgb[1].text()+L", "+rgb[2].text();SendMessageW(u.palette,LB_ADDSTRING,0,(LPARAM)label.c_str());}
}
void fill(UI& u){
 auto& entry=library[L"presets"][library.get(L"active").text()];auto& s=entry[L"settings"];auto& title=s[L"title_cell"];
 SendMessage(u.list,LB_RESETCONTENT,0,0);auto names=NativePresetNames();int index=0,selected=0;for(auto& n:names){SendMessageW(u.list,LB_ADDSTRING,0,(LPARAM)n.c_str());if(n==library.get(L"active").text())selected=index;++index;}SendMessage(u.list,LB_SETCURSEL,selected,0);SetWindowTextW(u.name,library.get(L"active").text().c_str());
 std::vector<std::wstring> styles;for(auto s:styleKeys)styles.push_back(s);options(u.style,styles,s[L"markdown_table"].get(L"table_style_preset").text(L"thin_top_bottom"));
 auto ps=paragraphStyles;ps.insert(ps.begin(),L"(적용 안 함)");auto cs=characterStyles;cs.insert(cs.begin(),L"(적용 안 함)");
 options(u.para,ps,s[L"markdown_table"].get(L"paragraph_style").text());options(u.titlePara,ps,title.get(L"paragraph_style").text());options(u.titleChar,cs,title.get(L"character_style").text());
 SendMessage(u.apply,BM_SETCHECK,entry.get(L"apply_content_style").boolean(),0);SendMessage(u.fit,BM_SETCHECK,s[L"table_auto"].get(L"fit_width").boolean(),0);
 for(int i=0;i<8;i++)SetWindowTextW(u.margins[i],s[L"table_margins"].get(marginKeys[i]).text(L"0").c_str());
 auto palette=colors();options(u.titleFill,palette,title.get(L"background_color").text());options(u.titleText,palette,title.get(L"text_color").text());
 std::vector<std::wstring> lines;for(auto& v:styleLibrary[L"line_presets"].obj)lines.push_back(v.first);auto borderColors=palette;borderColors.insert(borderColors.begin(),L"기본값");
 for(int i=0;i<6;i++){options(u.edge[i],lines,title[L"borders"].get(edgeKeys[i]).text(L"thin"));options(u.edgeColor[i],borderColors,title[L"border_colors"].get(edgeKeys[i]).text(L"기본값"));}
 for(int i=0;i<5;i++){auto& line=styleLibrary[L"line_presets"][lineKeys[i]];options(u.lineWidth[i],{L"0.12mm",L"0.3mm",L"0.7mm"},line.get(L"width").text(L"0.12mm"));options(u.lineType[i],{L"solid",L"dot",L"double",L"none"},line.get(L"type").text(L"solid"));options(u.lineColor[i],palette,line.get(L"color").text());}
 SendMessage(u.palette,LB_RESETCONTENT,0,0);for(auto& c:styleLibrary.get(L"palette").arr){auto& rgb=c.get(L"rgb").arr;std::wstring label=c.get(L"name").text();if(rgb.size()==3)label+=L"   "+rgb[0].text()+L", "+rgb[1].text()+L", "+rgb[2].text();SendMessageW(u.palette,LB_ADDSTRING,0,(LPARAM)label.c_str());}
 const wchar_t* ck[]={L"pattern",L"prefix_template",L"suffix_template",L"sample"};for(int i=0;i<4;i++)SetWindowTextW(u.caption[i],config[L"caption_parser"].get(ck[i]).text().c_str());
}
void save(UI& u){
 Json pending=library, shared=styleLibrary, cfg=config;auto& e=pending[L"presets"][pending.get(L"active").text()];auto& s=e[L"settings"];auto& t=s[L"title_cell"];
 s[L"markdown_table"][L"paragraph_style"]=Json::str(text(u.para));s[L"markdown_table"][L"table_style_preset"]=Json::str(text(u.style));e[L"apply_content_style"]=Json::flag(SendMessage(u.apply,BM_GETCHECK,0,0)==BST_CHECKED);s[L"table_auto"][L"fit_width"]=Json::flag(SendMessage(u.fit,BM_GETCHECK,0,0)==BST_CHECKED);
 for(int i=0;i<8;i++){auto value=text(u.margins[i]);double n=number(Json::str(value),-1);if(n<0||n>100)throw std::runtime_error("Margins must be between 0 and 100 mm");s[L"table_margins"][marginKeys[i]]=Json::str(value);}
 t[L"background_color"]=Json::str(text(u.titleFill));t[L"text_color"]=Json::str(text(u.titleText));t[L"paragraph_style"]=Json::str(text(u.titlePara));t[L"character_style"]=Json::str(text(u.titleChar));for(int i=0;i<6;i++){t[L"borders"][edgeKeys[i]]=Json::str(text(u.edge[i]));t[L"border_colors"][edgeKeys[i]]=Json::str(text(u.edgeColor[i]));}
 for(int i=0;i<5;i++){auto& line=shared[L"line_presets"][lineKeys[i]];line[L"width"]=Json::str(text(u.lineWidth[i]));line[L"type"]=Json::str(text(u.lineType[i]));line[L"color"]=Json::str(text(u.lineColor[i]));}
 const wchar_t* ck[]={L"pattern",L"prefix_template",L"suffix_template",L"sample"};for(int i=0;i<4;i++)cfg[L"caption_parser"][ck[i]]=Json::str(text(u.caption[i]));
 auto oldLibrary=library,oldStyles=styleLibrary,oldConfig=config;library=std::move(pending);styleLibrary=std::move(shared);config=std::move(cfg);try{persist();}catch(...){library=std::move(oldLibrary);styleLibrary=std::move(oldStyles);config=std::move(oldConfig);throw;}u.changed=true;
}
LRESULT CALLBACK proc(HWND w,UINT msg,WPARAM wp,LPARAM lp){
 UI* u=(UI*)GetWindowLongPtrW(w,GWLP_USERDATA);
 if(msg==WM_CREATE){
  u=(UI*)((CREATESTRUCT*)lp)->lpCreateParams;SetWindowLongPtrW(w,GWLP_USERDATA,(LONG_PTR)u);
  INITCOMMONCONTROLSEX ic={sizeof(ic),ICC_TAB_CLASSES};InitCommonControlsEx(&ic);
  u->tab=ctrl(w,WC_TABCONTROLW,L"",WS_TABSTOP,12,12,610,440,200);
  const wchar_t* tabsText[]={L"기본 설정",L"제목셀 설정",L"선 프리셋",L"색상 프리셋",L"캡션 설정"};
  for(int i=0;i<5;i++){TCITEMW item={};item.mask=TCIF_TEXT;item.pszText=(LPWSTR)tabsText[i];TabCtrl_InsertItem(u->tab,i,&item);u->pages[i]=ctrl(w,L"STATIC",L"",0,25,48,580,390);auto old=(WNDPROC)SetWindowLongPtrW(u->pages[i],GWLP_WNDPROC,(LONG_PTR)pageProc);if(!pageProcOriginal)pageProcOriginal=old;}
  HWND p=u->pages[0];ctrl(p,L"STATIC",L"표 프리셋",0,8,8,100,22);u->list=ctrl(p,L"LISTBOX",L"",LBS_NOTIFY|WS_VSCROLL,8,32,150,100,100);u->name=ctrl(p,L"EDIT",L"",ES_AUTOHSCROLL|WS_TABSTOP,170,32,210,24,101);ctrl(p,L"BUTTON",L"복제",WS_TABSTOP,390,32,60,25,110);ctrl(p,L"BUTTON",L"이름 변경",WS_TABSTOP,455,32,90,25,111);ctrl(p,L"BUTTON",L"삭제",WS_TABSTOP,390,65,60,25,112);
  ctrl(p,L"STATIC",L"기본 문단 스타일",0,170,105,140,22);u->para=combo(p,315,101,230);ctrl(p,L"STATIC",L"기본 표 스타일",0,170,140,140,22);u->style=combo(p,315,136,230);
  u->apply=ctrl(p,L"BUTTON",L"내용 문단 스타일 적용",BS_AUTOCHECKBOX|WS_TABSTOP,8,175,245,25);u->fit=ctrl(p,L"BUTTON",L"본문 폭에 맞춤",BS_AUTOCHECKBOX|WS_TABSTOP,270,175,220,25);
  const wchar_t* ml[]={L"셀 왼쪽",L"셀 오른쪽",L"셀 위",L"셀 아래",L"표 왼쪽",L"표 오른쪽",L"표 위",L"표 아래"};
  for(int i=0;i<8;i++){int x=8+(i%2)*265,y=215+(i/2)*36;ctrl(p,L"STATIC",ml[i],0,x,y,110,22);u->margins[i]=ctrl(p,L"EDIT",L"",ES_AUTOHSCROLL|WS_TABSTOP,x+112,y,100,24);}ctrl(p,L"STATIC",L"여백 단위: mm",0,8,365,200,20);
  p=u->pages[1];const wchar_t* tl[]={L"배경색",L"글자색",L"문단 스타일",L"글자 스타일"};HWND* th[]={&u->titleFill,&u->titleText,&u->titlePara,&u->titleChar};for(int i=0;i<4;i++){ctrl(p,L"STATIC",tl[i],0,10,10+i*36,120,22);*th[i]=combo(p,140,7+i*36,260);}
  const wchar_t* el[]={L"위",L"아래",L"왼쪽",L"오른쪽",L"안쪽 가로",L"안쪽 세로"};ctrl(p,L"STATIC",L"테두리",0,10,160,120,22);ctrl(p,L"STATIC",L"선 프리셋",0,140,160,190,22);ctrl(p,L"STATIC",L"색상",0,350,160,150,22);for(int i=0;i<6;i++){int y=187+i*31;ctrl(p,L"STATIC",el[i],0,10,y,120,22);u->edge[i]=combo(p,140,y-3,190);u->edgeColor[i]=combo(p,350,y-3,190);}
  p=u->pages[2];ctrl(p,L"STATIC",L"선 프리셋",0,10,12,120,22);ctrl(p,L"STATIC",L"두께",0,140,12,110,22);ctrl(p,L"STATIC",L"종류",0,260,12,110,22);ctrl(p,L"STATIC",L"색상",0,380,12,130,22);const wchar_t* ln[]={L"얇은 선",L"굵은 선",L"이중 선",L"점선",L"선 없음"};for(int i=0;i<5;i++){int y=44+i*40;ctrl(p,L"STATIC",ln[i],0,10,y,120,22);u->lineWidth[i]=combo(p,140,y-4,110);u->lineType[i]=combo(p,260,y-4,110);u->lineColor[i]=combo(p,380,y-4,150);}
  p=u->pages[3];u->palette=ctrl(p,L"LISTBOX",L"",LBS_NOTIFY|WS_VSCROLL,10,10,530,210,300);ctrl(p,L"STATIC",L"이름",0,10,235,55,22);u->nameColor=ctrl(p,L"EDIT",L"",ES_AUTOHSCROLL,65,232,120,24);ctrl(p,L"STATIC",L"RGB (R,G,B)",0,195,235,110,22);u->rgb=ctrl(p,L"EDIT",L"",ES_AUTOHSCROLL,305,232,150,24);ctrl(p,L"STATIC",L"용도",0,10,270,55,22);u->purpose=ctrl(p,L"EDIT",L"",ES_AUTOHSCROLL,65,267,390,24);ctrl(p,L"BUTTON",L"추가 / 수정",WS_TABSTOP,65,305,110,28,301);ctrl(p,L"BUTTON",L"선택 삭제",WS_TABSTOP,185,305,110,28,302);
  p=u->pages[4];const wchar_t* cl[]={L"정규식",L"앞 템플릿",L"뒤 템플릿",L"예시"};for(int i=0;i<4;i++){ctrl(p,L"STATIC",cl[i],0,10,18+i*55,100,22);u->caption[i]=ctrl(p,L"EDIT",L"",ES_AUTOHSCROLL|WS_TABSTOP,115,15+i*55,420,25);}
  ctrl(w,L"BUTTON",L"저장",BS_DEFPUSHBUTTON|WS_TABSTOP,445,465,80,30,IDOK);ctrl(w,L"BUTTON",L"닫기",WS_TABSTOP,535,465,80,30,IDCANCEL);fill(*u);tabs(*u,0);return 0;
 }
 if(msg==WM_NOTIFY&&u&&((NMHDR*)lp)->hwndFrom==u->tab&&((NMHDR*)lp)->code==TCN_SELCHANGE){tabs(*u,TabCtrl_GetCurSel(u->tab));return 0;}
 if(msg==WM_COMMAND&&u){try{int id=LOWORD(wp);if(id==IDOK){save(*u);DestroyWindow(w);}else if(id==IDCANCEL)DestroyWindow(w);else if(id==100&&HIWORD(wp)==LBN_SELCHANGE){int i=(int)SendMessage(u->list,LB_GETCURSEL,0,0);if(i>=0){SelectNativePreset((size_t)i);fill(*u);u->changed=true;}}else if(id>=110&&id<=112){auto active=library.get(L"active").text(),name=text(u->name);auto& presets=library[L"presets"].obj;if(id==112){if(presets.size()==1)throw std::runtime_error("At least one preset is required");presets.erase(active);library[L"active"]=Json::str(presets.begin()->first);}else{if(name.empty()||presets.count(name))throw std::runtime_error("Enter a unique preset name");presets[name]=presets.at(active);if(id==111)presets.erase(active);library[L"active"]=Json::str(name);}persist();u->changed=true;fill(*u);}else if(id==300&&HIWORD(wp)==LBN_SELCHANGE){int i=(int)SendMessage(u->palette,LB_GETCURSEL,0,0);auto& v=styleLibrary[L"palette"].arr;if(i>=0&&(size_t)i<v.size()){auto& c=v[i];SetWindowTextW(u->nameColor,c.get(L"name").text().c_str());auto& a=c.get(L"rgb").arr;if(a.size()==3)SetWindowTextW(u->rgb,(a[0].text()+L","+a[1].text()+L","+a[2].text()).c_str());SetWindowTextW(u->purpose,c.get(L"purpose").text().c_str());}}else if(id==301){auto name=text(u->nameColor),value=text(u->rgb);int r,g,b;if(name.empty()||swscanf_s(value.c_str(),L"%d,%d,%d",&r,&g,&b)!=3||r<0||r>255||g<0||g>255||b<0||b>255)throw std::runtime_error("Enter a name and RGB values (0-255)");Json item;item[L"name"]=Json::str(name);item[L"rgb"].type=Json::Array;item[L"rgb"].arr={Json::num(r),Json::num(g),Json::num(b)};item[L"purpose"]=Json::str(text(u->purpose));auto& a=styleLibrary[L"palette"].arr;bool found=false;for(auto& x:a)if(x.get(L"name").text()==name){x=item;found=true;break;}if(!found)a.push_back(item);refreshPalette(*u);}else if(id==302){int i=(int)SendMessage(u->palette,LB_GETCURSEL,0,0);auto& a=styleLibrary[L"palette"].arr;if(i>=0&&(size_t)i<a.size()){auto name=a[i].get(L"name").text();bool used=dump(library).find(quote(name))!=std::wstring::npos||dump(styleLibrary.get(L"line_presets")).find(quote(name))!=std::wstring::npos||text(u->titleFill)==name||text(u->titleText)==name;for(HWND h:u->lineColor)used=used||text(h)==name;for(HWND h:u->edgeColor)used=used||text(h)==name;if(used)throw std::runtime_error("Color is in use by a preset");a.erase(a.begin()+i);}refreshPalette(*u);}}catch(const std::exception& e){MessageBoxA(w,e.what(),"BUFS",MB_OK|MB_ICONERROR);}return 0;}
 if(msg==WM_CLOSE){DestroyWindow(w);return 0;}return DefWindowProcW(w,msg,wp,lp);
}
