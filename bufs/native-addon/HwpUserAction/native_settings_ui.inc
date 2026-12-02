#include <commctrl.h>
#pragma comment(lib,"comctl32.lib")
std::vector<std::wstring> paragraphStyles, characterStyles;
WNDPROC pageProcOriginal=nullptr;
LRESULT CALLBACK pageProc(HWND w,UINT msg,WPARAM wp,LPARAM lp){if(msg==WM_COMMAND)return SendMessageW(GetParent(w),msg,wp,lp);return CallWindowProcW(pageProcOriginal,w,msg,wp,lp);}
struct UI {
 HWND tab, pages[5], style, para, apply, fit, margins[8];
 HWND titleFill,titleText,titlePara,titleChar,edge[6],edgeColor[6];
 HWND lineWidth[5],lineType[5],lineColor[5],palette,nameColor,rgb,purpose,captionSample;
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
bool colorInUse(const UI& u,const std::wstring& name){
 if(text(u.titleFill)==name||text(u.titleText)==name)return true;
 for(HWND h:u.lineColor)if(text(h)==name)return true;
 for(HWND h:u.edgeColor)if(text(h)==name)return true;
 // The active preset and the five editable lines use the current, possibly unsaved controls.
 // Retained presets and other shared lines must still keep their actual references valid.
 const auto active=library.get(L"active").text();
 for(const auto& preset:library.get(L"presets").obj){
  if(preset.first==active)continue;
  const auto& title=preset.second.get(L"settings").get(L"title_cell");
  if(title.get(L"background_color").text()==name||title.get(L"text_color").text()==name)return true;
  for(const auto& edge:title.get(L"border_colors").obj)if(edge.second.text()==name)return true;
 }
 for(const auto& line:styleLibrary.get(L"line_presets").obj){
  bool editable=false;for(const auto* key:lineKeys)if(line.first==key){editable=true;break;}
  if(!editable&&line.second.get(L"color").text()==name)return true;
 }
 return false;
}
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
 SetWindowTextW(u.captionSample,config.get(L"caption_parser").get(L"sample").text(L"[표 2.4-1] 제목").c_str());
}
void save(UI& u){
 Json pending=library, shared=styleLibrary, cfg=config;auto& e=pending[L"presets"][pending.get(L"active").text()];auto& s=e[L"settings"];auto& t=s[L"title_cell"];
 s[L"markdown_table"][L"paragraph_style"]=Json::str(text(u.para));s[L"markdown_table"][L"table_style_preset"]=Json::str(text(u.style));e[L"apply_content_style"]=Json::flag(SendMessage(u.apply,BM_GETCHECK,0,0)==BST_CHECKED);s[L"table_auto"][L"fit_width"]=Json::flag(SendMessage(u.fit,BM_GETCHECK,0,0)==BST_CHECKED);
 for(int i=0;i<8;i++){auto value=text(u.margins[i]);double n=number(Json::str(value),-1);if(n<0||n>100)throw std::runtime_error("Margins must be between 0 and 100 mm");s[L"table_margins"][marginKeys[i]]=Json::str(value);}
 t[L"background_color"]=Json::str(text(u.titleFill));t[L"text_color"]=Json::str(text(u.titleText));t[L"paragraph_style"]=Json::str(text(u.titlePara));t[L"character_style"]=Json::str(text(u.titleChar));for(int i=0;i<6;i++){t[L"borders"][edgeKeys[i]]=Json::str(text(u.edge[i]));t[L"border_colors"][edgeKeys[i]]=Json::str(text(u.edgeColor[i]));}
 for(int i=0;i<5;i++){auto& line=shared[L"line_presets"][lineKeys[i]];line[L"width"]=Json::str(text(u.lineWidth[i]));line[L"type"]=Json::str(text(u.lineType[i]));line[L"color"]=Json::str(text(u.lineColor[i]));}
 cfg[L"caption_parser"][L"sample"]=Json::str(text(u.captionSample));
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
  HWND p=u->pages[0];
  ctrl(p,L"STATIC",L"기본 문단 스타일",0,10,16,140,22);u->para=combo(p,155,12,300);ctrl(p,L"STATIC",L"기본 표 스타일",0,10,56,140,22);u->style=combo(p,155,52,300);
  u->apply=ctrl(p,L"BUTTON",L"내용 문단 스타일 적용",BS_AUTOCHECKBOX|WS_TABSTOP,10,96,245,25);u->fit=ctrl(p,L"BUTTON",L"본문 폭에 맞춤",BS_AUTOCHECKBOX|WS_TABSTOP,275,96,220,25);
  const wchar_t* ml[]={L"셀 왼쪽",L"셀 오른쪽",L"셀 위",L"셀 아래",L"표 왼쪽",L"표 오른쪽",L"표 위",L"표 아래"};
  for(int i=0;i<8;i++){int x=8+(i%2)*265,y=145+(i/2)*40;ctrl(p,L"STATIC",ml[i],0,x,y,110,22);u->margins[i]=ctrl(p,L"EDIT",L"",ES_AUTOHSCROLL|WS_TABSTOP,x+112,y,100,24);}ctrl(p,L"STATIC",L"여백 단위: mm",0,8,315,200,20);
  p=u->pages[1];const wchar_t* tl[]={L"배경색",L"글자색",L"문단 스타일",L"글자 스타일"};HWND* th[]={&u->titleFill,&u->titleText,&u->titlePara,&u->titleChar};for(int i=0;i<4;i++){ctrl(p,L"STATIC",tl[i],0,10,10+i*36,120,22);*th[i]=combo(p,140,7+i*36,260);}
  const wchar_t* el[]={L"위",L"아래",L"왼쪽",L"오른쪽",L"안쪽 가로",L"안쪽 세로"};ctrl(p,L"STATIC",L"테두리",0,10,160,120,22);ctrl(p,L"STATIC",L"선 프리셋",0,140,160,190,22);ctrl(p,L"STATIC",L"색상",0,350,160,150,22);for(int i=0;i<6;i++){int y=187+i*31;ctrl(p,L"STATIC",el[i],0,10,y,120,22);u->edge[i]=combo(p,140,y-3,190);u->edgeColor[i]=combo(p,350,y-3,190);}
  p=u->pages[2];ctrl(p,L"STATIC",L"선 프리셋",0,10,12,120,22);ctrl(p,L"STATIC",L"두께",0,140,12,110,22);ctrl(p,L"STATIC",L"종류",0,260,12,110,22);ctrl(p,L"STATIC",L"색상",0,380,12,130,22);const wchar_t* ln[]={L"얇은 선",L"굵은 선",L"이중 선",L"점선",L"선 없음"};for(int i=0;i<5;i++){int y=44+i*40;ctrl(p,L"STATIC",ln[i],0,10,y,120,22);u->lineWidth[i]=combo(p,140,y-4,110);u->lineType[i]=combo(p,260,y-4,110);u->lineColor[i]=combo(p,380,y-4,150);}
  p=u->pages[3];u->palette=ctrl(p,L"LISTBOX",L"",LBS_NOTIFY|WS_VSCROLL,10,10,530,210,300);ctrl(p,L"STATIC",L"이름",0,10,235,55,22);u->nameColor=ctrl(p,L"EDIT",L"",ES_AUTOHSCROLL,65,232,120,24);ctrl(p,L"STATIC",L"RGB (R,G,B)",0,195,235,110,22);u->rgb=ctrl(p,L"EDIT",L"",ES_AUTOHSCROLL,305,232,150,24);ctrl(p,L"STATIC",L"용도",0,10,270,55,22);u->purpose=ctrl(p,L"EDIT",L"",ES_AUTOHSCROLL,65,267,390,24);ctrl(p,L"BUTTON",L"추가 / 수정",WS_TABSTOP,65,305,110,28,301);ctrl(p,L"BUTTON",L"선택 삭제",WS_TABSTOP,185,305,110,28,302);
  p=u->pages[4];ctrl(p,L"STATIC",L"캡션 예시",0,10,22,100,22);u->captionSample=ctrl(p,L"EDIT",L"",ES_AUTOHSCROLL|WS_TABSTOP,115,18,420,25);
  ctrl(p,L"BUTTON",L"인식 미리보기",WS_TABSTOP,115,60,155,30,303);
  ctrl(p,L"STATIC",L"표 또는 그림과 번호가 포함된 제목을 입력하세요.\n예: [표 2-1] 사업 현황, <그림 3> 조직도",0,115,105,425,55);
  ctrl(w,L"BUTTON",L"저장",BS_DEFPUSHBUTTON|WS_TABSTOP,445,465,80,30,IDOK);ctrl(w,L"BUTTON",L"닫기",WS_TABSTOP,535,465,80,30,IDCANCEL);fill(*u);tabs(*u,0);return 0;
 }
 if(msg==WM_NOTIFY&&u&&((NMHDR*)lp)->hwndFrom==u->tab&&((NMHDR*)lp)->code==TCN_SELCHANGE){tabs(*u,TabCtrl_GetCurSel(u->tab));return 0;}
 if(msg==WM_COMMAND&&u){try{int id=LOWORD(wp);if(id==303){NativeCaptionParts parts;if(ParseNativeCaption(text(u->captionSample),parts)){std::wstring result=L"종류: "+parts.kind+L"\n앞부분: "+parts.prefix+L"\n자동번호로 바뀔 숫자: "+parts.number+L"\n뒷부분: "+parts.suffix;MessageBoxW(w,result.c_str(),L"캡션 인식 미리보기",MB_OK|MB_ICONINFORMATION);}else MessageBoxW(w,L"명확한 표/그림 번호 형식을 인식하지 못했습니다.",L"캡션 인식 미리보기",MB_OK|MB_ICONWARNING);}else if(id==IDOK){save(*u);DestroyWindow(w);}else if(id==IDCANCEL)DestroyWindow(w);else if(id==300&&HIWORD(wp)==LBN_SELCHANGE){int i=(int)SendMessage(u->palette,LB_GETCURSEL,0,0);auto& v=styleLibrary[L"palette"].arr;if(i>=0&&(size_t)i<v.size()){auto& c=v[i];SetWindowTextW(u->nameColor,c.get(L"name").text().c_str());auto& a=c.get(L"rgb").arr;if(a.size()==3)SetWindowTextW(u->rgb,(a[0].text()+L","+a[1].text()+L","+a[2].text()).c_str());SetWindowTextW(u->purpose,c.get(L"purpose").text().c_str());}}else if(id==301){auto name=text(u->nameColor),value=text(u->rgb);int r,g,b;if(name.empty()||swscanf_s(value.c_str(),L"%d,%d,%d",&r,&g,&b)!=3||r<0||r>255||g<0||g>255||b<0||b>255)throw std::runtime_error("Enter a name and RGB values (0-255)");Json item;item[L"name"]=Json::str(name);item[L"rgb"].type=Json::Array;item[L"rgb"].arr={Json::num(r),Json::num(g),Json::num(b)};item[L"purpose"]=Json::str(text(u->purpose));auto& a=styleLibrary[L"palette"].arr;bool found=false;for(auto& x:a)if(x.get(L"name").text()==name){x=item;found=true;break;}if(!found)a.push_back(item);refreshPalette(*u);}else if(id==302){int i=(int)SendMessage(u->palette,LB_GETCURSEL,0,0);auto& a=styleLibrary[L"palette"].arr;if(i>=0&&(size_t)i<a.size()){auto name=a[i].get(L"name").text();if(colorInUse(*u,name))throw std::runtime_error("Color is in use by a preset");a.erase(a.begin()+i);}refreshPalette(*u);}}catch(const std::exception& e){MessageBoxA(w,e.what(),"BUFS",MB_OK|MB_ICONERROR);}return 0;}
 if(msg==WM_CLOSE){DestroyWindow(w);return 0;}return DefWindowProcW(w,msg,wp,lp);
}
