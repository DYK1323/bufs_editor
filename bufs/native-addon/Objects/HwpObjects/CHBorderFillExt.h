// 컴퓨터에서 형식 라이브러리 마법사의 [클래스 추가]를 사용하여 생성한 IDispatch 래퍼 클래스입니다.

////#import "G:\\Source\\HOffice8\\Build\\HwpDebug\\HwpObject.tlb" no_namespace
// CHBorderFillExt 래퍼 클래스

class CHBorderFillExt : public COleDispatchDriver
{
public:
	CHBorderFillExt(){} // COleDispatchDriver 기본 생성자를 호출합니다.
	CHBorderFillExt(LPDISPATCH pDispatch) : COleDispatchDriver(pDispatch) {}
	CHBorderFillExt(const CHBorderFillExt& dispatchSrc) : COleDispatchDriver(dispatchSrc) {}

	// 특성
public:

	// 작업
public:


	// HBorderFillExt 메서드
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
	unsigned short get_TypeHorz()
	{
		unsigned short result;
		InvokeHelper(0x4283, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_TypeHorz(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0x4283, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_TypeVert()
	{
		unsigned short result;
		InvokeHelper(0x4284, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_TypeVert(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0x4284, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_WidthHorz()
	{
		unsigned short result;
		InvokeHelper(0x4285, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_WidthHorz(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0x4285, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_WidthVert()
	{
		unsigned short result;
		InvokeHelper(0x4286, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_WidthVert(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0x4286, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned long get_ColorHorz()
	{
		unsigned long result;
		InvokeHelper(0x4287, DISPATCH_PROPERTYGET, VT_UI4, (void*)&result, NULL);
		return result;
	}
	void put_ColorHorz(unsigned long newValue)
	{
		static BYTE parms[] = VTS_UI4 ;
		InvokeHelper(0x4287, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned long get_ColorVert()
	{
		unsigned long result;
		InvokeHelper(0x4288, DISPATCH_PROPERTYGET, VT_UI4, (void*)&result, NULL);
		return result;
	}
	void put_ColorVert(unsigned long newValue)
	{
		static BYTE parms[] = VTS_UI4 ;
		InvokeHelper(0x4288, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}

	// HBorderFillExt 속성
public:

};
