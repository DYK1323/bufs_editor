// 컴퓨터에서 형식 라이브러리 마법사의 [클래스 추가]를 사용하여 생성한 IDispatch 래퍼 클래스입니다.

////#import "G:\\Source\\HOffice8\\Build\\HwpDebug\\HwpObject.tlb" no_namespace
// CDHwpAction 래퍼 클래스

class CDHwpAction : public COleDispatchDriver
{
public:
	CDHwpAction(){} // COleDispatchDriver 기본 생성자를 호출합니다.
	CDHwpAction(LPDISPATCH pDispatch) : COleDispatchDriver(pDispatch) {}
	CDHwpAction(const CDHwpAction& dispatchSrc) : COleDispatchDriver(dispatchSrc) {}

	// 특성
public:

	// 작업
public:


	// IDHwpAction 메서드
public:
	CString get_ActID()
	{
		CString result;
		InvokeHelper(0x1, DISPATCH_PROPERTYGET, VT_BSTR, (void*)&result, NULL);
		return result;
	}
	CString get_SetID()
	{
		CString result;
		InvokeHelper(0x2, DISPATCH_PROPERTYGET, VT_BSTR, (void*)&result, NULL);
		return result;
	}
	long GetDefault(LPDISPATCH param)
	{
		long result;
		static BYTE parms[] = VTS_DISPATCH ;
		InvokeHelper(0x3a98, DISPATCH_METHOD, VT_I4, (void*)&result, parms, param);
		return result;
	}
	LPDISPATCH CreateSet()
	{
		LPDISPATCH result;
		InvokeHelper(0x3a99, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, NULL);
		return result;
	}
	BOOL Execute(LPDISPATCH param)
	{
		BOOL result;
		static BYTE parms[] = VTS_DISPATCH ;
		InvokeHelper(0x3a9a, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, param);
		return result;
	}
	long PopupDialog(LPDISPATCH param)
	{
		long result;
		static BYTE parms[] = VTS_DISPATCH ;
		InvokeHelper(0x3a9b, DISPATCH_METHOD, VT_I4, (void*)&result, parms, param);
		return result;
	}
	long Run()
	{
		long result;
		InvokeHelper(0x3a9c, DISPATCH_METHOD, VT_I4, (void*)&result, NULL);
		return result;
	}

	// IDHwpAction 속성
public:

};
