// 컴퓨터에서 형식 라이브러리 마법사의 [클래스 추가]를 사용하여 생성한 IDispatch 래퍼 클래스입니다.

////#import "G:\\Source\\HOffice8\\Build\\HwpDebug\\HwpObject.tlb" no_namespace
// CHParaShape 래퍼 클래스

class CHParaShape : public COleDispatchDriver
{
public:
	CHParaShape(){} // COleDispatchDriver 기본 생성자를 호출합니다.
	CHParaShape(LPDISPATCH pDispatch) : COleDispatchDriver(pDispatch) {}
	CHParaShape(const CHParaShape& dispatchSrc) : COleDispatchDriver(dispatchSrc) {}

	// 특성
public:

	// 작업
public:


	// HParaShape 메서드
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
	long get_LeftMargin()
	{
		long result;
		InvokeHelper(0x401f, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	void put_LeftMargin(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x401f, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	long get_RightMargin()
	{
		long result;
		InvokeHelper(0x4020, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	void put_RightMargin(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x4020, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	long get_Indentation()
	{
		long result;
		InvokeHelper(0x4021, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	void put_Indentation(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x4021, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	long get_PrevSpacing()
	{
		long result;
		InvokeHelper(0x4022, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	void put_PrevSpacing(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x4022, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	long get_NextSpacing()
	{
		long result;
		InvokeHelper(0x4023, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	void put_NextSpacing(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x4023, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_LineSpacingType()
	{
		unsigned short result;
		InvokeHelper(0x4024, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_LineSpacingType(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0x4024, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	long get_LineSpacing()
	{
		long result;
		InvokeHelper(0x4025, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	void put_LineSpacing(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x4025, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_AlignType()
	{
		unsigned short result;
		InvokeHelper(0x4026, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_AlignType(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0x4026, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_BreakLatinWord()
	{
		unsigned short result;
		InvokeHelper(0x4027, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_BreakLatinWord(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0x4027, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_BreakNonLatinWord()
	{
		unsigned short result;
		InvokeHelper(0x4028, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_BreakNonLatinWord(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0x4028, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_SnapToGrid()
	{
		unsigned short result;
		InvokeHelper(0x4029, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_SnapToGrid(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0x4029, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_Condense()
	{
		unsigned short result;
		InvokeHelper(0x402a, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_Condense(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0x402a, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_WidowOrphan()
	{
		unsigned short result;
		InvokeHelper(0x402b, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_WidowOrphan(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0x402b, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_KeepWithNext()
	{
		unsigned short result;
		InvokeHelper(0x402c, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_KeepWithNext(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0x402c, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_KeepLinesTogether()
	{
		unsigned short result;
		InvokeHelper(0x402d, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_KeepLinesTogether(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0x402d, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_PagebreakBefore()
	{
		unsigned short result;
		InvokeHelper(0x402e, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_PagebreakBefore(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0x402e, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_TextAlignment()
	{
		unsigned short result;
		InvokeHelper(0x402f, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_TextAlignment(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0x402f, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_FontLineHeight()
	{
		unsigned short result;
		InvokeHelper(0x4030, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_FontLineHeight(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0x4030, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_HeadingType()
	{
		unsigned short result;
		InvokeHelper(0x4031, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_HeadingType(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0x4031, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_Level()
	{
		unsigned short result;
		InvokeHelper(0x4032, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_Level(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0x4032, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_BorderConnect()
	{
		unsigned short result;
		InvokeHelper(0x4033, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_BorderConnect(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0x4033, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_BorderText()
	{
		unsigned short result;
		InvokeHelper(0x4034, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_BorderText(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0x4034, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	long get_BorderOffsetLeft()
	{
		long result;
		InvokeHelper(0x4035, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	void put_BorderOffsetLeft(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x4035, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	long get_BorderOffsetRight()
	{
		long result;
		InvokeHelper(0x4036, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	void put_BorderOffsetRight(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x4036, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	long get_BorderOffsetTop()
	{
		long result;
		InvokeHelper(0x4037, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	void put_BorderOffsetTop(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x4037, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	long get_BorderOffsetBottom()
	{
		long result;
		InvokeHelper(0x4038, DISPATCH_PROPERTYGET, VT_I4, (void*)&result, NULL);
		return result;
	}
	void put_BorderOffsetBottom(long newValue)
	{
		static BYTE parms[] = VTS_I4 ;
		InvokeHelper(0x4038, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_TailType()
	{
		unsigned short result;
		InvokeHelper(0x4039, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_TailType(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0x4039, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_LineWrap()
	{
		unsigned short result;
		InvokeHelper(0x403a, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_LineWrap(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0x403a, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_AutoSpaceEAsianEng()
	{
		unsigned short result;
		InvokeHelper(0x403b, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_AutoSpaceEAsianEng(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0x403b, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_AutoSpaceEAsianNum()
	{
		unsigned short result;
		InvokeHelper(0x403c, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_AutoSpaceEAsianNum(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0x403c, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_NumberingID()
	{
		unsigned short result;
		InvokeHelper(0x403d, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_NumberingID(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0x403d, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	unsigned short get_BulletID()
	{
		unsigned short result;
		InvokeHelper(0x403e, DISPATCH_PROPERTYGET, VT_UI2, (void*)&result, NULL);
		return result;
	}
	void put_BulletID(unsigned short newValue)
	{
		static BYTE parms[] = VTS_UI2 ;
		InvokeHelper(0x403e, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	LPDISPATCH get_TabDef()
	{
		LPDISPATCH result;
		InvokeHelper(0x601f, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, NULL);
		return result;
	}
	void put_TabDef(LPDISPATCH newValue)
	{
		static BYTE parms[] = VTS_DISPATCH ;
		InvokeHelper(0x601f, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	LPDISPATCH get_Numbering()
	{
		LPDISPATCH result;
		InvokeHelper(0x6020, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, NULL);
		return result;
	}
	void put_Numbering(LPDISPATCH newValue)
	{
		static BYTE parms[] = VTS_DISPATCH ;
		InvokeHelper(0x6020, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	LPDISPATCH get_Bullet()
	{
		LPDISPATCH result;
		InvokeHelper(0x6021, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, NULL);
		return result;
	}
	void put_Bullet(LPDISPATCH newValue)
	{
		static BYTE parms[] = VTS_DISPATCH ;
		InvokeHelper(0x6021, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}
	LPDISPATCH get_BorderFill()
	{
		LPDISPATCH result;
		InvokeHelper(0x6022, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, NULL);
		return result;
	}
	void put_BorderFill(LPDISPATCH newValue)
	{
		static BYTE parms[] = VTS_DISPATCH ;
		InvokeHelper(0x6022, DISPATCH_PROPERTYPUT, VT_EMPTY, NULL, parms, newValue);
	}

	// HParaShape 속성
public:

};
