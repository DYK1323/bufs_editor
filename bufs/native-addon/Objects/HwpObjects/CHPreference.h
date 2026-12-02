// 컴퓨터에서 형식 라이브러리 마법사의 [클래스 추가]를 사용하여 생성한 IDispatch 래퍼 클래스입니다.

////#import "G:\\Source\\HOffice8\\Build\\HwpDebug\\HwpObject.tlb" no_namespace
// CHPreference 래퍼 클래스

class CHPreference : public COleDispatchDriver
{
public:
	CHPreference(){} // COleDispatchDriver 기본 생성자를 호출합니다.
	CHPreference(LPDISPATCH pDispatch) : COleDispatchDriver(pDispatch) {}
	CHPreference(const CHPreference& dispatchSrc) : COleDispatchDriver(dispatchSrc) {}

	// 특성
public:

	// 작업
public:


	// HPreference 메서드
public:
	LPDISPATCH get_HSet()
	{
		LPDISPATCH result;
		InvokeHelper(0x1, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, NULL);
		return result;
	}
	void put_HSet(LPDISPATCH newValue)
	{
		static BYTE parms[] = VTS_DISPATCH ;
		InvokeHelper(0x1, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	void CreateItemArray(LPCTSTR wszItemName, long pVal)
	{
		static BYTE parms[] = VTS_BSTR VTS_I4 ;
		InvokeHelper(0x3a98, DISPATCH_METHOD, VT_EMPTY, NULL, parms, wszItemName, pVal);
	}
	long get_ShowSinglePage()
	{
		long result;
		InvokeHelper(0x701f, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	void put_ShowSinglePage(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x701f, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_ApplyLinkAttr()
	{
		unsigned short result;
		InvokeHelper(0x7020, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_ApplyLinkAttr(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0x7020, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_ApplyForbidden()
	{
		unsigned short result;
		InvokeHelper(0x7021, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_ApplyForbidden(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0x7021, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	CString get_StartForbiddenStr()
	{
		CString result;
		InvokeHelper(0x7022, DISPATCH_PROPERTYGET, VT_BSTR, (void*)&result, NULL);
		return result;
	}
	void put_StartForbiddenStr(LPCTSTR newValue)
	{
		static BYTE parms[] = VTS_BSTR ;
		InvokeHelper(0x7022, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	CString get_EndForbiddenStr()
	{
		CString result;
		InvokeHelper(0x7023, DISPATCH_PROPERTYGET, VT_BSTR, (void*)&result, NULL);
		return result;
	}
	void put_EndForbiddenStr(LPCTSTR newValue)
	{
		static BYTE parms[] = VTS_BSTR ;
		InvokeHelper(0x7023, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}

	// HPreference 속성
public:

};
