// 컴퓨터에서 형식 라이브러리 마법사의 [클래스 추가]를 사용하여 생성한 IDispatch 래퍼 클래스입니다.

////#import "F:\\Source\\HOffice8_win7\\Build\\commondebug\\HncObject.tlb" no_namespace
// CXHncToolBoxItemComboBox 래퍼 클래스

class CXHncToolBoxItemComboBox : public COleDispatchDriver
{
public:
	CXHncToolBoxItemComboBox(){} // COleDispatchDriver 기본 생성자를 호출합니다.
	CXHncToolBoxItemComboBox(LPDISPATCH pDispatch) : COleDispatchDriver(pDispatch) {}
	CXHncToolBoxItemComboBox(const CXHncToolBoxItemComboBox& dispatchSrc) : COleDispatchDriver(dispatchSrc) {}

	// 특성
public:

	// 작업
public:


	// IXHncToolBoxItemComboBox 메서드
public:
	CString get_UID()
	{
		CString result;
		InvokeHelper(0xa, DISPATCH_PROPERTYGET, VT_BSTR, (void*)&result, NULL);
		return result;
	}
	void put_UID(LPCTSTR newValue)
	{
		static BYTE parms[] = VTS_BSTR ;
		InvokeHelper(0xa, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	CString get_Name()
	{
		CString result;
		InvokeHelper(0x14, DISPATCH_PROPERTYGET, VT_BSTR, (void*)&result, NULL);
		return result;
	}
	void put_Name(LPCTSTR newValue)
	{
		static BYTE parms[] = VTS_BSTR ;
		InvokeHelper(0x14, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	CString get_AID()
	{
		CString result;
		InvokeHelper(0x1e, DISPATCH_PROPERTYGET, VT_BSTR, (void*)&result, NULL);
		return result;
	}
	void put_AID(LPCTSTR newValue)
	{
		static BYTE parms[] = VTS_BSTR ;
		InvokeHelper(0x1e, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	VARIANT GetHandle()
	{
		VARIANT result;
		InvokeHelper(0x271a, DISPATCH_METHOD, VT_VARIANT, (void*)&result, NULL);
		return result;
	}
	long get_Width()
	{
		long result;
		InvokeHelper(0x130, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	long get_Height()
	{
		long result;
		InvokeHelper(0x131, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	long get_Count()
	{
		long result;
		InvokeHelper(0x132, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	long get_CurSel()
	{
		long result;
		InvokeHelper(0x133, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	long get_DroppedWidth()
	{
		long result;
		InvokeHelper(0x134, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	long get_DroppedHeight()
	{
		long result;
		InvokeHelper(0x135, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	long get_Enabled()
	{
		long result;
		InvokeHelper(0x136, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	long get_TopIndex()
	{
		long result;
		InvokeHelper(0x137, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	void put_Width(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x130, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	void put_Height(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x131, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	void put_CurSel(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x133, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	void put_DroppedWidth(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x134, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	void put_Enabled(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x136, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	void put_TopIndex(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x137, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	void AddString(LPCTSTR strAddString)
	{
		static BYTE parms[] = VTS_BSTR ;
		InvokeHelper(0x283e, DISPATCH_METHOD, VT_EMPTY, NULL, parms, strAddString);
	}
	void SelectString(long lStartAfter, LPCTSTR strSelectString)
	{
		static BYTE parms[] = VTS_I4 VTS_BSTR ;
		InvokeHelper(0x283f, DISPATCH_METHOD, VT_EMPTY, NULL, parms, lStartAfter, strSelectString);
	}
	long FindString(long lStartAfter, LPCTSTR strFindString)
	{
		long result;
		static BYTE parms[] = VTS_I4 VTS_BSTR ;
		InvokeHelper(0x2840, DISPATCH_METHOD, VT_I4, (void*)&result, parms, lStartAfter, strFindString);
		return result;
	}
	CString GetLBText(long lIndex)
	{
		CString result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x2841, DISPATCH_METHOD, VT_BSTR, (void*)&result, parms, lIndex);
		return result;
	}
	void InsertItem(long lIndex, LPCTSTR strInsertString)
	{
		static BYTE parms[] = VTS_I4 VTS_BSTR ;
		InvokeHelper(0x2842, DISPATCH_METHOD, VT_EMPTY, NULL, parms, lIndex, strInsertString);
	}
	void DeleteItem(long lIndex)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x2843, DISPATCH_METHOD, VT_EMPTY, NULL, parms, lIndex);
	}
	void ResetContent()
	{
		InvokeHelper(0x2844, DISPATCH_METHOD, VT_EMPTY, NULL, NULL);
	}
	void ShowDropDown()
	{
		InvokeHelper(0x2845, DISPATCH_METHOD, VT_EMPTY, NULL, NULL);
	}
	long GetStyle()
	{
		long result;
		InvokeHelper(0x2846, DISPATCH_METHOD, VT_I4, (void*)&result, NULL);
		return result;
	}
	void ModifyStyle(long remove, long add)
	{
		static BYTE parms[] = VTS_I4 VTS_I4 ;
		InvokeHelper(0x2847, DISPATCH_METHOD, VT_EMPTY, NULL, parms, remove, add);
	}
	void LimitText(long lLimitChars)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x2848, DISPATCH_METHOD, VT_EMPTY, NULL, parms, lLimitChars);
	}
	long GetType()
	{
		long result;
		InvokeHelper(0x2849, DISPATCH_METHOD, VT_I4, (void*)&result, NULL);
		return result;
	}
	CString GetWindowText()
	{
		CString result;
		InvokeHelper(0x284a, DISPATCH_METHOD, VT_BSTR, (void*)&result, NULL);
		return result;
	}
	void SetWindowText(LPCTSTR strText)
	{
		static BYTE parms[] = VTS_BSTR ;
		InvokeHelper(0x284b, DISPATCH_METHOD, VT_EMPTY, NULL, parms, strText);
	}

	// IXHncToolBoxItemComboBox 속성
public:

};
