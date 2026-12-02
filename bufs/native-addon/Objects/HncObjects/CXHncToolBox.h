// 컴퓨터에서 형식 라이브러리 마법사의 [클래스 추가]를 사용하여 생성한 IDispatch 래퍼 클래스입니다.

////#import "F:\\Source\\HOffice8_win7\\Build\\commondebug\\HncObject.tlb" no_namespace
// CXHncToolBox 래퍼 클래스

class CXHncToolBox : public COleDispatchDriver
{
public:
	CXHncToolBox(){} // COleDispatchDriver 기본 생성자를 호출합니다.
	CXHncToolBox(LPDISPATCH pDispatch) : COleDispatchDriver(pDispatch) {}
	CXHncToolBox(const CXHncToolBox& dispatchSrc) : COleDispatchDriver(dispatchSrc) {}

	// 특성
public:

	// 작업
public:


	// IXHncToolBox 메서드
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
	long get_LayoutCount()
	{
		long result;
		InvokeHelper(0x28, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	LPDISPATCH InsertLayout(long nIndex, long nLevel)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_I4 VTS_I4 ;
		InvokeHelper(0x271a, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, nIndex, nLevel);
		return result;
	}
	LPDISPATCH GetLayout(long nIndex)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x2724, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, nIndex);
		return result;
	}
	BOOL DeleteLayout(long nIndex)
	{
		BOOL result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x272e, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, nIndex);
		return result;
	}

	// IXHncToolBox 속성
public:

};
