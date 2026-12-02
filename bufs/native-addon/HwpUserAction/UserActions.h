#pragma once

/////////////////////////////////////////////////////////////////////////////////////////
// UserAction 추가용 정의파일
typedef BOOL(*PFNUSERACTION) (CHwpObject& pObject);
typedef UINT(*PFNUSERACTION_UPDATEUI) (CHwpObject& pObject);

typedef struct tagUserAction
{
    LPCSTR szActionName;
    int nImageIndex;
    PFNUSERACTION pfnUserAction;
    PFNUSERACTION_UPDATEUI pfnUserActionUpdateUI;

}USERACTION;

#define BEGIN_USERACTION_MAP() USERACTION g_arUserActions[] = {
#define END_USERACTION_MAP() };
#define USERACTION_ENTRY(NAME, IMAGEINDEX, ACTIONFP, UPDATEUIFP) {NAME, IMAGEINDEX, ACTIONFP, UPDATEUIFP},

// ToolBoxGroup의 타입 - ToolBoxGroup 생성시 지정한다.
enum enumToolBoxGroupType {
    HFTBDT_GROUP_LARGEICON = 0x00,
    HFTBDT_GROUP_LARGEICON_HORZTEXT = 0x01,
    HFTBDT_GROUP_ROW_COL = 0x02
};

// Button type 열거자. 현재 아래만 지원하고 나머지는 예약이다.
enum _enumButtonType {
    STDTB_BTN = 1,
    SEPERATOR_BTN = 2,
    COMBO_BTN = 6,
    MENU_BTN = 7,
};

// ComboBox style.
enum {
    //TB_COMBOBOX_STYLE_SIMPLE		= 0x00000001,	//지원하지 않음.
    TB_COMBOBOX_STYLE_DROPDOWN = 0x00000002,
    TB_COMBOBOX_STYLE_DROPDOWNLIST = 0x00000003,
    TB_COMBOBOX_STYLE_END = 0x00000004
};

typedef struct tagUserButton
{
    LPWSTR	wszName;
    LPWSTR	wszActionID;
    long	lButtonType;
    long	lButtonStyle;
} USERBUTTON, *LPUSERBUTTON;

#define BEGIN_USERTOOLBARBTN_MAP()	USERBUTTON g_arUserToolbarBtnMap[] = {
#define END_USERTOOLBARBTN_MAP()	};

#define BEGIN_USERTOOLBOXBTN_MAP()	USERBUTTON g_arUserToolBoxBtnMap[] = {
#define END_USERTOOLBOXBTN_MAP()	};

#define USERBUTTON_ENTRY(NAME, ACTIONID, TYPE, STYLE) { NAME, ACTIONID, TYPE, STYLE },

#define NELEM(X)	(sizeof(X) / sizeof(X[0]))
#define VARSTR(X)	((COleVariant)(LPCTSTR)(X))
#define VARLONG(X)	((COleVariant)(long)(X))

/////////////////////////////////////////////////////////////////////////////////////////

BOOL OnInitialLoad(CHwpObject& rHwpObject);
BOOL OnLoad(CHwpObject& rHwpObject);

// UserAction
BOOL OnUserAction1(CHwpObject& rHwpObject);
BOOL OnPRESET(CHwpObject& hwp);
BOOL OnSETTINGS(CHwpObject& hwp);
BOOL OnAUTO(CHwpObject& hwp);
BOOL OnMARKDOWN(CHwpObject& hwp);
BOOL OnStyleCompare(CHwpObject& hwp);
BOOL OnBatchOutline(CHwpObject& hwp);
BOOL OnCaptionCheck(CHwpObject& hwp);
BOOL OnFigureNumber(CHwpObject& hwp);
BOOL OnCaptionApply(CHwpObject& hwp);

BOOL Pick0(CHwpObject&);
BOOL Pick1(CHwpObject&);
BOOL Pick2(CHwpObject&);
BOOL Pick3(CHwpObject&);
BOOL Pick4(CHwpObject&);
BOOL Pick5(CHwpObject&);
BOOL Pick6(CHwpObject&);
BOOL Pick7(CHwpObject&);
BOOL Pick8(CHwpObject&);
BOOL Pick9(CHwpObject&);
BOOL Pick10(CHwpObject&);
BOOL Pick11(CHwpObject&);
BOOL Pick12(CHwpObject&);
BOOL Pick13(CHwpObject&);
BOOL Pick14(CHwpObject&);
BOOL Pick15(CHwpObject&);
