// 컴퓨터에서 형식 라이브러리 마법사의 [클래스 추가]를 사용하여 생성한 IDispatch 래퍼 클래스입니다.

////#import "G:\\Source\\HOffice8\\Build\\HwpDebug\\HwpObject.tlb" no_namespace
// CHXMLSchema 래퍼 클래스

class CHXMLSchema : public COleDispatchDriver
{
public:
	CHXMLSchema(){} // COleDispatchDriver 기본 생성자를 호출합니다.
	CHXMLSchema(LPDISPATCH pDispatch) : COleDispatchDriver(pDispatch) {}
	CHXMLSchema(const CHXMLSchema& dispatchSrc) : COleDispatchDriver(dispatchSrc) {}

	// 특성
public:

	// 작업
public:


	// HXMLSchema 메서드
public:
	LPDISPATCH get_HSet()
	{
		LPDISPATCH result;
		InvokeHelper(0x1, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, NULL);
		return result;
	}
	void put_HSet(LPDISPATCH newValue)
	{
		static BYTE parms[] = VTS_DISPATCH ;
		InvokeHelper(0x1, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	void CreateItemArray(LPCTSTR wszItemName, long pVal)
	{
		static BYTE parms[] = VTS_BSTR VTS_I4 ;
		InvokeHelper(0x3a98, DISPATCH_METHOD, VT_EMPTY, NULL, parms, wszItemName, pVal);
	}
	CString get_TemplateName()
	{
		CString result;
		InvokeHelper(0x7020, DISPATCH_PROPERTYGET, VT_BSTR, (void*)&result, NULL);
		return result;
	}
	void put_TemplateName(LPCTSTR newValue)
	{
		static BYTE parms[] = VTS_BSTR ;
		InvokeHelper(0x7020, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	CString get_SchemaFileName()
	{
		CString result;
		InvokeHelper(0x7021, DISPATCH_PROPERTYGET, VT_BSTR, (void*)&result, NULL);
		return result;
	}
	void put_SchemaFileName(LPCTSTR newValue)
	{
		static BYTE parms[] = VTS_BSTR ;
		InvokeHelper(0x7021, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	CString get_TemplateFileName()
	{
		CString result;
		InvokeHelper(0x7022, DISPATCH_PROPERTYGET, VT_BSTR, (void*)&result, NULL);
		return result;
	}
	void put_TemplateFileName(LPCTSTR newValue)
	{
		static BYTE parms[] = VTS_BSTR ;
		InvokeHelper(0x7022, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	CString get_HwpFileName()
	{
		CString result;
		InvokeHelper(0x7023, DISPATCH_PROPERTYGET, VT_BSTR, (void*)&result, NULL);
		return result;
	}
	void put_HwpFileName(LPCTSTR newValue)
	{
		static BYTE parms[] = VTS_BSTR ;
		InvokeHelper(0x7023, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}

	// HXMLSchema 속성
public:

};
