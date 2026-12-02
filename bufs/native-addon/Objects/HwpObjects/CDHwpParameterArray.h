// 컴퓨터에서 형식 라이브러리 마법사의 [클래스 추가]를 사용하여 생성한 IDispatch 래퍼 클래스입니다.

////#import "G:\\Source\\HOffice8\\Build\\HwpDebug\\HwpObject.tlb" no_namespace
// CDHwpParameterArray 래퍼 클래스

class CDHwpParameterArray : public COleDispatchDriver
{
public:
	CDHwpParameterArray(){} // COleDispatchDriver 기본 생성자를 호출합니다.
	CDHwpParameterArray(LPDISPATCH pDispatch) : COleDispatchDriver(pDispatch) {}
	CDHwpParameterArray(const CDHwpParameterArray& dispatchSrc) : COleDispatchDriver(dispatchSrc) {}

	// 특성
public:

	// 작업
public:


	// IDHwpParameterArray 메서드
public:
	long get_Count()
	{
		long result;
		InvokeHelper(0x1, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	void put_Count(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x1, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	BOOL get_IsSet()
	{
		BOOL result;
		InvokeHelper(0x2, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	LPDISPATCH Clone()
	{
		LPDISPATCH result;
		InvokeHelper(0x3a98, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, NULL);
		return result;
	}
	void Copy(LPDISPATCH srcarray)
	{
		static BYTE parms[] = VTS_DISPATCH ;
		InvokeHelper(0x3a99, DISPATCH_METHOD, VT_EMPTY, NULL, parms, srcarray);
	}
	VARIANT Item(long index)
	{
		VARIANT result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x3a9a, DISPATCH_METHOD, VT_VARIANT, (void*)&result, parms, index);
		return result;
	}
	void SetItem(long index, VARIANT& newVal)
	{
		static BYTE parms[] = VTS_I4 VTS_VARIANT ;
		InvokeHelper(0x3a9b, DISPATCH_METHOD, VT_EMPTY, NULL, parms, index, &newVal);
	}

	// IDHwpParameterArray 속성
public:

};
