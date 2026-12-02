// 컴퓨터에서 형식 라이브러리 마법사의 [클래스 추가]를 사용하여 생성한 IDispatch 래퍼 클래스입니다.

////#import "F:\\Source\\HOffice8_win7\\Build\\commondebug\\HncObject.tlb" no_namespace
// CXHncToolBoxLayout 래퍼 클래스

class CXHncToolBoxLayout : public COleDispatchDriver
{
public:
	CXHncToolBoxLayout(){} // COleDispatchDriver 기본 생성자를 호출합니다.
	CXHncToolBoxLayout(LPDISPATCH pDispatch) : COleDispatchDriver(pDispatch) {}
	CXHncToolBoxLayout(const CXHncToolBoxLayout& dispatchSrc) : COleDispatchDriver(dispatchSrc) {}

	// 특성
public:

	// 작업
public:


	// IXHncToolBoxLayout 메서드
public:
	long get_Level()
	{
		long result;
		InvokeHelper(0x14, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	void put_Level(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x14, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	long get_GroupCount()
	{
		long result;
		InvokeHelper(0x28, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	LPDISPATCH InsertGroup(long nIndex, LPCTSTR UID, long Type, long RowCount, long ColumnCount)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_I4 VTS_BSTR VTS_I4 VTS_I4 VTS_I4 ;
		InvokeHelper(0x271a, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, nIndex, UID, Type, RowCount, ColumnCount);
		return result;
	}
	LPDISPATCH GetGroup(long nIndex)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x2724, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, nIndex);
		return result;
	}
	BOOL DeleteGroup(long nIndex)
	{
		BOOL result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x272e, DISPATCH_METHOD, VT_BOOL, (void*)&result, parms, nIndex);
		return result;
	}
	long GetGroupIndex(LPCTSTR UID)
	{
		long result;
		static BYTE parms[] = VTS_BSTR ;
		InvokeHelper(0x2738, DISPATCH_METHOD, VT_I4, (void*)&result, parms, UID);
		return result;
	}

	// IXHncToolBoxLayout 속성
public:

};
