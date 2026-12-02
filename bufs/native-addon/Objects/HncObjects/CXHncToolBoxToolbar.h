// 컴퓨터에서 형식 라이브러리 마법사의 [클래스 추가]를 사용하여 생성한 IDispatch 래퍼 클래스입니다.

// CXHncToolBoxToolbar 래퍼 클래스

class CXHncToolBoxToolbar : public COleDispatchDriver
{
public:
	CXHncToolBoxToolbar(){} // COleDispatchDriver 기본 생성자를 호출합니다.
	CXHncToolBoxToolbar(LPDISPATCH pDispatch) : COleDispatchDriver(pDispatch) {}
	CXHncToolBoxToolbar(const CXHncToolBoxToolbar& dispatchSrc) : COleDispatchDriver(dispatchSrc) {}

	// 특성
public:

	// 작업
public:


	// IXHncToolBoxToolbar 메서드
public:
	LPDISPATCH InsertToolBoxTab(long NormalTabIndex, LPCTSTR UID, LPCTSTR Name)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_I4 VTS_BSTR VTS_BSTR ;
		InvokeHelper(0x271a, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, NormalTabIndex, UID, Name);
		return result;
	}
	LPDISPATCH GetToolBoxTab(LPCTSTR UID)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_BSTR ;
		InvokeHelper(0x2724, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, UID);
		return result;
	}
	BOOL DeleteToolBoxTab(LPCTSTR UID)
	{
		BOOL result;
		static BYTE parms[] = VTS_BSTR ;
		InvokeHelper(0x272e, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, UID);
		return result;
	}
	BOOL ChangeToolBoxTab(LPCTSTR AID)
	{
		BOOL result;
		static BYTE parms[] = VTS_BSTR ;
		InvokeHelper(0x2733, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, AID);
		return result;
	}
	CString GetCurrentToolBoxTab()
	{
		CString result;
		InvokeHelper(0x2734, DISPATCH_METHOD, VT_BSTR, (void*)&result, NULL);
		return result;
	}
	LPDISPATCH CreateToolBoxItemButton(LPCTSTR Name, LPCTSTR AID, long Style)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_BSTR VTS_BSTR VTS_I4 ;
		InvokeHelper(0x2738, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, Name, AID, Style);
		return result;
	}
	LPDISPATCH CreateToolBoxItemButtonEx(LPCTSTR Name, LPCTSTR AID, long Type, long Style)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_BSTR VTS_BSTR VTS_I4 VTS_I4 ;
		InvokeHelper(0x2739, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, Name, AID, Type, Style);
		return result;
	}
	LPDISPATCH CreateToolBoxItemMenu(LPCTSTR Name, LPCTSTR AID, long Style)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_BSTR VTS_BSTR VTS_I4 ;
		InvokeHelper(0x2742, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, Name, AID, Style);
		return result;
	}

	// IXHncToolBoxToolbar 속성
public:

};
