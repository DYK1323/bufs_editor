// 컴퓨터에서 형식 라이브러리 마법사의 [클래스 추가]를 사용하여 생성한 IDispatch 래퍼 클래스입니다.

////#import "G:\\Source\\HOffice8\\Build\\HwpDebug\\HwpObject.tlb" no_namespace
// CXHwpDocuments 래퍼 클래스

class CXHwpDocuments : public COleDispatchDriver
{
public:
	CXHwpDocuments(){} // COleDispatchDriver 기본 생성자를 호출합니다.
	CXHwpDocuments(LPDISPATCH pDispatch) : COleDispatchDriver(pDispatch) {}
	CXHwpDocuments(const CXHwpDocuments& dispatchSrc) : COleDispatchDriver(dispatchSrc) {}

	// 특성
public:

	// 작업
public:


	// IXHwpDocuments 메서드
public:
	LPDISPATCH get_Application()
	{
		LPDISPATCH result;
		InvokeHelper(0x1, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, NULL);
		return result;
	}
	LPDISPATCH get_Item(long index)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0xb, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, parms, index);
		return result;
	}
	long get_Count()
	{
		long result;
		InvokeHelper(0xc, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	LPDISPATCH get_Active_XHwpDocument()
	{
		LPDISPATCH result;
		InvokeHelper(0xd, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, NULL);
		return result;
	}
	LPDISPATCH Add(BOOL isTab)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_BOOL ;
		InvokeHelper(0x3a98, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, isTab);
		return result;
	}
	void Close(BOOL isDirty)
	{
		static BYTE parms[] = VTS_BOOL ;
		InvokeHelper(0x3a99, DISPATCH_METHOD, VT_EMPTY, NULL, parms, isDirty);
	}
	LPDISPATCH FindItem(long lDocID)
	{
		LPDISPATCH result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x3a9a, DISPATCH_METHOD, VT_DISPATCH, (void*)&result, parms, lDocID);
		return result;
	}
	void _AddDocument(VARIANT& frame, VARIANT& docment)
	{
		static BYTE parms[] = VTS_VARIANT VTS_VARIANT ;
		InvokeHelper(0x3a9b, DISPATCH_METHOD, VT_EMPTY, NULL, parms, &frame, &docment);
	}
	void _RemoveDocument(VARIANT& docment)
	{
		static BYTE parms[] = VTS_VARIANT ;
		InvokeHelper(0x3a9c, DISPATCH_METHOD, VT_EMPTY, NULL, parms, &docment);
	}

	// IXHwpDocuments 속성
public:

};
