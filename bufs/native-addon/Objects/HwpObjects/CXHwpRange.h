// 컴퓨터에서 형식 라이브러리 마법사의 [클래스 추가]를 사용하여 생성한 IDispatch 래퍼 클래스입니다.

////#import "G:\\Source\\HOffice8\\Build\\HwpDebug\\HwpObject.tlb" no_namespace
// CXHwpRange 래퍼 클래스

class CXHwpRange : public COleDispatchDriver
{
public:
	CXHwpRange(){} // COleDispatchDriver 기본 생성자를 호출합니다.
	CXHwpRange(LPDISPATCH pDispatch) : COleDispatchDriver(pDispatch) {}
	CXHwpRange(const CXHwpRange& dispatchSrc) : COleDispatchDriver(dispatchSrc) {}

	// 특성
public:

	// 작업
public:


	// IXHwpRange 메서드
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
	LPDISPATCH get_XHwpCharacterShape()
	{
		LPDISPATCH result;
		InvokeHelper(0x3, DISPATCH_PROPERTYGET, VT_DISPATCH, (void*)&result, NULL);
		return result;
	}
	BOOL MovePrevChar()
	{
		BOOL result;
		InvokeHelper(0x3a98, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MoveNextChar()
	{
		BOOL result;
		InvokeHelper(0x3a99, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MovePrevPos()
	{
		BOOL result;
		InvokeHelper(0x3a9a, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MoveNextPos()
	{
		BOOL result;
		InvokeHelper(0x3a9b, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MovePrevPosEx()
	{
		BOOL result;
		InvokeHelper(0x3a9c, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MoveNextPosEx()
	{
		BOOL result;
		InvokeHelper(0x3a9d, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MovePrevWord()
	{
		BOOL result;
		InvokeHelper(0x3a9e, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MoveNextWord()
	{
		BOOL result;
		InvokeHelper(0x3a9f, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MoveWordBegin()
	{
		BOOL result;
		InvokeHelper(0x3aa0, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MoveWordEnd()
	{
		BOOL result;
		InvokeHelper(0x3aa1, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MoveDocumentBegin()
	{
		BOOL result;
		InvokeHelper(0x3aa2, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MoveDocumentEnd()
	{
		BOOL result;
		InvokeHelper(0x3aa3, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MoveLineBegin()
	{
		BOOL result;
		InvokeHelper(0x3aa4, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MoveLineEnd()
	{
		BOOL result;
		InvokeHelper(0x3aa5, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MoveParagraphBegin()
	{
		BOOL result;
		InvokeHelper(0x3aa6, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MoveParagraphEnd()
	{
		BOOL result;
		InvokeHelper(0x3aa7, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MovePageUp()
	{
		BOOL result;
		InvokeHelper(0x3aa8, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MovePageDown()
	{
		BOOL result;
		InvokeHelper(0x3aa9, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MoveListBegin()
	{
		BOOL result;
		InvokeHelper(0x3aaa, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MoveListEnd()
	{
		BOOL result;
		InvokeHelper(0x3aab, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MoveTopLevelBegin()
	{
		BOOL result;
		InvokeHelper(0x3aac, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MoveTopLevelEnd()
	{
		BOOL result;
		InvokeHelper(0x3aad, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MoveNextParagraphBegin()
	{
		BOOL result;
		InvokeHelper(0x3aae, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MovePrevParagraphEnd()
	{
		BOOL result;
		InvokeHelper(0x3aaf, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MovePrevParagraphBegin()
	{
		BOOL result;
		InvokeHelper(0x3ab0, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MoveSectionUp()
	{
		BOOL result;
		InvokeHelper(0x3ab1, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MoveSectionDown()
	{
		BOOL result;
		InvokeHelper(0x3ab2, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MoveParentList()
	{
		BOOL result;
		InvokeHelper(0x3ab3, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MoveTopLevelList()
	{
		BOOL result;
		InvokeHelper(0x3ab4, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MoveRootList()
	{
		BOOL result;
		InvokeHelper(0x3ab5, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL Close()
	{
		BOOL result;
		InvokeHelper(0x3ab6, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL CloseEx()
	{
		BOOL result;
		InvokeHelper(0x3ab7, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL Cut()
	{
		BOOL result;
		InvokeHelper(0x3ab8, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL Copy()
	{
		BOOL result;
		InvokeHelper(0x3ab9, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL Erase()
	{
		BOOL result;
		InvokeHelper(0x3aba, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL Paste()
	{
		BOOL result;
		InvokeHelper(0x3abb, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}

	// IXHwpRange 속성
public:

};
