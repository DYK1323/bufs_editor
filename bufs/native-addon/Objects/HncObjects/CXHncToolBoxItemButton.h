// 컴퓨터에서 형식 라이브러리 마법사의 [클래스 추가]를 사용하여 생성한 IDispatch 래퍼 클래스입니다.

////#import "F:\\Source\\HOffice8_win7\\Build\\commondebug\\HncObject.tlb" no_namespace
// CXHncToolBoxItemButton 래퍼 클래스

class CXHncToolBoxItemButton : public COleDispatchDriver
{
public:
	CXHncToolBoxItemButton(){} // COleDispatchDriver 기본 생성자를 호출합니다.
	CXHncToolBoxItemButton(LPDISPATCH pDispatch) : COleDispatchDriver(pDispatch) {}
	CXHncToolBoxItemButton(const CXHncToolBoxItemButton& dispatchSrc) : COleDispatchDriver(dispatchSrc) {}

	// 특성
public:

	// 작업
public:


	// IXHncToolBoxItemButton 메서드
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

	// IXHncToolBoxItemButton 속성
public:

};
