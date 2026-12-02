#include "../Objects/HwpObjects/CHFieldCtrl.h"
namespace {
using CellAddress=std::pair<int,int>;
bool cellReadAddress(CHwpObject& hwp,CellAddress& result){
 long a=0,b=0,c=0,d=0,e=0,f=0;short over=0;CComBSTR indicator;if(!hwp.KeyIndicator(&a,&b,&c,&d,&e,&f,&over,&indicator))return false;
 std::wstring value=indicator?std::wstring(indicator,indicator.Length()):L"";std::wsmatch match;if(!std::regex_search(value,match,std::wregex(L"\\(([A-Za-z]+)([0-9]+)\\)")))return false;
 long col=0,row=0;for(wchar_t ch:match[1].str()){if(col>10000)return false;col=col*26+(towupper(ch)-L'A'+1);}try{row=std::stol(match[2].str());}catch(...){return false;}if(col<=0||row<=0||row>10000)return false;result={(int)col,(int)row};return true;
}
std::vector<CellAddress> cellFormulaAddresses(const std::wstring& text){
 std::vector<CellAddress> result;std::set<CellAddress> seen;const std::wregex pattern(L"\\$?([A-Za-z]+)\\$?([0-9]+)");
 for(auto it=std::wsregex_iterator(text.begin(),text.end(),pattern);it!=std::wsregex_iterator();++it){const auto& m=*it;size_t p=(size_t)m.position(),end=p+(size_t)m.length();if(p&&(iswalnum(text[p-1])||text[p-1]==L'_'))continue;if(end<text.size()&&(iswalnum(text[end])||text[end]==L'_'))continue;long col=0,row=0;for(wchar_t c:m[1].str()){if(col>10000){col=0;break;}col=col*26+(towupper(c)-L'A'+1);}try{row=std::stol(m[2].str());}catch(...){continue;}if(col<=0||row<=0||row>10000)continue;CellAddress address((int)col,(int)row);if(seen.insert(address).second)result.push_back(address);if(result.size()>10000)return {};}
 return result;
}
bool cellMove(CHwpObject& hwp,CellAddress from,CellAddress to){
 int dx=to.first-from.first,dy=to.second-from.second;if(abs(dx)>1000||abs(dy)>1000)return false;
 LPCWSTR horizontal=dx>=0?L"TableRightCell":L"TableLeftCell";LPCWSTR vertical=dy>=0?L"TableLowerCell":L"TableUpperCell";
 for(int i=0;i<abs(dx);++i)if(!batchRun(hwp,horizontal))return false;for(int i=0;i<abs(dy);++i)if(!batchRun(hwp,vertical))return false;CellAddress actual;return cellReadAddress(hwp,actual)&&actual==to;
}
bool cellScanParagraphs(CHwpObject& hwp,std::vector<BatchPosition>& output){
 CComPtr<IDispatch> original;original.Attach(hwp.GetPosBySet());if(!original)return false;COleVariant option((long)0),range((long)0x55),missing,move((long)201);bool initialized=false;
 try{
  initialized=hwp.InitScan(option,range,missing,missing,missing,missing)!=FALSE;if(!initialized)return false;
  std::set<std::pair<long,long>> seen;for(int i=0;i<200;++i){CComBSTR part;long status=hwp.GetText(&part);std::wstring text=part?std::wstring(part,part.Length()):L"";bool nonspace=std::any_of(text.begin(),text.end(),[](wchar_t c){return !InlineSpace(c);});if(nonspace&&hwp.MovePos(move,missing,missing)){BatchPosition p;hwp.GetPos(&p.list,&p.para,&p.pos);if(seen.insert({p.list,p.para}).second)output.push_back(p);}if(status==0||status==1||status==101||status==102)break;}
  hwp.ReleaseScan();initialized=false;hwp.SetPosBySet(original);return !output.empty();
 }catch(CException* error){error->Delete();}catch(...){}if(initialized){try{hwp.ReleaseScan();}catch(CException* error){error->Delete();}catch(...){}}try{hwp.SetPosBySet(original);}catch(CException* error){error->Delete();}catch(...){}return false;
}
bool cellCollect(CHwpObject& hwp,std::vector<BatchPosition>& positions,long& selectedCells,long& emptyOrUnreadable){
 CComPtr<IDispatch> original;original.Attach(hwp.GetPosBySet());if(!original)return false;
 try{
  CHAction action(hwp.get_HAction());CHParameterSet parameters(hwp.get_HParameterSet());CHFieldCtrl field(parameters.get_HFieldCtrl());CDHwpParameterSet set(field.get_HSet());if(!action.GetDefault(L"TableFormula",set))return false;CStringW command=field.get_Command();auto addresses=cellFormulaAddresses(std::wstring(command.GetString(),command.GetLength()));if(addresses.empty())return false;
  batchRun(hwp,L"Cancel");CellAddress current;if(!cellReadAddress(hwp,current)){hwp.SetPosBySet(original);return false;}
  std::vector<CComPtr<IDispatch>> snapshots;for(auto address:addresses){if(current!=address&&!cellMove(hwp,current,address)){hwp.SetPosBySet(original);return false;}CComPtr<IDispatch> pos;pos.Attach(hwp.GetPosBySet());if(!pos){hwp.SetPosBySet(original);return false;}snapshots.push_back(pos);current=address;}
  selectedCells=(long)snapshots.size();std::set<std::pair<long,long>> unique;for(auto& pos:snapshots){if(!hwp.SetPosBySet(pos)){++emptyOrUnreadable;continue;}std::vector<BatchPosition> found;if(!cellScanParagraphs(hwp,found)){++emptyOrUnreadable;continue;}for(auto p:found)if(unique.insert({p.list,p.para}).second)positions.push_back(p);}
  hwp.SetPosBySet(original);return true;
 }catch(CException* error){error->Delete();}catch(...){}try{hwp.SetPosBySet(original);}catch(CException* error){error->Delete();}catch(...){}return false;
}
}
