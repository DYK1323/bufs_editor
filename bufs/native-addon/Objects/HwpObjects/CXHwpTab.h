// 컴퓨터에서 형식 라이브러리 마법사의 [클래스 추가]를 사용하여 생성한 IDispatch 래퍼 클래스입니다.

////#import "G:\\Source\\HOffice8\\Build\\HwpDebug\\HwpObject.tlb" no_namespace
// CXHwpTab 래퍼 클래스

class CXHwpTab : public COleDispatchDriver
{
public:
	CXHwpTab(){} // COleDispatchDriver 기본 생성자를 호출합니다.
	CXHwpTab(LPDISPATCH pDispatch) : COleDispatchDriver(pDispatch) {}
	CXHwpTab(const CXHwpTab& dispatchSrc) : COleDispatchDriver(dispatchSrc) {}

	// 특성
public:

	// 작업
public:


	// IXHwpTab 메서드
public:
	void Close(BOOL isDirty)
	{
		static BYTE parms[] = VTS_BOOL ;
		InvokeHelper(0x3a98, DISPATCH_METHOD, VT_EMPTY, NULL, parms, isDirty);
	}

	// IXHwpTab 속성
public:

};
