#include "native_outline.h"
#include "native_inline.h"
#include <exception>
#include <set>
#include "../Objects/HwpObjects/CHAction.h"
#include "../Objects/HwpObjects/CHParameterSet.h"
#include "../Objects/HwpObjects/CHStyle.h"
#include "../Objects/HwpObjects/CHParaShape.h"
#include "../Objects/HwpObjects/CDHwpParameterSet.h"

namespace {
struct BatchPosition { long list=0,para=0,pos=0; };
struct BatchDocStyle { std::wstring name;long id=-1; };
bool batchRun(CHwpObject& hwp,LPCWSTR name){CHAction actions(hwp.get_HAction());return actions.Run(name)!=FALSE;}
bool batchSelected(CHwpObject& hwp,BatchPosition& start,BatchPosition& end){
 LPOLESTR name=const_cast<LPOLESTR>(L"GetSelectedPos");DISPID id=DISPID_UNKNOWN;
 if(!hwp.m_lpDispatch||FAILED(hwp.m_lpDispatch->GetIDsOfNames(IID_NULL,&name,1,LOCALE_USER_DEFAULT,&id)))return false;
 BOOL result=FALSE;static BYTE params[]=VTS_PI4 VTS_PI4 VTS_PI4 VTS_PI4 VTS_PI4 VTS_PI4;
 hwp.InvokeHelper(id,DISPATCH_METHOD,VT_BOOL,&result,params,&start.list,&start.para,&start.pos,&end.list,&end.para,&end.pos);
 if(!result)return false;if(std::tie(end.list,end.para,end.pos)<std::tie(start.list,start.para,start.pos))std::swap(start,end);
 return std::tie(start.list,start.para,start.pos)!=std::tie(end.list,end.para,end.pos);
}
bool batchInTable(CHwpObject& hwp){
 long a=0,b=0,c=0,d=0,e=0,f=0;short over=0;CComBSTR indicator;
 if(!hwp.KeyIndicator(&a,&b,&c,&d,&e,&f,&over,&indicator))throw std::runtime_error("KeyIndicator failed");
 std::wstring text=indicator?std::wstring(indicator,indicator.Length()):L"";
 return std::regex_search(text,std::wregex(L"\\([A-Za-z]+[0-9]+\\)"));
}
bool batchParagraph(CHwpObject& hwp,long list,long para,std::wstring& text){
 if(!hwp.SetPos(list,para,0))return false;
 COleVariant option((long)0),range((long)0x13),paragraph(para),zero((long)0);
 if(!hwp.InitScan(option,range,paragraph,zero,paragraph,zero))return false;
 try{for(int i=0;i<200;++i){CComBSTR part;long status=hwp.GetText(&part);if(part)text.append(part,part.Length());if(status==0||status==1||status==101||status==102||(status==3&&!part.Length()))break;}}
 catch(...){hwp.ReleaseScan();throw;}hwp.ReleaseScan();auto end=text.find_first_of(L"\r\n");if(end!=std::wstring::npos)text.resize(end);return true;
}
bool batchStyles(CHwpObject& hwp,std::vector<BatchDocStyle>& output,bool character=false){
 COleVariant document(hwp.GetTextFile(L"HWPML2X",L""));if(document.vt!=VT_BSTR||!document.bstrVal)return false;
 CComPtr<IXMLDOMDocument> xml;if(FAILED(xml.CoCreateInstance(__uuidof(DOMDocument60))))return false;xml->put_async(VARIANT_FALSE);xml->put_resolveExternals(VARIANT_FALSE);xml->put_validateOnParse(VARIANT_FALSE);
 VARIANT_BOOL loaded=VARIANT_FALSE;if(FAILED(xml->loadXML(document.bstrVal,&loaded))||loaded!=VARIANT_TRUE)return false;
 CComPtr<IXMLDOMNodeList> styles;if(FAILED(xml->getElementsByTagName(CComBSTR(L"STYLE"),&styles))||!styles)return false;long count=0;styles->get_length(&count);
 for(long i=0;i<count;++i){CComPtr<IXMLDOMNode> node;styles->get_item(i,&node);CComQIPtr<IXMLDOMElement> element(node);if(!element)continue;CComVariant name,type,id;
  if(FAILED(element->getAttribute(CComBSTR(L"Name"),&name))||FAILED(element->getAttribute(CComBSTR(L"Type"),&type))||FAILED(element->getAttribute(CComBSTR(L"Id"),&id)))continue;
  if(name.vt!=VT_BSTR||!name.bstrVal||type.vt!=VT_BSTR||!type.bstrVal||wcscmp(type.bstrVal,character?L"Char":L"Para")!=0||id.vt!=VT_BSTR||!id.bstrVal)continue;
  wchar_t* end=nullptr;long value=wcstol(id.bstrVal,&end,10);if(!end||*end||value<0)continue;output.push_back({std::wstring(name.bstrVal,SysStringLen(name.bstrVal)),value});
 }return character||!output.empty();
}
const BatchDocStyle* batchResolve(const std::vector<BatchDocStyle>& styles,const std::wstring& name){
 const BatchDocStyle* found=nullptr;for(const auto& style:styles)if(style.name==name){if(found)return nullptr;found=&style;}if(found)return found;
 const auto key=NormalizeDocumentStyleName(name);for(const auto& style:styles)if(NormalizeDocumentStyleName(style.name)==key){if(found)return nullptr;found=&style;}return found;
}
// Python accepts an unavailable GetSelectedPos result, but rejects a reported mismatch.
enum class BatchSelectionCheck { Match, Mismatch, Unavailable };
BatchSelectionCheck batchSelectionCheck(CHwpObject& hwp,long list,long para,long start,long end){
 try{
  BatchPosition a,b;if(!batchSelected(hwp,a,b))return BatchSelectionCheck::Unavailable;
  return a.list==list&&b.list==list&&a.para==para&&b.para==para&&a.pos==start&&b.pos==end?BatchSelectionCheck::Match:BatchSelectionCheck::Mismatch;
 }catch(CException* error){error->Delete();return BatchSelectionCheck::Unavailable;}catch(...){return BatchSelectionCheck::Unavailable;}
}
bool batchSelectText(CHwpObject& hwp,long list,long para,long start,long end){
 batchRun(hwp,L"Cancel");if(!hwp.SetPos(list,para,start))return false;
 if(end<=start)return true;
 try{
  if(hwp.SelectText(para,start,para,end)&&batchSelectionCheck(hwp,list,para,start,end)!=BatchSelectionCheck::Mismatch)return true;
 }catch(CException* error){error->Delete();}catch(...){}
 batchRun(hwp,L"Cancel");if(!hwp.SetPos(list,para,start))return false;
 for(long pos=start;pos<end;++pos)if(!batchRun(hwp,L"MoveSelRight"))return false;
 return batchSelectionCheck(hwp,list,para,start,end)!=BatchSelectionCheck::Mismatch;
}
bool batchApplyStyle(CHwpObject& hwp,long id){CHAction action(hwp.get_HAction());CHParameterSet params(hwp.get_HParameterSet());CHStyle style(params.get_HStyle());CDHwpParameterSet set(style.get_HSet());if(!action.GetDefault(L"StyleEx",set))return false;style.put_Apply(id);return action.Execute(L"StyleEx",set)!=FALSE;}
std::wstring batchHeadingString(CHwpObject& hwp){
 try{LPOLESTR name=const_cast<LPOLESTR>(L"GetHeadingString");DISPID id=DISPID_UNKNOWN;if(!hwp.m_lpDispatch||FAILED(hwp.m_lpDispatch->GetIDsOfNames(IID_NULL,&name,1,LOCALE_USER_DEFAULT,&id)))return {};CStringW text;hwp.InvokeHelper(id,DISPATCH_METHOD,VT_BSTR,&text,nullptr);return std::wstring(text.GetString(),text.GetLength());}
 catch(CException* error){error->Delete();return {};}catch(...){return {};}
}
bool batchNumberParagraph(CHwpObject& hwp,long list,long para,bool restart){
 BatchPosition original;bool haveOriginal=false,result=false;
 try{
  hwp.GetPos(&original.list,&original.para,&original.pos);haveOriginal=true;batchRun(hwp,L"Cancel");
  if(hwp.SetPos(list,para,0)){
   CHAction action(hwp.get_HAction());CHParameterSet params(hwp.get_HParameterSet());CHParaShape shape(params.get_HParaShape());CDHwpParameterSet set(shape.get_HSet());
   if(!restart&&!batchHeadingString(hwp).empty()){
    try{action.GetDefault(L"ParagraphShape",set);shape.put_HeadingType(0);action.Execute(L"ParagraphShape",set);}
    catch(CException* error){error->Delete();}catch(...){}
   }
   LPCWSTR name=restart?L"PutNewParaNumber":L"PutParaNumber";action.GetDefault(name,set);result=action.Execute(name,set)!=FALSE;
  }
 }catch(CException* error){error->Delete();}catch(...){}
 if(haveOriginal){try{hwp.SetPos(original.list,original.para,original.pos);}catch(CException* error){error->Delete();}catch(...){}}
 return result;
}

bool batchInlineOrigin(CHwpObject& hwp,long list,long para,long& origin){if(!hwp.SetPos(list,para,0))return false;BatchPosition actual;hwp.GetPos(&actual.list,&actual.para,&actual.pos);if(actual.list!=list||actual.para!=para)return false;origin=actual.pos;return true;}
void batchInline(CHwpObject& hwp,long list,long para,const NativeStyleSetData& set,const std::vector<BatchDocStyle>& styles,long& applied,long& failed,std::set<std::wstring>& missing,bool inTable){
 for(const auto& rule:set.rules){
  if(!rule.enabled||(inTable?rule.targetKey==L"body":rule.targetKey==L"table"))continue;const NativeStyleEntryData* entry=nullptr;
  for(const auto& candidate:set.characterEntries)if(std::find(candidate.roleValues.begin(),candidate.roleValues.end(),rule.role)!=candidate.roleValues.end()){entry=&candidate;break;}
  std::wstring text;if(!batchParagraph(hwp,list,para,text)){++failed;continue;}auto ranges=FindInlineRanges(text,rule,set);if(ranges.empty())continue;
  const auto* style=entry?batchResolve(styles,entry->name):nullptr;if(!style){missing.insert(entry?entry->name:rule.role);continue;}
  for(auto it=ranges.rbegin();it!=ranges.rend();++it){auto r=*it;long origin=0;if(!batchInlineOrigin(hwp,list,para,origin)){++failed;continue;}
   if(r.remove){if(!batchSelectText(hwp,list,para,origin+(long)r.markerEnd-2,origin+(long)r.markerEnd)||!batchRun(hwp,L"Delete")){++failed;continue;}if(!batchInlineOrigin(hwp,list,para,origin)||!batchSelectText(hwp,list,para,origin+(long)r.markerStart,origin+(long)r.markerStart+2)||!batchRun(hwp,L"Delete")){++failed;continue;}r.start-=2;r.end-=2;}
   if(!batchInlineOrigin(hwp,list,para,origin)||!batchSelectText(hwp,list,para,origin+(long)r.start,origin+(long)r.end)||!batchApplyStyle(hwp,style->id)){++failed;continue;}++applied;batchRun(hwp,L"Cancel");
  }
 }
}
struct BatchInlineGuard {CHwpObject& hwp;long list,para;const NativeStyleSetData& set;const std::vector<BatchDocStyle>& styles;long& applied;long& failed;std::set<std::wstring>& missing;bool inTable=false;bool active=true;~BatchInlineGuard(){if(!active||std::uncaught_exceptions())return;try{batchInline(hwp,list,para,set,styles,applied,failed,missing,inTable);}catch(CException* error){error->Delete();++failed;}catch(...){++failed;}}};
}
#include "native_title_box.inc"
#include "native_batch_cells.inc"
BOOL OnBatchOutline(CHwpObject& hwp){
 BatchPosition original;long changed=0,skipped=0,partial=0,styleOnly=0,boxes=0,markdownTables=0,numberRestarted=0,numberContinued=0,numberFailed=0,inlineApplied=0,inlineFailed=0;bool haveOriginal=false,followingBoxes=false,tableSelection=false;long selectedCells=0,cellsUnreadable=0;
 std::set<std::wstring> missingRoles;std::map<std::wstring,std::set<int>> seenLevels,resetLevels;std::map<std::wstring,int> lastLevels,continuedLevels;
 try{
  hwp.GetPos(&original.list,&original.para,&original.pos);haveOriginal=true;
  long mode=hwp.get_SelectionMode();tableSelection=(mode&0x0f)==3;std::vector<BatchPosition> targets;
  if(tableSelection&&!cellCollect(hwp,targets,selectedCells,cellsUnreadable)){MessageBoxW(nullptr,L"선택한 셀 주소 또는 위치를 확인하지 못해 일괄처리를 중단했습니다.",L"일괄처리",MB_OK|MB_ICONWARNING);return FALSE;}
  BatchPosition start=original,end=original;if(!tableSelection&&mode!=0&&!batchSelected(hwp,start,end)){MessageBoxW(nullptr,L"선택 범위를 확인하지 못했습니다.",L"일괄처리",MB_OK|MB_ICONWARNING);return FALSE;}
  const BatchPosition selectionEnd=end;
  if(!tableSelection&&start.list!=end.list){MessageBoxW(nullptr,L"서로 다른 영역을 함께 처리할 수 없습니다.",L"일괄처리",MB_OK|MB_ICONWARNING);return FALSE;}
  if(!tableSelection){if(end.pos==0&&end.para>start.para)--end.para;if(end.para<start.para||end.para-start.para>10000)return FALSE;for(long para=start.para;para<=end.para;++para)targets.push_back({start.list,para,0});}
  auto set=LoadNativeStyleSet();std::vector<BatchDocStyle> styles;if(!batchStyles(hwp,styles)){MessageBoxW(nullptr,L"현재 문서의 문단 스타일을 읽지 못했습니다.",L"일괄처리",MB_OK|MB_ICONWARNING);return FALSE;}
  std::vector<BatchDocStyle> characterStyles;if(!batchStyles(hwp,characterStyles,true))return FALSE;
  NativePreset markdownPreset=ActiveNativePreset();std::set<std::wstring> missingParagraph,missingCharacter;bool hasMarkdown=false;
  auto missingStyle=[](const std::vector<BatchDocStyle>& available,const std::wstring& name){return !name.empty()&&name!=L"(적용 안 함)"&&!batchResolve(available,name);};
  for(size_t i=0;i<targets.size();++i){
   const auto target=targets[i];if(!hwp.SetPos(target.list,target.para,0))throw std::runtime_error("preflight position failed");
   BatchPosition actual;hwp.GetPos(&actual.list,&actual.para,&actual.pos);if(actual.list!=target.list||actual.para!=target.para)throw std::runtime_error("preflight position mismatch");
   if(!tableSelection&&batchInTable(hwp))continue;
   std::wstring text;if(!batchParagraph(hwp,target.list,target.para,text))throw std::runtime_error("preflight paragraph failed");
   auto first=text.find_first_not_of(L" \t\r\n");
   if(!tableSelection&&first!=std::wstring::npos&&text[first]==L'|'){
    std::vector<std::wstring> lines;size_t last=i;
    for(size_t j=i;j<targets.size();++j){if(targets[j].list!=target.list||targets[j].para!=target.para+static_cast<long>(j-i))break;std::wstring line;if(!batchParagraph(hwp,target.list,targets[j].para,line))throw std::runtime_error("preflight markdown read failed");auto p=line.find_first_not_of(L" \t\r\n");if(p==std::wstring::npos||line[p]!=L'|')break;lines.push_back(line);last=j;}
    std::vector<std::vector<std::wstring>> rows;if(ParseNativeBatchMarkdown(lines,rows)){hasMarkdown=true;i=last;continue;}
   }
   auto match=FindNativeOutlineRule(text,set,tableSelection);
   bool title=match.entry&&!tableSelection&&std::find(match.entry->roleValues.begin(),match.entry->roleValues.end(),L"title_number_box")!=match.entry->roleValues.end()&&NativeTitleBoxEnabled();
   if(title)continue;
   if(match.entry&&missingStyle(styles,match.entry->name))missingParagraph.insert(match.entry->name);
   for(const auto& rule:set.rules){
    if(!rule.enabled||(tableSelection?rule.targetKey==L"body":rule.targetKey==L"table")||FindInlineRanges(text,rule,set).empty())continue;
    const NativeStyleEntryData* entry=nullptr;for(const auto& candidate:set.characterEntries)if(std::find(candidate.roleValues.begin(),candidate.roleValues.end(),rule.role)!=candidate.roleValues.end()){entry=&candidate;break;}
    if(!entry)missingCharacter.insert(L"역할: "+rule.role);else if(missingStyle(characterStyles,entry->name))missingCharacter.insert(entry->name);
   }
  }
  if(hasMarkdown){
   auto prepareTableStyle=[&](std::wstring& name,const std::vector<BatchDocStyle>& available,std::set<std::wstring>& missing){if(name.empty()||name==L"(적용 안 함)")return;if(const auto* resolved=batchResolve(available,name))name=resolved->name;else{missing.insert(name);name.clear();}};
   if(markdownPreset.applyContentStyle)prepareTableStyle(markdownPreset.paragraphStyle,styles,missingParagraph);
   prepareTableStyle(markdownPreset.titleParagraphStyle,styles,missingParagraph);
   prepareTableStyle(markdownPreset.titleCharacterStyle,characterStyles,missingCharacter);
  }
  if(!missingParagraph.empty()||!missingCharacter.empty()){
   std::wstring prompt=L"현재 문서에 이번 작업에 필요한 스타일이 없습니다.";
   if(!missingParagraph.empty()){prompt+=L"\n\n문단 스타일:";for(const auto& name:missingParagraph)prompt+=L"\n- "+name;}
   if(!missingCharacter.empty()){prompt+=L"\n\n글자 스타일 또는 역할:";for(const auto& name:missingCharacter)prompt+=L"\n- "+name;}
   prompt+=L"\n\n누락된 스타일 적용을 건너뛰고 나머지 작업을 진행하시겠습니까?";
   if(MessageBoxW(GetForegroundWindow(),prompt.c_str(),L"일괄처리 - 스타일 확인",MB_YESNO|MB_ICONWARNING|MB_DEFBUTTON2)!=IDYES){
    batchRun(hwp,L"Cancel");if(!tableSelection&&mode!=0&&start.list==selectionEnd.list){hwp.SetPos(start.list,start.para,start.pos);hwp.SelectText(start.para,start.pos,selectionEnd.para,selectionEnd.pos);}else hwp.SetPos(original.list,original.para,original.pos);return FALSE;
   }
  }
  if(!tableSelection&&mode!=0&&!batchRun(hwp,L"Cancel"))return FALSE;
  for(size_t targetIndex=0;targetIndex<targets.size();++targetIndex){
   const auto target=targets[targetIndex];
   const long para=target.para,currentList=target.list;
   if(!hwp.SetPos(currentList,para,0)){++skipped;continue;}BatchPosition origin;hwp.GetPos(&origin.list,&origin.para,&origin.pos);if(origin.list!=currentList||origin.para!=para){++skipped;continue;}if(!tableSelection&&batchInTable(hwp)){++skipped;continue;}
   std::wstring text;if(!batchParagraph(hwp,currentList,para,text)){++skipped;continue;}
   if(!tableSelection&&text.find_first_not_of(L" \t\r\n")!=std::wstring::npos&&text[text.find_first_not_of(L" \t\r\n")]==L'|'){
    std::vector<std::wstring> lines;size_t last=targetIndex;
    for(size_t i=targetIndex;i<targets.size();++i){
     if(targets[i].list!=currentList||targets[i].para!=para+static_cast<long>(i-targetIndex))break;
     std::wstring line;if(!batchParagraph(hwp,currentList,targets[i].para,line))break;
     auto first=line.find_first_not_of(L" \t\r\n");if(first==std::wstring::npos||line[first]!=L'|')break;
     lines.push_back(line);last=i;
    }
    std::vector<std::vector<std::wstring>> rows;
    if(ParseNativeBatchMarkdown(lines,rows)){
     const long endPara=targets[last].para;
     BatchPosition firstPos,lastPos;
     batchRun(hwp,L"Cancel");
     bool selected=hwp.SetPos(currentList,para,0)!=FALSE;
     if(selected){hwp.GetPos(&firstPos.list,&firstPos.para,&firstPos.pos);selected=firstPos.list==currentList&&firstPos.para==para;}
     if(selected)selected=hwp.SetPos(currentList,endPara,0)!=FALSE;
     if(selected){hwp.GetPos(&lastPos.list,&lastPos.para,&lastPos.pos);selected=lastPos.list==currentList&&lastPos.para==endPara;}
     if(selected)selected=hwp.SetPos(currentList,para,firstPos.pos)!=FALSE&&hwp.SelectText(para,firstPos.pos,endPara,lastPos.pos+static_cast<long>(lines.back().size()))!=FALSE;
     if(!selected){MessageBoxW(nullptr,L"Markdown 표 범위를 선택하지 못해 일괄처리를 중단했습니다.",L"일괄처리",MB_OK|MB_ICONWARNING);break;}
     BatchPosition selectedStart,selectedEnd;
     if(batchSelected(hwp,selectedStart,selectedEnd)&&(selectedStart.list!=currentList||selectedStart.para!=para||selectedStart.pos!=firstPos.pos||selectedEnd.list!=currentList||selectedEnd.para!=endPara||selectedEnd.pos!=lastPos.pos+static_cast<long>(lines.back().size()))){MessageBoxW(nullptr,L"Markdown 표의 선택 범위가 일치하지 않아 일괄처리를 중단했습니다.",L"일괄처리",MB_OK|MB_ICONWARNING);break;}
     if(!ConvertNativeMarkdownRows(hwp,markdownPreset,rows)){MessageBoxW(nullptr,L"Markdown 표 변환이 완료되지 않아 일괄처리를 중단했습니다. 문서를 확인해 주세요.",L"일괄처리",MB_OK|MB_ICONWARNING);break;}
     ++markdownTables;long removed=static_cast<long>(last-targetIndex);for(size_t i=last+1;i<targets.size();++i)targets[i].para-=removed;
     targetIndex=last;continue;
    }
   }
   BatchInlineGuard inlineGuard{hwp,currentList,para,set,characterStyles,inlineApplied,inlineFailed,missingRoles,tableSelection};
   auto match=FindNativeOutlineRule(text,set,tableSelection);if(!match.entry)continue;
   const auto& entry=*match.entry;bool restart=false;int continuationLevel=0;
   if(!entry.numberingGroupKey.empty()&&entry.numberingLevelValue>0){auto it=continuedLevels.find(entry.numberingGroupKey);if(it!=continuedLevels.end()){continuationLevel=it->second;if(entry.numberingLevelValue<continuationLevel){continuedLevels.erase(it);continuationLevel=0;}}}
   if(!entry.numberingGroupKey.empty()&&entry.numberingLevelValue>0){auto& seen=seenLevels[entry.numberingGroupKey];auto& reset=resetLevels[entry.numberingGroupKey];int level=entry.numberingLevelValue,previous=lastLevels[entry.numberingGroupKey];restart=entry.numberingRestart&&(reset.count(level)||(previous>0&&previous<level));reset.erase(level);for(int old:seen)if(old>level)reset.insert(old);seen.insert(level);lastLevels[entry.numberingGroupKey]=level;}
   const bool titleRole=!tableSelection&&std::find(entry.roleValues.begin(),entry.roleValues.end(),L"title_number_box")!=entry.roleValues.end()&&NativeTitleBoxEnabled();
   if(titleRole){
    inlineGuard.active=false;
    std::wstring title=boxTitle(text.substr(match.prefixLength));if(title.empty()){++skipped;continue;}
    auto configured=entry.templateFile;if(configured.empty()){auto it=set.roleTemplates.find(L"title_number_box");if(it!=set.roleTemplates.end())configured=it->second;}if(configured.empty())configured=NativeTitleBoxDefaultTemplate();
    configured=boxNormalizePath(configured);const std::wstring marker=boxMarker(configured),source=boxResolvePath(configured);
    std::vector<int> all,before;COleVariant xml(hwp.GetTextFile(L"HWPML2X",L""));if(!boxReadNumbers(xml,marker,all)){MessageBoxW(nullptr,L"기존 번호박스 목록을 읽지 못해 처리를 중단했습니다.",L"일괄처리",MB_OK|MB_ICONWARNING);break;}
    bool readBefore=boxNumbersBefore(hwp,currentList,para,marker,before);int number=1;if(restart)number=1;else if(readBefore&&!before.empty())number=before.back()+1;else if(!readBefore&&!all.empty())number=*std::max_element(all.begin(),all.end())+1;
    BoxFiles files;if(!boxPrepare(source,title,marker,number,files)){CStringW message;message.Format(L"번호박스 양식을 읽거나 준비하지 못해 해당 문단을 건너뛰었습니다.\n\n%s\n\n오류 내용:\n%s",source.c_str(),boxError(files).c_str());MessageBoxW(nullptr,message,L"일괄처리",MB_OK|MB_ICONWARNING);++skipped;continue;}
    if(!hwp.SetPos(currentList,para,0)){++skipped;continue;}hwp.GetPos(&origin.list,&origin.para,&origin.pos);
    if(origin.list!=currentList||origin.para!=para||!batchSelectText(hwp,currentList,para,origin.pos,origin.pos+(long)text.size())||!batchRun(hwp,L"Delete")){++skipped;continue;}
    ++partial;if(!hwp.SetPos(currentList,para,0)||!boxInsert(hwp,files.filled)){MessageBoxW(nullptr,L"번호박스 삽입이 실패하여 처리를 중단했습니다. 방금 문단을 확인하고 필요하면 실행 취소해 주세요.",L"일괄처리",MB_OK|MB_ICONWARNING);break;}
    --partial;++boxes;if(restart&&!entry.numberingGroupKey.empty()){++numberRestarted;continuedLevels[entry.numberingGroupKey]=entry.numberingLevelValue;}if(!all.empty()&&(!readBefore||all.size()>before.size()))followingBoxes=true;continue;
   }
   const auto* style=batchResolve(styles,match.entry->name);if(!style){++skipped;continue;}
   const long markerEnd=origin.pos+(long)match.prefixLength;
   bool deleted=batchSelectText(hwp,currentList,para,origin.pos,markerEnd)&&batchRun(hwp,L"Delete");
   if(deleted)++partial;
   std::wstring remaining;if(!batchParagraph(hwp,currentList,para,remaining)){batchRun(hwp,L"Cancel");if(!deleted)++skipped;continue;}
   if(!hwp.SetPos(currentList,para,0)){if(!deleted)++skipped;continue;}
   BatchPosition updated;hwp.GetPos(&updated.list,&updated.para,&updated.pos);
   if(updated.list!=currentList||updated.para!=para||!batchSelectText(hwp,currentList,para,updated.pos,updated.pos+(long)remaining.size())||!batchApplyStyle(hwp,style->id)){
    batchRun(hwp,L"Cancel");if(!deleted)++skipped;continue;
   }
   if(deleted){
    --partial;++changed;
    if(restart){if(batchNumberParagraph(hwp,currentList,para,true)){++numberRestarted;continuedLevels[entry.numberingGroupKey]=entry.numberingLevelValue;}else ++numberFailed;}
    else if(continuationLevel&&continuationLevel==entry.numberingLevelValue){if(batchNumberParagraph(hwp,currentList,para,false))++numberContinued;else ++numberFailed;}
   }else ++styleOnly;
  }
  batchRun(hwp,L"Cancel");hwp.SetPos(original.list,original.para,original.pos);
  CStringW result;result.Format(L"문단 스타일 적용: %ld개\n대제목 번호박스: %ld개\nMarkdown 표 변환: %ld개\n건너뜀: %ld개\n미완료: %ld개\n스타일만 적용됨: %ld개\n번호 재시작: %ld개\n번호 이어쓰기: %ld개\n번호 처리 실패: %ld개\n인라인 스타일 적용: %ld개\n인라인 처리 실패: %ld개\n선택된 셀: %ld개\n읽지 못했거나 빈 셀: %ld개%s",changed,boxes,markdownTables,skipped,partial,styleOnly,numberRestarted,numberContinued,numberFailed,inlineApplied,inlineFailed,selectedCells,cellsUnreadable,followingBoxes?L"\n\n기존 번호박스 앞에 삽입했습니다. 뒤쪽 번호를 확인해 주세요.":L"");if(!missingRoles.empty()){result+=L"\n\n문서에 연결된 글자 스타일이 없는 역할:";for(const auto& role:missingRoles){result+=L"\n";result+=role.c_str();}}if(!missingParagraph.empty()){result+=L"\n\n건너뛴 문단 스타일:";for(const auto& name:missingParagraph){result+=L"\n- ";result+=name.c_str();}}if(!missingCharacter.empty()){result+=L"\n\n건너뛴 글자 스타일 또는 역할:";for(const auto& name:missingCharacter){result+=L"\n- ";result+=name.c_str();}}MessageBoxW(nullptr,result,L"일괄처리 결과",MB_OK|MB_ICONINFORMATION);return TRUE;
 }catch(CException* error){error->Delete();}catch(...){}
 try{batchRun(hwp,L"Cancel");if(haveOriginal)hwp.SetPos(original.list,original.para,original.pos);}catch(...){}
 CStringW error;error.Format(L"처리 중 오류가 발생했습니다. 적용 완료 %ld개, 식별자만 제거 %ld개, 스타일만 적용 %ld개입니다. 문서를 확인해 주세요.",changed,partial,styleOnly);MessageBoxW(nullptr,error,L"일괄처리 중단",MB_OK|MB_ICONWARNING);return FALSE;
}
