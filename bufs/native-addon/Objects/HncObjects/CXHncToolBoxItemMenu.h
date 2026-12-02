// 컴퓨터에서 형식 라이브러리 마법사의 [클래스 추가]를 사용하여 생성한 IDispatch 래퍼 클래스입니다.

////#import "F:\\Source\\HOffice8_win7\\Build\\commondebug\\HncObject.tlb" no_namespace
// CXHncToolBoxItemMenu 래퍼 클래스

class CXHncToolBoxItemMenu : public COleDispatchDriver
{
public:
	CXHncToolBoxItemMenu(){} // COleDispatchDriver 기본 생성자를 호출합니다.
	CXHncToolBoxItemMenu(LPDISPATCH pDispatch) : COleDispatchDriver(pDispatch) {}
	CXHncToolBoxItemMenu(const CXHncToolBoxItemMenu& dispatchSrc) : COleDispatchDriver(dispatchSrc) {}

	// 특성
public:

	// 작업
public:


	// IXHncToolBoxItemMenu 메서드
public:
	CString get_UID()
	{
		CString result;
		InvokeHelper(0xa, DISPATCH_PROPERTYGET, VT_BSTR, (void*)&result, NULL);
		return result;
	}
	void put_UID(LPCTSTR newValue)
	{
		static BYTE parms[] = VTS_BSTR ;
		InvokeHelper(0xa, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	CString get_Name()
	{
		CString result;
		InvokeHelper(0x14, DISPATCH_PROPERTYGET, VT_BSTR, (void*)&result, NULL);
		return result;
	}
	void put_Name(LPCTSTR newValue)
	{
		static BYTE parms[] = VTS_BSTR ;
		InvokeHelper(0x14, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	CString get_AID()
	{
		CString result;
		InvokeHelper(0x1e, DISPATCH_PROPERTYGET, VT_BSTR, (void*)&result, NULL);
		return result;
	}
	void put_AID(LPCTSTR newValue)
	{
		static BYTE parms[] = VTS_BSTR ;
		InvokeHelper(0x1e, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	VARIANT GetHandle()
	{
		VARIANT result;
		InvokeHelper(0x271a, DISPATCH_METHOD, VT_VARIANT, (void*)&result, NULL);
		return result;
	}
	long InsertMenuItem(long nIndex, LPDISPATCH ToolBoxItem)
	{
		long result;
		static BYTE parms[] = VTS_I4 VTS_DISPATCH ;
		InvokeHelper(0x277e, DISPATCH_METHOD, VT_I4, (void*)&result, parms, nIndex, ToolBoxItem);
		return result;
	}
	LPDISPATCH GetMenuItem(long nIndex)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x2788, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, nIndex);
		return result;
	}
	BOOL DeleteMenuItem(long nIndex)
	{
		BOOL result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x2792, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, nIndex);
		return result;
	}
	long GetMenuItemIndex(LPCTSTR UID)
	{
		long result;
		static BYTE parms[] = VTS_BSTR ;
		InvokeHelper(0x279c, DISPATCH_METHOD, VT_I4, (void*)&result, parms, UID);
		return result;
	}

	// IXHncToolBoxItemMenu 속성
public:

};
