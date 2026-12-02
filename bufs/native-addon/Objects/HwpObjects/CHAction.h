// 컴퓨터에서 형식 라이브러리 마법사의 [클래스 추가]를 사용하여 생성한 IDispatch 래퍼 클래스입니다.

////#import "G:\\Source\\HOffice8\\Build\\HwpDebug\\HwpObject.tlb" no_namespace
// CHAction 래퍼 클래스

class CHAction : public COleDispatchDriver
{
public:
	CHAction(){} // COleDispatchDriver 기본 생성자를 호출합니다.
	CHAction(LPDISPATCH pDispatch) : COleDispatchDriver(pDispatch) {}
	CHAction(const CHAction& dispatchSrc) : COleDispatchDriver(dispatchSrc) {}

	// 특성
public:

	// 작업
public:


	// HAction 메서드
public:
	BOOL GetDefault(LPCTSTR actname, LPDISPATCH pVal)
	{
		BOOL result;
		static BYTE parms[] = VTS_BSTR VTS_DISPATCH ;
		InvokeHelper(0x3a98, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, actname, pVal);
		return result;
	}
	BOOL Execute(LPCTSTR actname, LPDISPATCH pVal)
	{
		BOOL result;
		static BYTE parms[] = VTS_BSTR VTS_DISPATCH ;
		InvokeHelper(0x3a99, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, actname, pVal);
		return result;
	}
	BOOL PopupDialog(LPCTSTR actname, LPDISPATCH pVal)
	{
		BOOL result;
		static BYTE parms[] = VTS_BSTR VTS_DISPATCH ;
		InvokeHelper(0x3a9a, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, actname, pVal);
		return result;
	}
	BOOL Run(LPCTSTR actname)
	{
		BOOL result;
		static BYTE parms[] = VTS_BSTR ;
		InvokeHelper(0x3a9b, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, actname);
		return result;
	}

	// HAction 속성
public:

};
