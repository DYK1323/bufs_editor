#pragma once

interface IHncUserActionModule
{
	virtual LPCSTR EnumAction(int nIterator) = 0;
	virtual BOOL GetActionImage(IN LPCSTR szAction, IN UINT uState, OUT HBITMAP* lphBitmap, OUT int* lpnImageIndex) = 0;
	virtual BOOL UpdateUI(IN LPCSTR szAction, LPDISPATCH pObject /*IHwpObject*/, OUT UINT* lpuState) = 0;
	virtual int DoAction(LPCSTR szAction, LPDISPATCH pObject /*IHwpObject*/) = 0;
};

class CUserActionModule
	: public IHncUserActionModule
{
public:
	CUserActionModule(void);
	virtual ~CUserActionModule(void);

	// IHncUserActionModule interface
	virtual LPCSTR EnumAction(int nIterator);
	virtual BOOL GetActionImage(IN LPCSTR szAction, IN UINT uState, OUT HBITMAP* lphBitmap, OUT int* lpnImageIndex);
	virtual BOOL UpdateUI(IN LPCSTR szAction, LPDISPATCH pObject /*IHwpObject*/, OUT UINT* lpuState);
	virtual int DoAction(LPCSTR szAction, LPDISPATCH pObject /*IHwpObject*/);

private:
	HBITMAP m_hToolBarBitmapNormal;
	HBITMAP m_hToolBarBitmapInactive;

	HBITMAP m_hToolBarBitmapLarge;
	HBITMAP m_hToolBarBitmapLargeInactive;
	HBITMAP m_hBatchWand;
	HBITMAP m_hBatchWandInactive;
};

__declspec(dllexport) IHncUserActionModule* __stdcall QueryUserActionInterface();
__declspec(dllexport) BOOL __stdcall IsAccessiblePath(HWND hWnd, LONG nID, LPCTSTR szFilePath);
