// 컴퓨터에서 형식 라이브러리 마법사의 [클래스 추가]를 사용하여 생성한 IDispatch 래퍼 클래스입니다.

////#import "G:\\Source\\HOffice8\\Build\\HwpDebug\\HwpObject.tlb" no_namespace
// CHPageDef 래퍼 클래스

class CHPageDef : public COleDispatchDriver
{
public:
	CHPageDef(){} // COleDispatchDriver 기본 생성자를 호출합니다.
	CHPageDef(LPDISPATCH pDispatch) : COleDispatchDriver(pDispatch) {}
	CHPageDef(const CHPageDef& dispatchSrc) : COleDispatchDriver(dispatchSrc) {}

	// 특성
public:

	// 작업
public:


	// HPageDef 메서드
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
	long get_PaperWidth()
	{
		long result;
		InvokeHelper(0x4021, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	void put_PaperWidth(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x4021, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	long get_PaperHeight()
	{
		long result;
		InvokeHelper(0x4022, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	void put_PaperHeight(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x4022, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_Landscape()
	{
		unsigned short result;
		InvokeHelper(0x4023, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_Landscape(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0x4023, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	long get_LeftMargin()
	{
		long result;
		InvokeHelper(0x4024, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	void put_LeftMargin(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x4024, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	long get_RightMargin()
	{
		long result;
		InvokeHelper(0x4025, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	void put_RightMargin(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x4025, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	long get_TopMargin()
	{
		long result;
		InvokeHelper(0x4026, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	void put_TopMargin(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x4026, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	long get_BottomMargin()
	{
		long result;
		InvokeHelper(0x4027, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	void put_BottomMargin(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x4027, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	long get_HeaderLen()
	{
		long result;
		InvokeHelper(0x4028, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	void put_HeaderLen(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x4028, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	long get_FooterLen()
	{
		long result;
		InvokeHelper(0x4029, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	void put_FooterLen(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x4029, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	long get_GutterLen()
	{
		long result;
		InvokeHelper(0x402a, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	void put_GutterLen(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x402a, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_GutterType()
	{
		unsigned short result;
		InvokeHelper(0x402b, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_GutterType(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0x402b, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}

	// HPageDef 속성
public:

};
