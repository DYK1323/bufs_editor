// 컴퓨터에서 형식 라이브러리 마법사의 [클래스 추가]를 사용하여 생성한 IDispatch 래퍼 클래스입니다.

////#import "G:\\Source\\HOffice8\\Build\\HwpDebug\\HwpObject.tlb" no_namespace
// CDHwpParameterSet 래퍼 클래스

class CDHwpParameterSet : public COleDispatchDriver
{
public:
	CDHwpParameterSet(){} // COleDispatchDriver 기본 생성자를 호출합니다.
	CDHwpParameterSet(LPDISPATCH pDispatch) : COleDispatchDriver(pDispatch) {}
	CDHwpParameterSet(const CDHwpParameterSet& dispatchSrc) : COleDispatchDriver(dispatchSrc) {}

	// 특성
public:

	// 작업
public:


	// IDHwpParameterSet 메서드
public:
	long get_Count()
	{
		long result;
		InvokeHelper(0x1, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	BOOL get_IsSet()
	{
		BOOL result;
		InvokeHelper(0x2, DISPATCH_PROPERTYGET, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	CString get_SetID()
	{
		CString result;
		InvokeHelper(0x3, DISPATCH_PROPERTYGET, VT_BSTR, (void*)&result, NULL);
		return result;
	}
	LPDISPATCH Clone()
	{
		LPDISPATCH result;
		InvokeHelper(0x3a98, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, NULL);
		return result;
	}
	LPDISPATCH CreateItemArray(LPCTSTR itemid, long Count)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_BSTR VTS_I4 ;
		InvokeHelper(0x3a99, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, itemid, Count);
		return result;
	}
	LPDISPATCH CreateItemSet(LPCTSTR itemid, LPCTSTR SetID)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_BSTR VTS_BSTR ;
		InvokeHelper(0x3a9a, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, itemid, SetID);
		return result;
	}
	void GetIntersection(LPDISPATCH srcset)
	{
		static BYTE parms[] = VTS_DISPATCH ;
		InvokeHelper(0x3a9b, DISPATCH_METHOD, VT_EMPTY, NULL, parms, srcset);
	}
	BOOL IsEquivalent(LPDISPATCH srcset)
	{
		BOOL result;
		static BYTE parms[] = VTS_DISPATCH ;
		InvokeHelper(0x3a9c, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, srcset);
		return result;
	}
	VARIANT Item(LPCTSTR itemid)
	{
		VARIANT result;
		static BYTE parms[] = VTS_BSTR ;
		InvokeHelper(0x3a9d, DISPATCH_METHOD, VT_VARIANT, (void*)&result, parms, itemid);
		return result;
	}
	BOOL ItemExist(LPCTSTR itemid)
	{
		BOOL result;
		static BYTE parms[] = VTS_BSTR ;
		InvokeHelper(0x3a9e, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, itemid);
		return result;
	}
	BOOL Merge(LPDISPATCH srcset)
	{
		BOOL result;
		static BYTE parms[] = VTS_DISPATCH ;
		InvokeHelper(0x3a9f, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, srcset);
		return result;
	}
	void RemoveAll(LPCTSTR SetID)
	{
		static BYTE parms[] = VTS_BSTR ;
		InvokeHelper(0x3aa0, DISPATCH_METHOD, VT_EMPTY, NULL, parms, SetID);
	}
	void RemoveItem(LPCTSTR itemid)
	{
		static BYTE parms[] = VTS_BSTR ;
		InvokeHelper(0x3aa1, DISPATCH_METHOD, VT_EMPTY, NULL, parms, itemid);
	}
	void SetItem(LPCTSTR itemid, VARIANT& newVal)
	{
		static BYTE parms[] = VTS_BSTR VTS_VARIANT ;
		InvokeHelper(0x3aa2, DISPATCH_METHOD, VT_EMPTY, NULL, parms, itemid, &newVal);
	}

	// IDHwpParameterSet 속성
public:

};
