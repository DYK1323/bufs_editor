// 컴퓨터에서 형식 라이브러리 마법사의 [클래스 추가]를 사용하여 생성한 IDispatch 래퍼 클래스입니다.

////#import "G:\\Source\\HOffice8\\Build\\HwpDebug\\HwpObject.tlb" no_namespace
// CHMarkpenShape 래퍼 클래스

class CHMarkpenShape : public COleDispatchDriver
{
public:
	CHMarkpenShape(){} // COleDispatchDriver 기본 생성자를 호출합니다.
	CHMarkpenShape(LPDISPATCH pDispatch) : COleDispatchDriver(pDispatch) {}
	CHMarkpenShape(const CHMarkpenShape& dispatchSrc) : COleDispatchDriver(dispatchSrc) {}

	// 특성
public:

	// 작업
public:


	// HMarkpenShape 메서드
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
	unsigned long get_Color()
	{
		unsigned long result;
		InvokeHelper(0x401f, DISPATCH_PROPERTYGET, VT_UI4, (void*)&result, NULL);
		return result;
	}
	void put_Color(unsigned long newValue)
	{
		static BYTE parms[] = VTS_UI4 ;
		InvokeHelper(0x401f, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}

	// HMarkpenShape 속성
public:

};
