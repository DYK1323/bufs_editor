// 컴퓨터에서 형식 라이브러리 마법사의 [클래스 추가]를 사용하여 생성한 IDispatch 래퍼 클래스입니다.

////#import "F:\\Source\\HOffice8_win7\\Build\\HwpDebug\\HwpObject.tlb" no_namespace
// CXHwpToolbarComboBox 래퍼 클래스

class CXHwpToolbarComboBox : public COleDispatchDriver
{
public:
	CXHwpToolbarComboBox(){} // COleDispatchDriver 기본 생성자를 호출합니다.
	CXHwpToolbarComboBox(LPDISPATCH pDispatch) : COleDispatchDriver(pDispatch) {}
	CXHwpToolbarComboBox(const CXHwpToolbarComboBox& dispatchSrc) : COleDispatchDriver(dispatchSrc) {}

	// 특성
public:

	// 작업
public:


	// IXHwpToolbarComboBox 메서드
public:
	long get_Width()
	{
		long result;
		InvokeHelper(0xa, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	long get_Height()
	{
		long result;
		InvokeHelper(0x14, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	long get_Count()
	{
		long result;
		InvokeHelper(0x1e, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	long get_CurSel()
	{
		long result;
		InvokeHelper(0x28, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	long get_DroppedWidth()
	{
		long result;
		InvokeHelper(0x32, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	long get_DroppedHeight()
	{
		long result;
		InvokeHelper(0x3c, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	long get_Enabled()
	{
		long result;
		InvokeHelper(0x46, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	long get_TopIndex()
	{
		long result;
		InvokeHelper(0x50, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	void put_Width(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0xa, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	void put_Height(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x14, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	void put_CurSel(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x28, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	void put_DroppedWidth(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x32, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	void put_Enabled(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x46, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	void put_TopIndex(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x50, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	VARIANT GetHandle()
	{
		VARIANT result;
		InvokeHelper(0x3a98, DISPATCH_METHOD, VT_VARIANT, (void*)&result, NULL);
		return result;
	}
	CString GetActionName()
	{
		CString result;
		InvokeHelper(0x3a99, DISPATCH_METHOD, VT_BSTR, (void*)&result, NULL);
		return result;
	}
	void AddString(LPCTSTR strAddString)
	{
		static BYTE parms[] = VTS_BSTR ;
		InvokeHelper(0x3a9a, DISPATCH_METHOD, VT_EMPTY, NULL, parms, strAddString);
	}
	void SelectString(long lStartAfter, LPCTSTR strSelectString)
	{
		static BYTE parms[] = VTS_I4 VTS_BSTR ;
		InvokeHelper(0x3a9b, DISPATCH_METHOD, VT_EMPTY, NULL, parms, lStartAfter, strSelectString);
	}
	long FindString(long lStartAfter, LPCTSTR strFindString)
	{
		long result;
		static BYTE parms[] = VTS_I4 VTS_BSTR ;
		InvokeHelper(0x3a9c, DISPATCH_METHOD, VT_I4, (void*)&result, parms, lStartAfter, strFindString);
		return result;
	}
	CString GetLBText(long lIndex)
	{
		CString result;
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x3a9d, DISPATCH_METHOD, VT_BSTR, (void*)&result, parms, lIndex);
		return result;
	}
	void InsertItem(long lIndex, LPCTSTR strInsertString)
	{
		static BYTE parms[] = VTS_I4 VTS_BSTR ;
		InvokeHelper(0x3a9e, DISPATCH_METHOD, VT_EMPTY, NULL, parms, lIndex, strInsertString);
	}
	void DeleteItem(long lIndex)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x3a9f, DISPATCH_METHOD, VT_EMPTY, NULL, parms, lIndex);
	}
	void ResetContent()
	{
		InvokeHelper(0x3aa0, DISPATCH_METHOD, VT_EMPTY, NULL, NULL);
	}
	void ShowDropDown()
	{
		InvokeHelper(0x3aa1, DISPATCH_METHOD, VT_EMPTY, NULL, NULL);
	}
	long GetStyle()
	{
		long result;
		InvokeHelper(0x3aa2, DISPATCH_METHOD, VT_I4, (void*)&result, NULL);
		return result;
	}
	void ModifyStyle(long remove, long Add)
	{
		static BYTE parms[] = VTS_I4 VTS_I4 ;
		InvokeHelper(0x3aa3, DISPATCH_METHOD, VT_EMPTY, NULL, parms, remove, Add);
	}
	void LimitText(long lLimitChars)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x3aa4, DISPATCH_METHOD, VT_EMPTY, NULL, parms, lLimitChars);
	}
	long GetType()
	{
		long result;
		InvokeHelper(0x3aa5, DISPATCH_METHOD, VT_I4, (void*)&result, NULL);
		return result;
	}
	CString GetWindowText()
	{
		CString result;
		InvokeHelper(0x3aa6, DISPATCH_METHOD, VT_BSTR, (void*)&result, NULL);
		return result;
	}
	void SetWindowText(LPCTSTR strText)
	{
		static BYTE parms[] = VTS_BSTR ;
		InvokeHelper(0x3aa7, DISPATCH_METHOD, VT_EMPTY, NULL, parms, strText);
	}

	// IXHwpToolbarComboBox 속성
public:

};
