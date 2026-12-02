// HwpToolBarEx.h
//
// - Hwp Automation class 들이 사용하는 인터페이스를 오버라이드하고, 관련 유틸리티 함수를 구현합니다.
// - 이 소스는 변경될 수 있기 때문에 수정하지 않기를 권장합니다.
// - 이 소스에 구현된 유틸리티 함수들에 관해서는 하위 호환성을 보장하지는 않습니다. (하위 호환성에 대해서는 "XHwpObject.h" 참조)

#pragma once

////#import "progid:HWPFrame.HwpObject.1" no_namespace

class CXHwpToolbarMenuButtonEx :
	public CXHwpToolbarMenuButton
{
public:
	CXHwpToolbarMenuButtonEx(LPDISPATCH pDispatch) : CXHwpToolbarMenuButton(pDispatch) {}
	CXHwpToolbarMenuButtonEx(const CXHwpToolbarMenuButtonEx& dispatchSrc) : CXHwpToolbarMenuButton(dispatchSrc) {}
	CXHwpToolbarMenuButtonEx()
	{
	}

	virtual ~CXHwpToolbarMenuButtonEx()
	{
	}

	// not exact match...
	LPDISPATCH FindButtonByText(LPCTSTR szName)
	{
		int i = 0;
		do {
			CXHwpToolbarButton btn = GetMenuButton(i);

			if (btn) {
				CString strText = btn.GetText();

				if (_tcsstr(strText, szName)) {
					btn.m_bAutoRelease = FALSE;

					return btn;
				}
			} else {
				return NULL;
			}

		} while (++i);

		return NULL;
	}

	int FindButtonPosByText(LPCTSTR szName)
	{
		int i = 0;
		do {
			CXHwpToolbarButton btn = GetMenuButton(i);

			if (btn) {
				CString strText = btn.GetText();

				if (_tcsstr(strText, szName)) {
					return i;
				}
			} else {
				break;
			}

		} while (++i);

		return -1;
	}

	//int FindButtonPosByAction(LPCTSTR szActionName)
	//{
	//	int i = 0;
	//	do {
	//		CXHwpToolbarButton btn = GetMenuButton(i);

	//		if (btn) {
	//			CString strText = btn.Get();

	//			if (_tcsstr(strText, szActionName)) {
	//				return i;
	//			}
	//		} else {
	//			break;
	//		}

	//	} while (++i);

	//	return -1;
	//}

};
