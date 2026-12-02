// 컴퓨터에서 형식 라이브러리 마법사의 [클래스 추가]를 사용하여 생성한 IDispatch 래퍼 클래스입니다.

////#import "G:\\Source\\HOffice8\\Build\\HwpDebug\\HwpObject.tlb" no_namespace
// CHSet 래퍼 클래스

class CHSet : public COleDispatchDriver
{
public:
	CHSet(){} // COleDispatchDriver 기본 생성자를 호출합니다.
	CHSet(LPDISPATCH pDispatch) : COleDispatchDriver(pDispatch) {}
	CHSet(const CHSet& dispatchSrc) : COleDispatchDriver(dispatchSrc) {}

	// 특성
public:

	// 작업
public:


	// HSet 메서드
public:
	void SetItem(LPCTSTR itemid, VARIANT& newVal)
	{
		static BYTE parms[] = VTS_BSTR VTS_VARIANT ;
		InvokeHelper(0x3a98, DISPATCH_METHOD, VT_EMPTY, NULL, parms, itemid, &newVal);
	}

	// HSet 속성
public:

};
