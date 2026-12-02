// 컴퓨터에서 형식 라이브러리 마법사의 [클래스 추가]를 사용하여 생성한 IDispatch 래퍼 클래스입니다.

////#import "F:\\Source\\HOffice8_win7\\Build\\commondebug\\HncObject.tlb" no_namespace
// CXHncToolBoxTab 래퍼 클래스

class CXHncToolBoxTab : public COleDispatchDriver
{
public:
	CXHncToolBoxTab(){} // COleDispatchDriver 기본 생성자를 호출합니다.
	CXHncToolBoxTab(LPDISPATCH pDispatch) : COleDispatchDriver(pDispatch) {}
	CXHncToolBoxTab(const CXHncToolBoxTab& dispatchSrc) : COleDispatchDriver(dispatchSrc) {}

	// 특성
public:

	// 작업
public:


	// IXHncToolBoxTab 메서드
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
	long get_NormalTabIndex()
	{
		long result;
		InvokeHelper(0x1e, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	void put_NormalTabIndex(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x1e, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	long get_ToolBoxCount()
	{
		long result;
		InvokeHelper(0x28, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	LPDISPATCH InsertToolBox(long nIndex, LPCTSTR UID, LPCTSTR Name)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_I4 VTS_BSTR VTS_BSTR ;
		InvokeHelper(0x271a, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, nIndex, UID, Name);
		return result;
	}
	LPDISPATCH GetToolBox(long nIndex)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x2724, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, nIndex);
		return result;
	}
	BOOL DeleteToolBox(long nIndex)
	{
		BOOL result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x272e, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, nIndex);
		return result;
	}
	long GetToolBoxIndex(LPCTSTR UID)
	{
		long result;
		static BYTE parms[] = VTS_BSTR ;
		InvokeHelper(0x2738, DISPATCH_METHOD, VT_I4, (void*)&result, parms, UID);
		return result;
	}

	// IXHncToolBoxTab 속성
public:

};
