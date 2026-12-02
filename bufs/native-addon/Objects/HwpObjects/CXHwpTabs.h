// 컴퓨터에서 형식 라이브러리 마법사의 [클래스 추가]를 사용하여 생성한 IDispatch 래퍼 클래스입니다.

////#import "G:\\Source\\HOffice8\\Build\\HwpDebug\\HwpObject.tlb" no_namespace
// CXHwpTabs 래퍼 클래스

class CXHwpTabs : public COleDispatchDriver
{
public:
	CXHwpTabs(){} // COleDispatchDriver 기본 생성자를 호출합니다.
	CXHwpTabs(LPDISPATCH pDispatch) : COleDispatchDriver(pDispatch) {}
	CXHwpTabs(const CXHwpTabs& dispatchSrc) : COleDispatchDriver(dispatchSrc) {}

	// 특성
public:

	// 작업
public:


	// IXHwpTabs 메서드
public:
	long get_Count()
	{
		long result;
		InvokeHelper(0x1, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	LPDISPATCH get_Item(long index)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x2, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, parms, index);
		return result;
	}
	LPDISPATCH Add()
	{
		LPDISPATCH result;
		InvokeHelper(0x3a98, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, NULL);
		return result;
	}
	BOOL Close(BOOL isDirty)
	{
		BOOL result;
		static BYTE parms[] = VTS_BOOL ;
		InvokeHelper(0x3a99, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, isDirty);
		return result;
	}

	// IXHwpTabs 속성
public:

};
