// 컴퓨터에서 형식 라이브러리 마법사의 [클래스 추가]를 사용하여 생성한 IDispatch 래퍼 클래스입니다.

//////#import "F:\\Source\\HOffice8_win7\\Build\\HwpDebug\\HwpObject.tlb" no_namespace
// CXHwpToolbarLayout 래퍼 클래스

class CXHwpToolbarLayout : public COleDispatchDriver
{
public:
	CXHwpToolbarLayout(){} // COleDispatchDriver 기본 생성자를 호출합니다.
	CXHwpToolbarLayout(LPDISPATCH pDispatch) : COleDispatchDriver(pDispatch) {}
	CXHwpToolbarLayout(const CXHwpToolbarLayout& dispatchSrc) : COleDispatchDriver(dispatchSrc) {}

	// 특성
public:

	// 작업
public:


	// IXHwpToolbarLayout 메서드
public:
	LPDISPATCH get_Application()
	{
		LPDISPATCH result;
		InvokeHelper(0x1, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, NULL);
		return result;
	}
	LPDISPATCH CreateToolbar(LPCTSTR name, long style)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_BSTR VTS_I4 ;
		InvokeHelper(0x3a98, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, name, style);
		return result;
	}
	BOOL DeleteToolbar(LPCTSTR name)
	{
		BOOL result;
		static BYTE parms[] = VTS_BSTR ;
		InvokeHelper(0x3a99, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, name);
		return result;
	}
	LPDISPATCH GetToolbar(LPCTSTR name)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_BSTR ;
		InvokeHelper(0x3a9a, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, name);
		return result;
	}
	BOOL ShowToolbar(LPCTSTR name, BOOL show)
	{
		BOOL result;
		static BYTE parms[] = VTS_BSTR VTS_BOOL ;
		InvokeHelper(0x3a9b, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, name, show);
		return result;
	}
	LPDISPATCH CreateToolbarButton(LPCTSTR name, LPCTSTR aid, long style)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_BSTR VTS_BSTR VTS_I4 ;
		InvokeHelper(0x3a9c, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, name, aid, style);
		return result;
	}
	LPDISPATCH CreateMenuButton(LPCTSTR name, LPCTSTR aid, long style)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_BSTR VTS_BSTR VTS_I4 ;
		InvokeHelper(0x3a9d, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, name, aid, style);
		return result;
	}
	void ChangeSerializePath(LPCTSTR name)
	{
		static BYTE parms[] = VTS_BSTR ;
		InvokeHelper(0x3a9e, DISPATCH_METHOD, VT_EMPTY, NULL, parms, name);
	}
	BOOL IsNewSerializePath()
	{
		BOOL result;
		InvokeHelper(0x3a9f, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	LPDISPATCH GetToolBoxToolBar()
	{
		LPDISPATCH result;
		InvokeHelper(0x3aa0, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, NULL);
		return result;
	}
	LPDISPATCH CreateToolbarButtonEx(LPCTSTR name, LPCTSTR aid, long type, long style)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_BSTR VTS_BSTR VTS_I4 VTS_I4 ;
		InvokeHelper(0x3aa1, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, name, aid, type, style);
		return result;
	}

	// IXHwpToolbarLayout 속성
public:

};
