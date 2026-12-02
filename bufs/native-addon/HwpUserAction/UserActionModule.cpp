#include "stdafx.h"

#include "resource.h"
#include <exception>

#include "UserActionMap.h"



CUserActionModule::CUserActionModule(void)

{

	AFX_MANAGE_STATE(AfxGetStaticModuleState());



	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

	//_crtBreakAlloc = 148017;



	m_hToolBarBitmapNormal		= (HBITMAP)::LoadImage(AfxGetResourceHandle(), MAKEINTRESOURCE(IDB_TOOLBAR_NORMAL), IMAGE_BITMAP, 0, 0, LR_CREATEDIBSECTION);

	m_hToolBarBitmapInactive	= (HBITMAP)::LoadImage(AfxGetResourceHandle(), MAKEINTRESOURCE(IDB_TOOLBAR_INACTIVE), IMAGE_BITMAP, 0, 0, LR_CREATEDIBSECTION);



	m_hToolBarBitmapLarge		= (HBITMAP)::LoadImage(AfxGetResourceHandle(), MAKEINTRESOURCE(IDB_TOOLBAR_LARGE), IMAGE_BITMAP, 0, 0, LR_CREATEDIBSECTION);

	m_hToolBarBitmapLargeInactive = (HBITMAP)::LoadImage(AfxGetResourceHandle(), MAKEINTRESOURCE(IDB_TOOLBAR_LARGE_INACTIVE), IMAGE_BITMAP, 0, 0, LR_CREATEDIBSECTION);
	m_hBatchWand = (HBITMAP)::LoadImage(AfxGetResourceHandle(), MAKEINTRESOURCE(IDB_BATCH_WAND), IMAGE_BITMAP, 0, 0, LR_CREATEDIBSECTION);
	m_hBatchWandInactive = (HBITMAP)::LoadImage(AfxGetResourceHandle(), MAKEINTRESOURCE(IDB_BATCH_WAND_INACTIVE), IMAGE_BITMAP, 0, 0, LR_CREATEDIBSECTION);

}



CUserActionModule::~CUserActionModule(void)

{
	if (m_hBatchWand) ::DeleteObject(m_hBatchWand);
	if (m_hBatchWandInactive) ::DeleteObject(m_hBatchWandInactive);

	if (m_hToolBarBitmapNormal)

		::DeleteObject(m_hToolBarBitmapNormal);



	if (m_hToolBarBitmapInactive)

		::DeleteObject(m_hToolBarBitmapInactive);



	if(m_hToolBarBitmapLarge)

		::DeleteObject(m_hToolBarBitmapLarge);



	if(m_hToolBarBitmapLargeInactive)

		::DeleteObject(m_hToolBarBitmapLargeInactive);

}



// Action들의 이름을 리턴합니다.

LPCSTR CUserActionModule::EnumAction(int nIterator)

{

	if (nIterator >= 0 && nIterator < NELEM(g_arUserActions)) {

		return g_arUserActions[nIterator].szActionName;

	}



	return NULL;

}



// 툴바 버튼에 사용할 이미지에 대한 정보를 리턴합니다.

BOOL CUserActionModule::GetActionImage(IN LPCSTR szAction, IN UINT uState, OUT HBITMAP* lphBitmap, OUT int* lpnImageIndex)

{
	if (!strcmp(BUFS_CAPTION_CHECK, szAction) || !strcmp(BUFS_FIGURE_NUMBER, szAction) || !strcmp(BUFS_CAPTION_APPLY, szAction)) {
		*lphBitmap = (uState & DFCS_INACTIVE) ? m_hToolBarBitmapLargeInactive : m_hToolBarBitmapLarge;
		*lpnImageIndex = 64;
		return *lphBitmap != nullptr;
	}
	if (!strcmp(BUFS_BATCH_OUTLINE, szAction)) {
		*lphBitmap = (uState & DFCS_INACTIVE) ? m_hBatchWandInactive : m_hBatchWand;
		*lpnImageIndex = 64;
		return *lphBitmap != nullptr;
	}

    //	AFX_MANAGE_STATE(AfxGetStaticModuleState());



	for (int i = 0; i < NELEM(g_arUserActions); i++) {

		if(!strcmp(g_arUserActions[i].szActionName, szAction)) {

            if (uState & DFCS_INACTIVE) { // 비활성 상태

                if (!strncmp(szAction,"{BF520026",9) || !strcmp(UUIDSTR_ON_USERACTION_TOOLBOX, szAction) || !strcmp(BUFS_PRESET, szAction) || !strcmp(BUFS_SETTINGS, szAction) || !strcmp(BUFS_AUTO, szAction) || !strcmp(BUFS_MARKDOWN, szAction) || !strcmp(BUFS_STYLE_COMPARE, szAction)) {

                    *lphBitmap = m_hToolBarBitmapLargeInactive;

                }

                else if (!strcmp(UUIDSTR_ON_USERACTION_TOOLBAR, szAction)) {

                    *lphBitmap = m_hToolBarBitmapInactive;

                }

            }

            else { // 그밖의 상태...

                // 툴박스 버튼 처리.

                if (!strncmp(szAction,"{BF520026",9) || !strcmp(UUIDSTR_ON_USERACTION_TOOLBOX, szAction) || !strcmp(BUFS_PRESET, szAction) || !strcmp(BUFS_SETTINGS, szAction) || !strcmp(BUFS_AUTO, szAction) || !strcmp(BUFS_MARKDOWN, szAction) || !strcmp(BUFS_STYLE_COMPARE, szAction)) {

                    *lphBitmap = m_hToolBarBitmapLarge;

                }

                else if (!strcmp(UUIDSTR_ON_USERACTION_TOOLBAR, szAction)) {

                    *lphBitmap = m_hToolBarBitmapNormal;

                }

            }



            *lpnImageIndex = g_arUserActions[i].nImageIndex;



			return TRUE;

		}

	}



	return FALSE;

}



// 사용자 액션의 UI상태에 대한 정보를 리턴합니다.

// lpuState값 :

//		0 : 보통상태

//		DFCS_INACTIVE : 비활성 상태

//		DFCS_CHECKED : 체크된 상태

//		DFCS_BUTTON3STATE : 중간 상태 (INDETERMINATE)

BOOL CUserActionModule::UpdateUI(IN LPCSTR szAction, LPDISPATCH pObject /*IHwpObject*/, OUT UINT* lpuState)

{

	int i;



	for (i = 0; i < NELEM(g_arUserActions); i++) {

		if (!strcmp(g_arUserActions[i].szActionName, szAction)) {



			if (g_arUserActions[i].pfnUserActionUpdateUI) {

                CHwpObject app;



                app.AttachDispatch(pObject, FALSE);

                if (app.m_lpDispatch) {

                    *lpuState = g_arUserActions[i].pfnUserActionUpdateUI(app);

                    app.DetachDispatch();

					return TRUE;

				}

			}

			*lpuState = 0;

			return TRUE;

		}

	}



	return FALSE; // 현재 UI 상태를 변경하지 않도록 하기 위해서는 FALSE를 리턴합니다.

}



// 사용자 액션을 실행하면 이 함수가 호출 됩니다.

BOOL CUserActionModule::DoAction(LPCSTR szAction, LPDISPATCH pObject /*IHwpObject*/)

{

	AFX_MANAGE_STATE(AfxGetStaticModuleState());



	int i;



	for (i = 0; i < NELEM(g_arUserActions); i++) {

		if (!strcmp(g_arUserActions[i].szActionName, szAction)) {

            CHwpObject app;



            app.AttachDispatch(pObject, FALSE);



            if (app.m_lpDispatch) {

                BOOL res = FALSE;
                try { res = g_arUserActions[i].pfnUserAction(app); }
                catch(CException* e) { e->Delete(); MessageBoxW(GetForegroundWindow(),L"BUFS operation failed.",L"BUFS",MB_OK|MB_ICONERROR); }
                catch(...) { MessageBoxW(GetForegroundWindow(),L"BUFS settings or operation failed. Check preset configuration.",L"BUFS",MB_OK|MB_ICONERROR); }

                app.DetachDispatch();

                return res;

            }

            else {

				return FALSE;

            }

		}

	}

    return FALSE;

}



IHncUserActionModule* __stdcall QueryUserActionInterface()

{

	static CUserActionModule uam;



	return static_cast<IHncUserActionModule*>(&uam);

}



// IsAccessiblePath function

// HWND hWnd : 메시지 박스의 부모가 될 윈도우 핸들

// LONG nID : HwpCtrl.RegisterModule("FilePathCheckHandle", nID) 를 통해 넘겨준 nID

// LPCTSTR szFilePath : 검사할 파일의 위치

// LPCTSTR szSiteInfo : 부가적으로 보내진 정보 (IE 브라우져 내의 컨트롤로 실행되면 URL:http://???.???.??? 등과같이 url이 보내지며 각 아이템은 \r\n으로 구분한다.

// 리턴값 : 허용 여부 TRUE/FALSE

BOOL __stdcall IsAccessiblePath(HWND hWnd, LONG nID, LPCTSTR szFilePath, LPCTSTR szSiteInfo)

{

	return TRUE;

}
