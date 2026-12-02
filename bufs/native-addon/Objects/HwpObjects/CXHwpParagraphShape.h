// 컴퓨터에서 형식 라이브러리 마법사의 [클래스 추가]를 사용하여 생성한 IDispatch 래퍼 클래스입니다.

////#import "G:\\Source\\HOffice8\\Build\\HwpDebug\\HwpObject.tlb" no_namespace
// CXHwpParagraphShape 래퍼 클래스

class CXHwpParagraphShape : public COleDispatchDriver
{
public:
	CXHwpParagraphShape(){} // COleDispatchDriver 기본 생성자를 호출합니다.
	CXHwpParagraphShape(LPDISPATCH pDispatch) : COleDispatchDriver(pDispatch) {}
	CXHwpParagraphShape(const CXHwpParagraphShape& dispatchSrc) : COleDispatchDriver(dispatchSrc) {}

	// 특성
public:

	// 작업
public:


	// IXHwpParagraphShape 메서드
public:
	LPDISPATCH get_Application()
	{
		LPDISPATCH result;
		InvokeHelper(0x1, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, NULL);
		return result;
	}
	LPDISPATCH get_XHwpDocument()
	{
		LPDISPATCH result;
		InvokeHelper(0x2, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, NULL);
		return result;
	}
	long get_LeftMargin()
	{
		long result;
		InvokeHelper(0x3, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	void put_LeftMargin(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x3, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	long get_RightMargin()
	{
		long result;
		InvokeHelper(0x4, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	void put_RightMargin(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x4, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	long get_Indentation()
	{
		long result;
		InvokeHelper(0x5, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	void put_Indentation(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x5, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	long get_PrevSpacing()
	{
		long result;
		InvokeHelper(0x6, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	void put_PrevSpacing(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x6, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	long get_NextSpacing()
	{
		long result;
		InvokeHelper(0x7, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	void put_NextSpacing(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x7, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_LineSpacingType()
	{
		unsigned short result;
		InvokeHelper(0x8, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_LineSpacingType(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0x8, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	long get_LineSpacing()
	{
		long result;
		InvokeHelper(0x9, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	void put_LineSpacing(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x9, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_AlignType()
	{
		unsigned short result;
		InvokeHelper(0xa, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_AlignType(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0xa, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_BreakLatinWord()
	{
		unsigned short result;
		InvokeHelper(0xb, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_BreakLatinWord(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0xb, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_BreakNonLatinWord()
	{
		unsigned short result;
		InvokeHelper(0xc, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_BreakNonLatinWord(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0xc, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_SnapToGrid()
	{
		unsigned short result;
		InvokeHelper(0xd, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_SnapToGrid(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0xd, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_Condense()
	{
		unsigned short result;
		InvokeHelper(0xe, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_Condense(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0xe, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_WidowOrphan()
	{
		unsigned short result;
		InvokeHelper(0xf, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_WidowOrphan(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0xf, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_KeepWithNext()
	{
		unsigned short result;
		InvokeHelper(0x10, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_KeepWithNext(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0x10, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_KeepLinesTogether()
	{
		unsigned short result;
		InvokeHelper(0x11, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_KeepLinesTogether(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0x11, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_PagebreakBefore()
	{
		unsigned short result;
		InvokeHelper(0x12, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_PagebreakBefore(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0x12, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_TextAlignment()
	{
		unsigned short result;
		InvokeHelper(0x13, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_TextAlignment(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0x13, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_FontLineHeight()
	{
		unsigned short result;
		InvokeHelper(0x14, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_FontLineHeight(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0x14, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_HeadingType()
	{
		unsigned short result;
		InvokeHelper(0x15, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_HeadingType(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0x15, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_Level()
	{
		unsigned short result;
		InvokeHelper(0x16, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_Level(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0x16, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_BorderConnect()
	{
		unsigned short result;
		InvokeHelper(0x17, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_BorderConnect(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0x17, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_BorderText()
	{
		unsigned short result;
		InvokeHelper(0x18, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_BorderText(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0x18, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	long get_BorderOffsetLeft()
	{
		long result;
		InvokeHelper(0x19, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	void put_BorderOffsetLeft(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x19, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	long get_BorderOffsetRight()
	{
		long result;
		InvokeHelper(0x1a, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	void put_BorderOffsetRight(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x1a, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	long get_BorderOffsetTop()
	{
		long result;
		InvokeHelper(0x1b, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	void put_BorderOffsetTop(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x1b, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	long get_BorderOffsetBottom()
	{
		long result;
		InvokeHelper(0x1c, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	void put_BorderOffsetBottom(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x1c, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	void AlignJustify()
	{
		InvokeHelper(0x3a98, DISPATCH_METHOD, VT_EMPTY, NULL, NULL);
	}
	void AlignLeft()
	{
		InvokeHelper(0x3a99, DISPATCH_METHOD, VT_EMPTY, NULL, NULL);
	}
	void AlignCenter()
	{
		InvokeHelper(0x3a9a, DISPATCH_METHOD, VT_EMPTY, NULL, NULL);
	}
	void AlignRight()
	{
		InvokeHelper(0x3a9b, DISPATCH_METHOD, VT_EMPTY, NULL, NULL);
	}
	void AlignFit()
	{
		InvokeHelper(0x3a9c, DISPATCH_METHOD, VT_EMPTY, NULL, NULL);
	}
	void AlignDiv()
	{
		InvokeHelper(0x3a9d, DISPATCH_METHOD, VT_EMPTY, NULL, NULL);
	}
	void WithNext()
	{
		InvokeHelper(0x3a9e, DISPATCH_METHOD, VT_EMPTY, NULL, NULL);
	}
	void Protect()
	{
		InvokeHelper(0x3a9f, DISPATCH_METHOD, VT_EMPTY, NULL, NULL);
	}
	void IncreaseLeftMargin()
	{
		InvokeHelper(0x3aa0, DISPATCH_METHOD, VT_EMPTY, NULL, NULL);
	}
	void DecreaseLeftMargin()
	{
		InvokeHelper(0x3aa1, DISPATCH_METHOD, VT_EMPTY, NULL, NULL);
	}
	void IncreaseRightMargin()
	{
		InvokeHelper(0x3aa2, DISPATCH_METHOD, VT_EMPTY, NULL, NULL);
	}
	void DecreaseRightMargin()
	{
		InvokeHelper(0x3aa3, DISPATCH_METHOD, VT_EMPTY, NULL, NULL);
	}
	void IndentAtCaret()
	{
		InvokeHelper(0x3aa4, DISPATCH_METHOD, VT_EMPTY, NULL, NULL);
	}
	void IndentNegative()
	{
		InvokeHelper(0x3aa5, DISPATCH_METHOD, VT_EMPTY, NULL, NULL);
	}
	void IndentPositive()
	{
		InvokeHelper(0x3aa6, DISPATCH_METHOD, VT_EMPTY, NULL, NULL);
	}
	void DecreaseLineSpacing()
	{
		InvokeHelper(0x3aa7, DISPATCH_METHOD, VT_EMPTY, NULL, NULL);
	}
	void IncreaseLineSpacing()
	{
		InvokeHelper(0x3aa8, DISPATCH_METHOD, VT_EMPTY, NULL, NULL);
	}
	void IncreaseMargin()
	{
		InvokeHelper(0x3aa9, DISPATCH_METHOD, VT_EMPTY, NULL, NULL);
	}
	void DecreaseMargin()
	{
		InvokeHelper(0x3aaa, DISPATCH_METHOD, VT_EMPTY, NULL, NULL);
	}

	// IXHwpParagraphShape 속성
public:

};
