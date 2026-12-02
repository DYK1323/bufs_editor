// 컴퓨터에서 형식 라이브러리 마법사의 [클래스 추가]를 사용하여 생성한 IDispatch 래퍼 클래스입니다.

////#import "G:\\Source\\HOffice8\\Build\\HwpDebug\\HwpObject.tlb" no_namespace
// CDIHwpObjectEvents 래퍼 클래스

class CDIHwpObjectEvents : public COleDispatchDriver
{
public:
	CDIHwpObjectEvents(){} // COleDispatchDriver 기본 생성자를 호출합니다.
	CDIHwpObjectEvents(LPDISPATCH pDispatch) : COleDispatchDriver(pDispatch) {}
	CDIHwpObjectEvents(const CDIHwpObjectEvents& dispatchSrc) : COleDispatchDriver(dispatchSrc) {}

	// 특성
public:

	// 작업
public:


	// _DIHwpObjectEvents 메서드
public:
	void Quit()
	{
		InvokeHelper(0x1, DISPATCH_METHOD, VT_EMPTY, NULL, NULL);
	}
	void CreateXHwpWindow()
	{
		InvokeHelper(0x2, DISPATCH_METHOD, VT_EMPTY, NULL, NULL);
	}
	void CloseXHwpWindow()
	{
		InvokeHelper(0x3, DISPATCH_METHOD, VT_EMPTY, NULL, NULL);
	}
	void NewDocument(long newVal)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x4, DISPATCH_METHOD, VT_EMPTY, NULL, parms, newVal);
	}
	void DocumentBeforeClose(long newVal)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x5, DISPATCH_METHOD, VT_EMPTY, NULL, parms, newVal);
	}
	void DocumentBeforeOpen(long newVal)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x6, DISPATCH_METHOD, VT_EMPTY, NULL, parms, newVal);
	}
	void DocumentAfterOpen(long newVal)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x7, DISPATCH_METHOD, VT_EMPTY, NULL, parms, newVal);
	}
	void DocumentBeforeSave(long newVal)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x8, DISPATCH_METHOD, VT_EMPTY, NULL, parms, newVal);
	}
	void DocumentAfterSave(long newVal)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x9, DISPATCH_METHOD, VT_EMPTY, NULL, parms, newVal);
	}
	void DocumentAfterClose(long newVal)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0xa, DISPATCH_METHOD, VT_EMPTY, NULL, parms, newVal);
	}
	void DocumentChange(long newVal)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0xb, DISPATCH_METHOD, VT_EMPTY, NULL, parms, newVal);
	}

	// _DIHwpObjectEvents 속성
public:

};
