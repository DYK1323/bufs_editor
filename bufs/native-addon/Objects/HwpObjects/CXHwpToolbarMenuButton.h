// 컴퓨터에서 형식 라이브러리 마법사의 [클래스 추가]를 사용하여 생성한 IDispatch 래퍼 클래스입니다.

////#import "F:\\Source\\HOffice8_win7\\Build\\HwpDebug\\HwpObject.tlb" no_namespace
// CXHwpToolbarMenuButton 래퍼 클래스

class CXHwpToolbarMenuButton : public COleDispatchDriver
{
public:
	CXHwpToolbarMenuButton(){} // COleDispatchDriver 기본 생성자를 호출합니다.
	CXHwpToolbarMenuButton(LPDISPATCH pDispatch) : COleDispatchDriver(pDispatch) {}
	CXHwpToolbarMenuButton(const CXHwpToolbarMenuButton& dispatchSrc) : COleDispatchDriver(dispatchSrc) {}

	// 특성
public:

	// 작업
public:


	// IXHwpToolbarMenuButton 메서드
public:
	VARIANT GetHandle()
	{
		VARIANT result;
		InvokeHelper(0x3a98, DISPATCH_METHOD, VT_VARIANT, (void*)&result, NULL);
		return result;
	}
	CString GetActionName()
	{
		CString result;
		InvokeHelper(0x3a99, DISPATCH_METHOD, VT_BSTR, (void*)&result, NULL);
		return result;
	}
	void SetText(LPCTSTR name)
	{
		static BYTE parms[] = VTS_BSTR ;
		InvokeHelper(0x3a9a, DISPATCH_METHOD, VT_EMPTY, NULL, parms, name);
	}
	CString GetText()
	{
		CString result;
		InvokeHelper(0x3a9b, DISPATCH_METHOD, VT_BSTR, (void*)&result, NULL);
		return result;
	}
	long GetStyle()
	{
		long result;
		InvokeHelper(0x3a9c, DISPATCH_METHOD, VT_I4, (void*)&result, NULL);
		return result;
	}
	void ModifyStyle(long remove, long Add)
	{
		static BYTE parms[] = VTS_I4 VTS_I4 ;
		InvokeHelper(0x3a9d, DISPATCH_METHOD, VT_EMPTY, NULL, parms, remove, Add);
	}
	long GetType()
	{
		long result;
		InvokeHelper(0x3a9e, DISPATCH_METHOD, VT_I4, (void*)&result, NULL);
		return result;
	}
	void InsertMenuButton(LPDISPATCH ToolBarButton, long pos)
	{
		static BYTE parms[] = VTS_DISPATCH VTS_I4 ;
		InvokeHelper(0x3e80, DISPATCH_METHOD, VT_EMPTY, NULL, parms, ToolBarButton, pos);
	}
	BOOL DeleteMenuButton(long pos)
	{
		BOOL result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x3e81, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, pos);
		return result;
	}
	LPDISPATCH GetMenuButton(long pos)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x3e82, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, pos);
		return result;
	}

	// IXHwpToolbarMenuButton 속성
public:

};
