// 컴퓨터에서 형식 라이브러리 마법사의 [클래스 추가]를 사용하여 생성한 IDispatch 래퍼 클래스입니다.

////#import "F:\\Source\\HOffice8_win7\\Build\\HwpDebug\\HwpObject.tlb" no_namespace
// CXHwpToolbar 래퍼 클래스

class CXHwpToolbar : public COleDispatchDriver
{
public:
	CXHwpToolbar(){} // COleDispatchDriver 기본 생성자를 호출합니다.
	CXHwpToolbar(LPDISPATCH pDispatch) : COleDispatchDriver(pDispatch) {}
	CXHwpToolbar(const CXHwpToolbar& dispatchSrc) : COleDispatchDriver(dispatchSrc) {}

	// 특성
public:

	// 작업
public:


	// IXHwpToolbar 메서드
public:
	void InsertToolbarButton(LPDISPATCH ToolBarButton, long pos)
	{
		static BYTE parms[] = VTS_DISPATCH VTS_I4 ;
		InvokeHelper(0x3a98, DISPATCH_METHOD, VT_EMPTY, NULL, parms, ToolBarButton, pos);
	}
	BOOL DeleteToolbarButton(long pos)
	{
		BOOL result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x3a99, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, pos);
		return result;
	}
	LPDISPATCH GetToolbarButton(long pos)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x3a9a, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, pos);
		return result;
	}
	void InsertToolbarButtonEx(LPDISPATCH ToolBarButton, long pos, long type)
	{
		static BYTE parms[] = VTS_DISPATCH VTS_I4 VTS_I4 ;
		InvokeHelper(0x3a9b, DISPATCH_METHOD, VT_EMPTY, NULL, parms, ToolBarButton, pos, type);
	}

	// IXHwpToolbar 속성
public:

};
