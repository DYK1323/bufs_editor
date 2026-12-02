// 컴퓨터에서 형식 라이브러리 마법사의 [클래스 추가]를 사용하여 생성한 IDispatch 래퍼 클래스입니다.

////#import "G:\\Source\\HOffice8\\Build\\HwpDebug\\HwpObject.tlb" no_namespace
// CXHwpSelection 래퍼 클래스

class CXHwpSelection : public COleDispatchDriver
{
public:
	CXHwpSelection(){} // COleDispatchDriver 기본 생성자를 호출합니다.
	CXHwpSelection(LPDISPATCH pDispatch) : COleDispatchDriver(pDispatch) {}
	CXHwpSelection(const CXHwpSelection& dispatchSrc) : COleDispatchDriver(dispatchSrc) {}

	// 특성
public:

	// 작업
public:


	// IXHwpSelection 메서드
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
	BOOL MovePrevWord()
	{
		BOOL result;
		InvokeHelper(0x3a9c, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MoveNextWord()
	{
		BOOL result;
		InvokeHelper(0x3a9d, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MoveWordBegin()
	{
		BOOL result;
		InvokeHelper(0x3a9e, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MoveWordEnd()
	{
		BOOL result;
		InvokeHelper(0x3a9f, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MoveDocumentBegin()
	{
		BOOL result;
		InvokeHelper(0x3aa0, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MoveDocumentEnd()
	{
		BOOL result;
		InvokeHelper(0x3aa1, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MoveLineBegin()
	{
		BOOL result;
		InvokeHelper(0x3aa2, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MoveLineEnd()
	{
		BOOL result;
		InvokeHelper(0x3aa3, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MoveParagraphBegin()
	{
		BOOL result;
		InvokeHelper(0x3aa4, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MoveParagraphEnd()
	{
		BOOL result;
		InvokeHelper(0x3aa5, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MovePageUp()
	{
		BOOL result;
		InvokeHelper(0x3aa6, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MovePageDown()
	{
		BOOL result;
		InvokeHelper(0x3aa7, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MoveListBegin()
	{
		BOOL result;
		InvokeHelper(0x3aa8, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MoveListEnd()
	{
		BOOL result;
		InvokeHelper(0x3aa9, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MoveTopLevelBegin()
	{
		BOOL result;
		InvokeHelper(0x3aaa, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MoveTopLevelEnd()
	{
		BOOL result;
		InvokeHelper(0x3aab, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MovePrevParagraphEnd()
	{
		BOOL result;
		InvokeHelper(0x3aac, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MoveNextParagraphBegin()
	{
		BOOL result;
		InvokeHelper(0x3aad, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}
	BOOL MovePrevParagraphBegin()
	{
		BOOL result;
		InvokeHelper(0x3aae, DISPATCH_METHOD, VT_BOOL, (void*)&result, NULL);
		return result;
	}

	// IXHwpSelection 속성
public:

};
