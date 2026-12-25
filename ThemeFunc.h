/*****************************************************************
 *                  Window themes header v1.0                    *
 *                                                               *
 *                                                               *
 *Functions:                                                     *
 * UIThemeGetByIndex, UIThemeGetByName, UIThemeGetCurrent        *
 * UIThemeGetType, UIThemeGetColor, UIThemeSet, UIThemeApply     *
 * UIThemeDrawMenuBitmap, UIThemeMessages, UIThemeIsDrawn        *
 * UIThemeFillRect, UIThemeStatusMessages, UIThemeTabMessages    *
 * UIThemeSetScroll, UIThemeDrawEdge, UIThemeSetCaption          *
 * UIThemeGetFrameButtons, UIThemeDrawFrameButton                *
 * UIThemeDrawFrameWindow, UIThemeSetFrameHot                    *
 * UIThemeFrameMessages                                          *
 * UIThemeSubclass, UIThemeCallProc, UIThemeIsControl            *
 * UIThemeDrawFrame, UIThemeDrawGrip, UIThemeDialogProc          *
 * UIThemeEdgeProc, UIThemeButtonProc, UIThemeComboProc          *
 * UIThemeHeaderProc, UIThemeTabProc, UIThemeHotkeyProc          *
 * UIThemeStaticProc, UIThemeSetListChecks                       *
 * UIThemeEnumControlsProc, UIThemeSetDialog                     *
 * UIThemeSetTip, UIThemeTipProc, UIThemeCBTProc                 *
 * UIThemeEnumTipsProc, UIThemeSetTips, UIThemeSetNextDialog     *
 * UIThemeRecolorItem, UIThemeFontProc, UIThemeRecolorRect       *
 * UIThemeGetArrowRect, UIThemeRecolorArrow, UIThemeGetBoxRect   *
 * UIThemeRecolorBoxes, UIThemeRedrawBoxes, UIThemeColorBoxProc  *
 * UIThemeColorProc, UIThemeRecolorSpin, UIThemeSpinProc         *
 * UIThemeGripProc, UIThemeComboExProc, UIThemeFolderComboProc   *
 * UIThemeDrawToolbar, UIThemeFileProc, UIThemeSetFileDialog     *
 * UIThemeSetFileList, UIThemeGetBkShare, UIThemeFileListProc    *
 * UIThemeFileViewProc, UIThemeIsMessageBox                      *
 * UIThemeMessageBoxProc, UIThemeMixColors, UIThemeGetBrightness *
 * UIThemeFromColors, UIThemeSysColor, UIThemeSysColorBrush      *
 * UIThemeSetSysColors, UIThemeRecolorDC                         *
 * UIThemeRecolorMenuArrow, UIThemeMenuProc, UIThemeListProc     *
 * UIThemeDrawTrackbar, UIThemeInit                              *
 *****************************************************************/

#ifndef _THEMEFUNC_H_
#define _THEMEFUNC_H_

//Undocumented menu bar messages (Vista+)
#define WM_UAHDRAWMENU      0x0091 //lParam is a pointer to a UAHMENU structure.
#define WM_UAHDRAWMENUITEM  0x0092 //lParam is a pointer to a UAHDRAWMENUITEM structure.

//Undocumented messages, system asks to draw window caption and frame
#define WM_NCUAHDRAWCAPTION 0x00AE
#define WM_NCUAHDRAWFRAME   0x00AF

//Windows 2000+
#define WM_NCMOUSELEAVE_UI  0x02A2
#define TME_NONCLIENT_UI    0x00000010

//DwmSetWindowAttribute attributes
#define DWMWA_DARKMODE_OLD  19 //Windows 10 before 2004.
#define DWMWA_DARKMODE      20 //Windows 10 2004+.
#define DWMWA_BORDERCOLOR   34 //Windows 11.
#define DWMWA_CAPTIONCOLOR  35 //Windows 11.
#define DWMWA_CAPTIONTEXT   36 //Windows 11.
#define DWMWA_DEFAULTCOLOR  0xFFFFFFFF

//SetPreferredAppMode modes
#define PAM_DEFAULT         0
#define PAM_FORCEDARK       2

//Window property with old procedure
#define UITHEME_PROP        "AkelUITheme"

//Theme parts of the button class
#define UITHEME_BP_RADIO    2
#define UITHEME_BP_CHECK    3

//Button is under cursor
#define BST_HOT_UI          0x0200

//Text of the link is drawn with colors of the device context (Vista+)
#define LM_SETITEM_UI       (WM_USER + 0x302)
#define LIF_ITEMINDEX_UI    0x0001
#define LIF_STATE_UI        0x0002
#define LIS_DEFAULTCOLORS_UI 0x0010

//Controls of the system font dialog, see dlgs.h
#define IDC_FONT_SAMPLE_UI  0x0444 //stc5

//Controls of the system file dialog, see dlgs.h
#define IDC_FILE_FOLDER_UI  0x0471 //cmb2

//Toolbar custom draw uses colors of the NMTBCUSTOMDRAW structure (Vista+)
#define TBCDRF_USECDCOLORS_UI 0x00800000

//Sort marks of the header (XP+)
#define HDF_SORTUP_UI       0x0400
#define HDF_SORTDOWN_UI     0x0200

//Column of the list with other background (XP+)
#define LVM_SETSELECTEDCOLUMN_UI (LVM_FIRST + 140)
#define LVM_GETSELECTEDCOLUMN_UI (LVM_FIRST + 174)

//Controls of the system color dialog, see colordlg.h
#define IDC_COLOR_LUM_UI     702 //COLOR_LUMSCROLL
#define IDC_COLOR_RAINBOW_UI 710 //COLOR_RAINBOW
#define IDC_COLOR_ADD_UI     712 //COLOR_ADD
#define IDC_COLOR_BOX_UI     720 //COLOR_BOX1
#define IDC_COLOR_CUSTOM_UI  721 //COLOR_CUSTOM1

//Messages of the popup menu window
#define MN_FIRST_UI         0x01E0
#define MN_LAST_UI          0x01FF

//COLORREF to pixel of the 32-bit bitmap
#define UITHEME_PIXEL(cr)   ((DWORD)((GetRValue(cr) << 16)|(GetGValue(cr) << 8)|GetBValue(cr)))

//Windows 10 1903, first build with SetPreferredAppMode
#define UITHEME_MINBUILD    18362

typedef HANDLE HTHEME_UI;

//Change pixels of the window, returns TRUE if something is changed
typedef BOOL (*UITHEMEPIXELPROC)(DWORD *lpPixels, int nWidth, int nHeight);

typedef struct {
  HMENU hMenu;
  HDC hDC;
  DWORD dwFlags;
} UAHMENU;

typedef struct {
  DRAWITEMSTRUCT dis;
  UAHMENU um;
  int nPosition;      //Item position. Other members are not used.
} UAHDRAWMENUITEM;

typedef struct {
  UINT uMask;
  int nLink;
  UINT uState;
  UINT uStateMask;
  wchar_t wszID[48];
  wchar_t wszUrl[2084];
} LITEM_UI;

typedef struct {
  const wchar_t *wpName;         //Theme name.
  int nType;                     //See UITT_* defines.
  COLORREF crColors[UITC_COUNT]; //Colors, see UITC_* defines.
  AECOLORS aec;                  //Edit colors.
} UITHEME;

const UITHEME* UIThemeGetByIndex(int nIndex);
const UITHEME* UIThemeGetByName(const wchar_t *wpName);
const UITHEME* UIThemeGetCurrent();
COLORREF UIThemeMixColors(COLORREF crFrom, COLORREF crTo, int nPercent);
int UIThemeGetBrightness(COLORREF crColor);
BOOL UIThemeFromColors(UITHEME *lpTheme, const AECOLORS *aec);
BOOL UIThemeInit();
int UIThemeGetType();
COLORREF UIThemeGetColor(int nColor);
BOOL UIThemeSet(HWND hWnd, const UITHEME *lpTheme);
DWORD WINAPI UIThemeSysColor(int nIndex);
HBRUSH WINAPI UIThemeSysColorBrush(int nIndex);
void UIThemeSetSysColors(HMODULE hModule);
void UIThemeApply(HWND hWnd);
BOOL UIThemeDrawMenuBitmap(HDC hDC, HMENU hMenu, int nPosition, const RECT *rcItem, COLORREF crText);
BOOL UIThemeMessages(HWND hWnd, HWND hWndMdiClient, UINT uMsg, WPARAM wParam, LPARAM lParam, LRESULT *lResult);
BOOL UIThemeIsDrawn();
void UIThemeFillRect(HDC hDC, int nLeft, int nTop, int nRight, int nBottom, int nColor);
BOOL UIThemeStatusMessages(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, LRESULT *lResult);
BOOL UIThemeTabMessages(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, LRESULT *lResult);
void UIThemeSetScroll(HWND hWnd);
void UIThemeDrawEdge(HWND hWnd);
void UIThemeSetCaption(HWND hWnd);
BOOL UIThemeGetFrameButtons(HWND hWnd, RECT *rcMin, RECT *rcMax, RECT *rcClose);
void UIThemeDrawFrameButton(HDC hDC, const RECT *rc, int nButton, BOOL bRestore, BOOL bHot, int nTextColor);
void UIThemeDrawFrameWindow(HWND hWnd);
void UIThemeSetFrameHot(HWND hWnd, int nButton);
BOOL UIThemeFrameMessages(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, LRESULT *lResult);
void UIThemeSubclass(HWND hWnd, WNDPROC lpfnProc);
LRESULT UIThemeCallProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL UIThemeIsControl(HWND hWnd);
void UIThemeDrawFrame(HDC hDC, const RECT *rc, int nColor);
void UIThemeDrawGrip(HDC hDC, const RECT *rcClient);
LRESULT UIThemeDrawTrackbar(NMCUSTOMDRAW *nmcd);
LRESULT CALLBACK UIThemeDialogProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK UIThemeEdgeProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK UIThemeListProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
void UIThemeSetTip(HWND hWnd);
LRESULT CALLBACK UIThemeTipProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL UIThemeRecolorMenuArrow(DWORD *lpPixels, int nWidth, int nHeight);
LRESULT CALLBACK UIThemeMenuProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK UIThemeCBTProc(int iCode, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK UIThemeEnumTipsProc(HWND hWnd, LPARAM lParam);
void UIThemeSetTips();
LRESULT CALLBACK UIThemeButtonProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK UIThemeComboProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK UIThemeStaticProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK UIThemeHeaderProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK UIThemeTabProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK UIThemeHotkeyProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL UIThemeRecolorSpin(DWORD *lpPixels, int nWidth, int nHeight);
LRESULT CALLBACK UIThemeSpinProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK UIThemeGripProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
void UIThemeSetListChecks(HWND hWnd);
BOOL CALLBACK UIThemeEnumControlsProc(HWND hWnd, LPARAM lParam);
void UIThemeSetDialog(HWND hDlg);
void UIThemeSetNextDialog(WNDPROC lpfnProc);
BOOL UIThemeIsMessageBox(HWND hWnd);
LRESULT CALLBACK UIThemeMessageBoxProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
int UIThemeGetBkShare(DWORD dwPixel);
void UIThemeRecolorItem(HWND hDlg, WPARAM wParam, const DRAWITEMSTRUCT *lpdis, BOOL bIcon);
LRESULT CALLBACK UIThemeFontProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK UIThemeComboExProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK UIThemeFolderComboProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRESULT UIThemeDrawToolbar(NMTBCUSTOMDRAW *tbcd);
LRESULT CALLBACK UIThemeFileProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK UIThemeFileListProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK UIThemeFileViewProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
void UIThemeSetFileDialog(HWND hDlg);
void UIThemeSetFileList(HWND hDlg);
BOOL UIThemeGetArrowRect(HWND hDlg, RECT *rc);
BOOL UIThemeGetBoxRect(HWND hDlg, int nID, RECT *rc);
void UIThemeRecolorRect(HWND hWnd, const RECT *rc, UITHEMEPIXELPROC lpfnProc);
void UIThemeRecolorDC(HDC hDC, const RECT *rc, UITHEMEPIXELPROC lpfnProc);
BOOL UIThemeRecolorArrow(DWORD *lpPixels, int nWidth, int nHeight);
BOOL UIThemeRecolorBoxes(DWORD *lpPixels, int nWidth, int nHeight);
void UIThemeRedrawBoxes(HWND hDlg);
LRESULT CALLBACK UIThemeColorBoxProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK UIThemeColorProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

#endif //_THEMEFUNC_H_

#ifdef THEME_FUNCTIONS

//Process
extern HANDLE hHeap;

//System colors that used when standard theme is active. Order is the same as in UITC_* defines.
static const int nUISysColors[UITC_COUNT]={COLOR_BTNFACE,
                                           COLOR_BTNTEXT,
                                           COLOR_GRAYTEXT,
                                           COLOR_BTNSHADOW,
                                           COLOR_BTNHIGHLIGHT,
                                           COLOR_WINDOW,
                                           COLOR_WINDOWTEXT,
                                           COLOR_HIGHLIGHT,
                                           COLOR_HIGHLIGHTTEXT,
                                           COLOR_ACTIVECAPTION,
                                           COLOR_CAPTIONTEXT,
                                           COLOR_MENU,
                                           COLOR_MENUTEXT,
                                           COLOR_BTNFACE,
                                           COLOR_WINDOW};

static const UITHEME lpUIThemes[]={
  {L"Deep dark", UITT_DARK,
    {RGB(0x20, 0x20, 0x20),   //UITC_FACE
     RGB(0xE0, 0xE0, 0xE0),   //UITC_FACETEXT
     RGB(0x80, 0x80, 0x80),   //UITC_GRAYTEXT
     RGB(0x58, 0x58, 0x58),   //UITC_BORDER
     RGB(0x38, 0x38, 0x38),   //UITC_HOT
     RGB(0x18, 0x18, 0x18),   //UITC_WINDOW
     RGB(0xE0, 0xE0, 0xE0),   //UITC_WINDOWTEXT
     RGB(0x2D, 0x5C, 0x8C),   //UITC_SELECTION
     RGB(0xFF, 0xFF, 0xFF),   //UITC_SELECTIONTEXT
     RGB(0x20, 0x20, 0x20),   //UITC_CAPTION
     RGB(0xE0, 0xE0, 0xE0),   //UITC_CAPTIONTEXT
     RGB(0x20, 0x20, 0x20),   //UITC_MENU
     RGB(0xE0, 0xE0, 0xE0),   //UITC_MENUTEXT
     RGB(0x2A, 0x2A, 0x2A),   //UITC_TAB
     RGB(0x18, 0x18, 0x18)},  //UITC_TABACTIVE
    {AECLR_ALL,
     RGB(0xE0, 0xE0, 0xE0),  //crCaret
     RGB(0xD4, 0xD4, 0xD4),  //crBasicText
     RGB(0x18, 0x18, 0x18),  //crBasicBk
     RGB(0xFF, 0xFF, 0xFF),  //crSelText
     RGB(0x2D, 0x5C, 0x8C),  //crSelBk
     RGB(0xD4, 0xD4, 0xD4),  //crActiveLineText
     RGB(0x24, 0x24, 0x24),  //crActiveLineBk
     RGB(0x7E, 0xBC, 0xF2),  //crUrlText
     RGB(0x2E, 0x2E, 0x2E),  //crActiveColumn
     RGB(0x3C, 0x3C, 0x3C),  //crColumnMarker
     RGB(0x9C, 0xCB, 0xF5),  //crUrlCursorText
     RGB(0xC1, 0xAD, 0xE2),  //crUrlVisitText
     RGB(0x30, 0x30, 0x30),  //crActiveLineBorder
     RGB(0xD4, 0xD4, 0xD4),  //crAltLineText
     RGB(0x1D, 0x1D, 0x1D),  //crAltLineBk
     RGB(0x24, 0x24, 0x24)}}, //crAltLineBorder
  {L"Dark gray", UITT_DARK,
    {RGB(0x48, 0x48, 0x48),
     RGB(0xE6, 0xE6, 0xE6),
     RGB(0x9A, 0x9A, 0x9A),
     RGB(0x71, 0x71, 0x71),
     RGB(0x5A, 0x5A, 0x5A),
     RGB(0x3A, 0x3A, 0x3A),
     RGB(0xE6, 0xE6, 0xE6),
     RGB(0x4A, 0x6E, 0x96),
     RGB(0xFF, 0xFF, 0xFF),
     RGB(0x48, 0x48, 0x48),
     RGB(0xE6, 0xE6, 0xE6),
     RGB(0x48, 0x48, 0x48),
     RGB(0xE6, 0xE6, 0xE6),
     RGB(0x40, 0x40, 0x40),
     RGB(0x5A, 0x5A, 0x5A)},
    {AECLR_ALL,
     RGB(0xF0, 0xF0, 0xF0),
     RGB(0xE0, 0xE0, 0xE0),
     RGB(0x3A, 0x3A, 0x3A),
     RGB(0xFF, 0xFF, 0xFF),
     RGB(0x4A, 0x6E, 0x96),
     RGB(0xE0, 0xE0, 0xE0),
     RGB(0x45, 0x45, 0x45),
     RGB(0x99, 0xCA, 0xF6),
     RGB(0x50, 0x50, 0x50),
     RGB(0x5E, 0x5E, 0x5E),
     RGB(0xB0, 0xD6, 0xF8),
     RGB(0xCF, 0xBE, 0xEB),
     RGB(0x52, 0x52, 0x52),
     RGB(0xE0, 0xE0, 0xE0),
     RGB(0x3F, 0x3F, 0x3F),
     RGB(0x48, 0x48, 0x48)}},
  {L"Light gray", UITT_LIGHT,
    {RGB(0xC8, 0xC8, 0xC8),
     RGB(0x1E, 0x1E, 0x1E),
     RGB(0x78, 0x78, 0x78),
     RGB(0xA0, 0xA0, 0xA0),
     RGB(0xB4, 0xB4, 0xB4),
     RGB(0xDC, 0xDC, 0xDC),
     RGB(0x1E, 0x1E, 0x1E),
     RGB(0xA0, 0xC0, 0xE4),
     RGB(0x00, 0x00, 0x00),
     RGB(0xC8, 0xC8, 0xC8),
     RGB(0x1E, 0x1E, 0x1E),
     RGB(0xC8, 0xC8, 0xC8),
     RGB(0x1E, 0x1E, 0x1E),
     RGB(0xBC, 0xBC, 0xBC),
     RGB(0xDC, 0xDC, 0xDC)},
    {AECLR_ALL,
     RGB(0x00, 0x00, 0x00),
     RGB(0x1E, 0x1E, 0x1E),
     RGB(0xDC, 0xDC, 0xDC),
     RGB(0x00, 0x00, 0x00),
     RGB(0xA0, 0xC0, 0xE4),
     RGB(0x1E, 0x1E, 0x1E),
     RGB(0xD0, 0xD0, 0xD0),
     RGB(0x00, 0x46, 0xA0),
     RGB(0xC8, 0xC8, 0xC8),
     RGB(0xB4, 0xB4, 0xB4),
     RGB(0x00, 0x2C, 0x68),
     RGB(0x5A, 0x2A, 0x8C),
     RGB(0xC0, 0xC0, 0xC0),
     RGB(0x1E, 0x1E, 0x1E),
     RGB(0xD6, 0xD6, 0xD6),
     RGB(0xCA, 0xCA, 0xCA)}}
};

//Current theme, NULL if standard.
static const UITHEME *lpUIThemeCurrent=NULL;
static UITHEME uiThemeCurrent;

//GetProcAddress
static BOOL bUIThemeInit=FALSE;
static HRESULT (WINAPI *DwmSetWindowAttributePtr)(HWND, DWORD, LPCVOID, DWORD)=NULL;
static int (WINAPI *SetPreferredAppModePtr)(int)=NULL;
static void (WINAPI *FlushMenuThemesPtr)(void)=NULL;
static HRESULT (WINAPI *SetWindowThemePtr)(HWND, LPCWSTR, LPCWSTR)=NULL;
static HTHEME_UI (WINAPI *OpenThemeDataPtr)(HWND, LPCWSTR)=NULL;
static HRESULT (WINAPI *CloseThemeDataPtr)(HTHEME_UI)=NULL;
static HRESULT (WINAPI *DrawThemeBackgroundPtr)(HTHEME_UI, HDC, int, int, const RECT *, const RECT *)=NULL;
static HRESULT (WINAPI *GetThemePartSizePtr)(HTHEME_UI, HDC, int, int, const RECT *, int, SIZE *)=NULL;

//Dialog brushes
static HBRUSH hUIThemeFaceBrush=NULL;
static HBRUSH hUIThemeWindowBrush=NULL;
static HBRUSH hUIThemeSelectionBrush=NULL;

//List control is processing WM_ENABLE
static BOOL bUIThemeListEnable=FALSE;

//Button of the MDI child window that is under cursor
static HWND hWndUIThemeHot=NULL;
static int nUIThemeHot=HTNOWHERE;

//Hook for new tooltips
static HHOOK hUIThemeHook=NULL;

//Procedure for the next system dialog
static WNDPROC lpfnUIThemeNextDialog=NULL;
static BOOL bUIThemeListLock=FALSE;

/********************************************************************
 *
 *  UIThemeGetByIndex
 *
 *Get built-in theme by index.
 *
 *[in] int nIndex  Zero based index.
 *
 *Returns: pointer to a UITHEME structure or NULL if index is out of range.
 ********************************************************************/
const UITHEME* UIThemeGetByIndex(int nIndex)
{
  if (nIndex >= 0 && nIndex < (int)(sizeof(lpUIThemes) / sizeof(UITHEME)))
    return &lpUIThemes[nIndex];
  return NULL;
}

/********************************************************************
 *
 *  UIThemeGetByName
 *
 *Get built-in theme by name.
 *
 *[in] const wchar_t *wpName  Theme name.
 *
 *Returns: pointer to a UITHEME structure or NULL if there is no such theme.
 ********************************************************************/
const UITHEME* UIThemeGetByName(const wchar_t *wpName)
{
  const UITHEME *lpTheme;
  int i;

  for (i=0; lpTheme=UIThemeGetByIndex(i); ++i)
  {
    if (!xstrcmpiW(lpTheme->wpName, wpName))
      return lpTheme;
  }
  return NULL;
}

/********************************************************************
 *
 *  UIThemeGetCurrent
 *
 *Get current theme.
 *
 *Returns: pointer to a UITHEME structure or NULL if standard theme is active.
 ********************************************************************/
const UITHEME* UIThemeGetCurrent()
{
  return lpUIThemeCurrent;
}

/********************************************************************
 *
 *  UIThemeMixColors
 *
 *Get color between two colors.
 *
 *[in] COLORREF crFrom  First color.
 *[in] COLORREF crTo    Second color.
 *[in] int nPercent     Part of the second color: 0 - first color, 100 - second color.
 *
 *Returns: mixed color.
 ********************************************************************/
COLORREF UIThemeMixColors(COLORREF crFrom, COLORREF crTo, int nPercent)
{
  int nRed=GetRValue(crFrom) + (GetRValue(crTo) - GetRValue(crFrom)) * nPercent / 100;
  int nGreen=GetGValue(crFrom) + (GetGValue(crTo) - GetGValue(crFrom)) * nPercent / 100;
  int nBlue=GetBValue(crFrom) + (GetBValue(crTo) - GetBValue(crFrom)) * nPercent / 100;

  return RGB(nRed, nGreen, nBlue);
}

/********************************************************************
 *
 *  UIThemeGetBrightness
 *
 *Get perceived brightness of the color.
 *
 *[in] COLORREF crColor  Color.
 *
 *Returns: brightness from 0 to 255.
 ********************************************************************/
int UIThemeGetBrightness(COLORREF crColor)
{
  return (GetRValue(crColor) * 299 + GetGValue(crColor) * 587 + GetBValue(crColor) * 114) / 1000;
}

/********************************************************************
 *
 *  UIThemeFromColors
 *
 *Make window theme from the edit colors, used for themes created by user.
 *
 *[out] UITHEME *lpTheme    Window theme.
 *[in] const AECOLORS *aec  Edit colors.
 *
 *Returns: TRUE   theme is made.
 *         FALSE  background is almost white, standard theme should be used.
 ********************************************************************/
BOOL UIThemeFromColors(UITHEME *lpTheme, const AECOLORS *aec)
{
  COLORREF crBk=aec->crBasicBk;
  COLORREF crText=aec->crBasicText;
  int nBk=UIThemeGetBrightness(crBk);
  int nText=UIThemeGetBrightness(crText);
  BOOL bDark;

  if (GetRValue(crBk) >= 0xF0 && GetGValue(crBk) >= 0xF0 && GetBValue(crBk) >= 0xF0)
    return FALSE;

  if (mod(nText - nBk) >= 80)
  {
    bDark=(nBk < nText);
  }
  else
  {
    //Text is hard to read, so don't use its color in windows
    bDark=(nBk < 128);
    crText=bDark?RGB(0xE6, 0xE6, 0xE6):RGB(0x1E, 0x1E, 0x1E);
  }

  lpTheme->wpName=NULL;
  lpTheme->nType=bDark?UITT_DARK:UITT_LIGHT;
  lpTheme->crColors[UITC_FACE]=UIThemeMixColors(crBk, crText, 9);
  lpTheme->crColors[UITC_FACETEXT]=crText;
  lpTheme->crColors[UITC_GRAYTEXT]=UIThemeMixColors(crBk, crText, 55);
  lpTheme->crColors[UITC_BORDER]=UIThemeMixColors(crBk, crText, 32);
  lpTheme->crColors[UITC_HOT]=UIThemeMixColors(crBk, crText, 20);
  lpTheme->crColors[UITC_WINDOW]=crBk;
  lpTheme->crColors[UITC_WINDOWTEXT]=crText;
  lpTheme->crColors[UITC_SELECTION]=aec->crSelBk;
  lpTheme->crColors[UITC_SELECTIONTEXT]=aec->crSelText;
  lpTheme->crColors[UITC_CAPTION]=lpTheme->crColors[UITC_FACE];
  lpTheme->crColors[UITC_CAPTIONTEXT]=crText;
  lpTheme->crColors[UITC_MENU]=lpTheme->crColors[UITC_FACE];
  lpTheme->crColors[UITC_MENUTEXT]=crText;
  lpTheme->crColors[UITC_TAB]=UIThemeMixColors(crBk, crText, bDark?4:17);
  lpTheme->crColors[UITC_TABACTIVE]=bDark?lpTheme->crColors[UITC_HOT]:crBk;
  xmemcpy(&lpTheme->aec, aec, sizeof(AECOLORS));
  lpTheme->aec.dwFlags=AECLR_ALL;
  return TRUE;
}

/********************************************************************
 *
 *  UIThemeInit
 *
 *Get system functions that are needed to draw themes.
 *
 *Returns: TRUE   system can draw themes.
 *         FALSE  system is older than Windows 10 1903.
 ********************************************************************/
BOOL UIThemeInit()
{
  if (!bUIThemeInit)
  {
    void (WINAPI *RtlGetNtVersionNumbersPtr)(DWORD *, DWORD *, DWORD *);
    HMODULE hModule;
    DWORD dwMajor=0;
    DWORD dwMinor=0;
    DWORD dwBuild=0;

    bUIThemeInit=TRUE;

    if (hModule=GetModuleHandleA("ntdll.dll"))
    {
      if (RtlGetNtVersionNumbersPtr=(void (WINAPI *)(DWORD *, DWORD *, DWORD *))GetProcAddress(hModule, "RtlGetNtVersionNumbers"))
        RtlGetNtVersionNumbersPtr(&dwMajor, &dwMinor, &dwBuild);
    }
    if (dwMajor >= 10 && LOWORD(dwBuild) >= UITHEME_MINBUILD)
    {
      UIThemeSetSysColors(GetModuleHandleA("comctl32.dll"));
      if (hModule=LoadLibraryA("dwmapi.dll"))
        DwmSetWindowAttributePtr=(HRESULT (WINAPI *)(HWND, DWORD, LPCVOID, DWORD))GetProcAddress(hModule, "DwmSetWindowAttribute");
      if (hModule=LoadLibraryA("uxtheme.dll"))
      {
        SetPreferredAppModePtr=(int (WINAPI *)(int))GetProcAddress(hModule, MAKEINTRESOURCEA(135));
        FlushMenuThemesPtr=(void (WINAPI *)(void))GetProcAddress(hModule, MAKEINTRESOURCEA(136));
        SetWindowThemePtr=(HRESULT (WINAPI *)(HWND, LPCWSTR, LPCWSTR))GetProcAddress(hModule, "SetWindowTheme");
        OpenThemeDataPtr=(HTHEME_UI (WINAPI *)(HWND, LPCWSTR))GetProcAddress(hModule, "OpenThemeData");
        CloseThemeDataPtr=(HRESULT (WINAPI *)(HTHEME_UI))GetProcAddress(hModule, "CloseThemeData");
        DrawThemeBackgroundPtr=(HRESULT (WINAPI *)(HTHEME_UI, HDC, int, int, const RECT *, const RECT *))GetProcAddress(hModule, "DrawThemeBackground");
        GetThemePartSizePtr=(HRESULT (WINAPI *)(HTHEME_UI, HDC, int, int, const RECT *, int, SIZE *))GetProcAddress(hModule, "GetThemePartSize");
      }
    }
  }
  return (SetPreferredAppModePtr != NULL);
}

/********************************************************************
 *
 *  UIThemeGetType
 *
 *Get current theme type.
 *
 *Returns: see UITT_* defines.
 ********************************************************************/
int UIThemeGetType()
{
  if (lpUIThemeCurrent)
    return lpUIThemeCurrent->nType;
  return UITT_STANDARD;
}

/********************************************************************
 *
 *  UIThemeGetColor
 *
 *Get color of the current theme.
 *
 *[in] int nColor  See UITC_* defines.
 *
 *Returns: color, system color if standard theme is active or CLR_INVALID if nColor is out of range.
 ********************************************************************/
COLORREF UIThemeGetColor(int nColor)
{
  if (nColor < 0 || nColor >= UITC_COUNT)
    return CLR_INVALID;
  if (lpUIThemeCurrent)
    return lpUIThemeCurrent->crColors[nColor];
  return GetSysColor(nUISysColors[nColor]);
}

/********************************************************************
 *
 *  UIThemeSet
 *
 *Set current theme and notify main window procedure.
 *
 *[in] HWND hWnd               Main window handle.
 *[in] const UITHEME *lpTheme  Theme to set, NULL for standard theme. Structure is copied.
 *
 *Returns: TRUE   theme is changed.
 *         FALSE  theme is already active.
 *
 *Note:
 *  Standard theme is always active on systems older than Windows 10 1903.
 ********************************************************************/
BOOL UIThemeSet(HWND hWnd, const UITHEME *lpTheme)
{
  if (lpTheme && !UIThemeInit())
    lpTheme=NULL;

  if (lpTheme)
  {
    if (lpUIThemeCurrent && lpUIThemeCurrent->nType == lpTheme->nType &&
        !xmemcmp(lpUIThemeCurrent->crColors, lpTheme->crColors, sizeof(lpTheme->crColors)) &&
        !xmemcmp(&lpUIThemeCurrent->aec, &lpTheme->aec, sizeof(AECOLORS)))
      return FALSE;
    xmemcpy(&uiThemeCurrent, lpTheme, sizeof(UITHEME));
    lpUIThemeCurrent=&uiThemeCurrent;
  }
  else
  {
    if (!lpUIThemeCurrent)
      return FALSE;
    lpUIThemeCurrent=NULL;
  }

  if (hUIThemeFaceBrush) DeleteObject(hUIThemeFaceBrush);
  if (hUIThemeWindowBrush) DeleteObject(hUIThemeWindowBrush);
  hUIThemeFaceBrush=CreateSolidBrush(UIThemeGetColor(UITC_FACE));
  if (hUIThemeSelectionBrush) DeleteObject(hUIThemeSelectionBrush);
  hUIThemeWindowBrush=CreateSolidBrush(UIThemeGetColor(UITC_WINDOW));
  hUIThemeSelectionBrush=CreateSolidBrush(UIThemeGetColor(UITC_SELECTION));

  UIThemeApply(hWnd);
  UIThemeSetTips();
  SendMessage(hWnd, AKDN_UITHEME, (WPARAM)UIThemeGetType(), 0);
  return TRUE;
}

/********************************************************************
 *
 *  UIThemeSetCaption
 *
 *Set window caption colors according to the current theme.
 *
 *[in] HWND hWnd  Window handle.
 ********************************************************************/
void UIThemeSetCaption(HWND hWnd)
{
  COLORREF crCaption=DWMWA_DEFAULTCOLOR;
  COLORREF crCaptionText=DWMWA_DEFAULTCOLOR;
  COLORREF crBorder=DWMWA_DEFAULTCOLOR;
  BOOL bDark=(UIThemeGetType() == UITT_DARK);

  if (DwmSetWindowAttributePtr)
  {
    if (lpUIThemeCurrent)
    {
      crCaption=UIThemeGetColor(UITC_CAPTION);
      crCaptionText=UIThemeGetColor(UITC_CAPTIONTEXT);
      crBorder=UIThemeGetColor(UITC_BORDER);
    }
    if (DwmSetWindowAttributePtr(hWnd, DWMWA_DARKMODE, &bDark, sizeof(BOOL)) != S_OK)
      DwmSetWindowAttributePtr(hWnd, DWMWA_DARKMODE_OLD, &bDark, sizeof(BOOL));
    DwmSetWindowAttributePtr(hWnd, DWMWA_CAPTIONCOLOR, &crCaption, sizeof(COLORREF));
    DwmSetWindowAttributePtr(hWnd, DWMWA_CAPTIONTEXT, &crCaptionText, sizeof(COLORREF));
    DwmSetWindowAttributePtr(hWnd, DWMWA_BORDERCOLOR, &crBorder, sizeof(COLORREF));
  }
}

/********************************************************************
 *
 *  UIThemeSysColor
 *
 *Get system color for the common controls. Selection and background of the disabled list have colors of the current theme.
 *
 *[in] int nIndex  See COLOR_* defines.
 *
 *Returns: color.
 ********************************************************************/
DWORD WINAPI UIThemeSysColor(int nIndex)
{
  if (lpUIThemeCurrent)
  {
    if (nIndex == COLOR_HIGHLIGHT)
      return UIThemeGetColor(UITC_SELECTION);
    if (nIndex == COLOR_HIGHLIGHTTEXT)
      return UIThemeGetColor(UITC_SELECTIONTEXT);
    if (nIndex == COLOR_GRAYTEXT)
      return UIThemeGetColor(UITC_GRAYTEXT);
    if (nIndex == COLOR_BTNFACE && bUIThemeListEnable)
      return UIThemeGetColor(UITC_FACE);
  }
  return GetSysColor(nIndex);
}

/********************************************************************
 *
 *  UIThemeSysColorBrush
 *
 *Get system brush for the common controls. Selection and background of the disabled list have colors of the current theme.
 *
 *[in] int nIndex  See COLOR_* defines.
 *
 *Returns: brush.
 ********************************************************************/
HBRUSH WINAPI UIThemeSysColorBrush(int nIndex)
{
  if (lpUIThemeCurrent)
  {
    if (nIndex == COLOR_HIGHLIGHT && hUIThemeSelectionBrush)
      return hUIThemeSelectionBrush;
    if (nIndex == COLOR_BTNFACE && bUIThemeListEnable && hUIThemeFaceBrush)
      return hUIThemeFaceBrush;
  }
  return GetSysColorBrush(nIndex);
}

/********************************************************************
 *
 *  UIThemeSetSysColors
 *
 *Replace functions that module uses to get system colors.
 *
 *[in] HMODULE hModule  Module handle.
 ********************************************************************/
void UIThemeSetSysColors(HMODULE hModule)
{
  IMAGE_NT_HEADERS *lpHeaders;
  IMAGE_DATA_DIRECTORY *lpDirectory;
  IMAGE_IMPORT_DESCRIPTOR *lpImport;
  IMAGE_THUNK_DATA *lpThunk;
  HMODULE hUser32=GetModuleHandleA("user32.dll");
  FARPROC lpfnColor=GetProcAddress(hUser32, "GetSysColor");
  FARPROC lpfnBrush=GetProcAddress(hUser32, "GetSysColorBrush");
  FARPROC lpfnNew;
  BYTE *lpBase=(BYTE *)hModule;
  DWORD dwProtect;

  if (!lpBase) return;
  lpHeaders=(IMAGE_NT_HEADERS *)(lpBase + ((IMAGE_DOS_HEADER *)lpBase)->e_lfanew);
  lpDirectory=&lpHeaders->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
  if (!lpDirectory->VirtualAddress) return;

  for (lpImport=(IMAGE_IMPORT_DESCRIPTOR *)(lpBase + lpDirectory->VirtualAddress); lpImport->Name; ++lpImport)
  {
    for (lpThunk=(IMAGE_THUNK_DATA *)(lpBase + lpImport->FirstThunk); lpThunk->u1.Function; ++lpThunk)
    {
      if ((FARPROC)lpThunk->u1.Function == lpfnColor)
        lpfnNew=(FARPROC)UIThemeSysColor;
      else if ((FARPROC)lpThunk->u1.Function == lpfnBrush)
        lpfnNew=(FARPROC)UIThemeSysColorBrush;
      else
        continue;

      if (VirtualProtect(&lpThunk->u1.Function, sizeof(lpfnNew), PAGE_READWRITE, &dwProtect))
      {
        *(FARPROC *)&lpThunk->u1.Function=lpfnNew;
        VirtualProtect(&lpThunk->u1.Function, sizeof(lpfnNew), dwProtect, &dwProtect);
      }
    }
  }
}

/********************************************************************
 *
 *  UIThemeApply
 *
 *Apply current theme to the window caption and menus.
 *
 *[in] HWND hWnd  Main window handle.
 ********************************************************************/
void UIThemeApply(HWND hWnd)
{
  BOOL bDark=(UIThemeGetType() == UITT_DARK);

  //Popup menus
  if (SetPreferredAppModePtr && FlushMenuThemesPtr)
  {
    SetPreferredAppModePtr(bDark?PAM_FORCEDARK:PAM_DEFAULT);
    FlushMenuThemesPtr();
  }

  UIThemeSetCaption(hWnd);

  //Menu bar
  SetWindowPos(hWnd, NULL, 0, 0, 0, 0, SWP_NOMOVE|SWP_NOSIZE|SWP_NOZORDER|SWP_NOACTIVATE|SWP_FRAMECHANGED);
}

/********************************************************************
 *
 *  UIThemeDrawMenuBitmap
 *
 *Draw icon or button of the maximized MDI window in the menu bar.
 *
 *[in] HDC hDC             Device context.
 *[in] HMENU hMenu         Menu handle.
 *[in] int nPosition       Item position.
 *[in] const RECT *rcItem  Item rectangle.
 *[in] COLORREF crText     Button color.
 *
 *Returns: TRUE   item is drawn.
 *         FALSE  unknown item.
 ********************************************************************/
BOOL UIThemeDrawMenuBitmap(HDC hDC, HMENU hMenu, int nPosition, const RECT *rcItem, COLORREF crText)
{
  MENUITEMINFOA mii;
  HICON hIcon;
  HPEN hPen;
  HPEN hPenOld;
  HBRUSH hBrushOld;
  int nSize;
  int nOffset;
  int x;
  int y;

  xmemset(&mii, 0, sizeof(MENUITEMINFOA));
  mii.cbSize=sizeof(MENUITEMINFOA);
  mii.fMask=MIIM_BITMAP|MIIM_DATA;
  if (!GetMenuItemInfoA(hMenu, nPosition, TRUE, &mii))
    return FALSE;

  if (mii.hbmpItem == HBMMENU_SYSTEM)
  {
    //Item data is a MDI window handle
    if (!(hIcon=(HICON)SendMessage((HWND)mii.dwItemData, WM_GETICON, ICON_SMALL, 0)))
      hIcon=(HICON)GetClassLongPtrA((HWND)mii.dwItemData, GCLP_HICONSM);
    if (!hIcon)
      return FALSE;
    x=GetSystemMetrics(SM_CXSMICON);
    y=GetSystemMetrics(SM_CYSMICON);
    return DrawIconEx(hDC, (rcItem->left + rcItem->right - x) / 2, (rcItem->top + rcItem->bottom - y) / 2, hIcon, x, y, 0, NULL, DI_NORMAL);
  }
  if (mii.hbmpItem != HBMMENU_MBAR_MINIMIZE && mii.hbmpItem != HBMMENU_MBAR_MINIMIZE_D &&
      mii.hbmpItem != HBMMENU_MBAR_RESTORE &&
      mii.hbmpItem != HBMMENU_MBAR_CLOSE && mii.hbmpItem != HBMMENU_MBAR_CLOSE_D)
    return FALSE;

  nSize=(rcItem->bottom - rcItem->top) / 3;
  nOffset=nSize / 4;
  x=(rcItem->left + rcItem->right - nSize) / 2;
  y=(rcItem->top + rcItem->bottom - nSize) / 2;

  if (hPen=CreatePen(PS_SOLID, 1, crText))
  {
    hPenOld=(HPEN)SelectObject(hDC, hPen);
    hBrushOld=(HBRUSH)SelectObject(hDC, GetStockObject(NULL_BRUSH));

    if (mii.hbmpItem == HBMMENU_MBAR_RESTORE)
    {
      Rectangle(hDC, x, y + nOffset, x + nSize - nOffset, y + nSize);
      MoveToEx(hDC, x + nOffset, y + nOffset, NULL);
      LineTo(hDC, x + nOffset, y);
      LineTo(hDC, x + nSize - 1, y);
      LineTo(hDC, x + nSize - 1, y + nSize - nOffset - 1);
      LineTo(hDC, x + nSize - nOffset - 1, y + nSize - nOffset - 1);
    }
    else if (mii.hbmpItem == HBMMENU_MBAR_CLOSE || mii.hbmpItem == HBMMENU_MBAR_CLOSE_D)
    {
      MoveToEx(hDC, x, y, NULL);
      LineTo(hDC, x + nSize, y + nSize);
      MoveToEx(hDC, x + nSize - 1, y, NULL);
      LineTo(hDC, x - 1, y + nSize);
    }
    else
    {
      MoveToEx(hDC, x, y + nSize / 2, NULL);
      LineTo(hDC, x + nSize, y + nSize / 2);
    }
    SelectObject(hDC, hBrushOld);
    SelectObject(hDC, hPenOld);
    DeleteObject(hPen);
  }
  return TRUE;
}

/********************************************************************
 *
 *  UIThemeMessages
 *
 *Draw menu bar with colors of the current theme.
 *
 *[in] HWND hWnd           Main window handle.
 *[in] HWND hWndMdiClient  MDI client window handle, NULL if window is not MDI.
 *[in] UINT uMsg           Message.
 *[in] WPARAM wParam       First message parameter.
 *[in] LPARAM lParam       Second message parameter.
 *[out] LRESULT *lResult   Message result.
 *
 *Returns: TRUE   message is processed.
 *         FALSE  message is not processed.
 ********************************************************************/
BOOL UIThemeMessages(HWND hWnd, HWND hWndMdiClient, UINT uMsg, WPARAM wParam, LPARAM lParam, LRESULT *lResult)
{
  if (!lpUIThemeCurrent)
    return FALSE;

  if (uMsg == WM_UAHDRAWMENU)
  {
    UAHMENU *um=(UAHMENU *)lParam;
    MENUBARINFO mbi;
    RECT rcWindow;
    HBRUSH hBrush;

    mbi.cbSize=sizeof(MENUBARINFO);
    if (GetMenuBarInfo(hWnd, OBJID_MENU, 0, &mbi) && GetWindowRect(hWnd, &rcWindow))
    {
      OffsetRect(&mbi.rcBar, -rcWindow.left, -rcWindow.top);
      if (hBrush=CreateSolidBrush(UIThemeGetColor(UITC_MENU)))
      {
        FillRect(um->hDC, &mbi.rcBar, hBrush);
        DeleteObject(hBrush);
      }
      *lResult=0;
      return TRUE;
    }
  }
  else if (uMsg == WM_UAHDRAWMENUITEM)
  {
    UAHDRAWMENUITEM *udmi=(UAHDRAWMENUITEM *)lParam;
    wchar_t wszItem[MAX_PATH];
    HBRUSH hBrush;
    COLORREF crText=UIThemeGetColor(UITC_MENUTEXT);
    COLORREF crTextOld;
    DWORD dwFormat=DT_CENTER|DT_VCENTER|DT_SINGLELINE;
    int nModeOld;

    if (udmi->dis.itemState & (ODS_GRAYED|ODS_DISABLED|ODS_INACTIVE))
      crText=UIThemeGetColor(UITC_GRAYTEXT);
    if (udmi->dis.itemState & ODS_NOACCEL)
      dwFormat|=DT_HIDEPREFIX;
    if (hBrush=CreateSolidBrush(UIThemeGetColor((udmi->dis.itemState & (ODS_HOTLIGHT|ODS_SELECTED))?UITC_HOT:UITC_MENU)))
    {
      FillRect(udmi->um.hDC, &udmi->dis.rcItem, hBrush);
      DeleteObject(hBrush);
    }
    *lResult=0;

    //Icon and buttons of the maximized MDI window don't have text
    if (!GetMenuStringW(udmi->um.hMenu, udmi->nPosition, wszItem, MAX_PATH, MF_BYPOSITION))
      return UIThemeDrawMenuBitmap(udmi->um.hDC, udmi->um.hMenu, udmi->nPosition, &udmi->dis.rcItem, crText);

    crTextOld=SetTextColor(udmi->um.hDC, crText);
    nModeOld=SetBkMode(udmi->um.hDC, TRANSPARENT);
    DrawTextW(udmi->um.hDC, wszItem, -1, &udmi->dis.rcItem, dwFormat);
    SetBkMode(udmi->um.hDC, nModeOld);
    SetTextColor(udmi->um.hDC, crTextOld);
    return TRUE;
  }
  else if (uMsg == WM_NCPAINT || uMsg == WM_NCACTIVATE)
  {
    MENUBARINFO mbi;
    RECT rcWindow;
    RECT rcLine;
    HBRUSH hBrush;
    HDC hDC;

    if (hWndMdiClient)
      *lResult=DefFrameProcW(hWnd, hWndMdiClient, uMsg, wParam, lParam);
    else
      *lResult=DefWindowProcW(hWnd, uMsg, wParam, lParam);

    //System draws light line under the menu bar
    mbi.cbSize=sizeof(MENUBARINFO);
    if (GetMenu(hWnd) && !IsIconic(hWnd) && GetMenuBarInfo(hWnd, OBJID_MENU, 0, &mbi) && GetWindowRect(hWnd, &rcWindow))
    {
      rcLine.left=mbi.rcBar.left - rcWindow.left;
      rcLine.right=mbi.rcBar.right - rcWindow.left;
      rcLine.top=mbi.rcBar.bottom - rcWindow.top;
      rcLine.bottom=rcLine.top + 1;

      if (hDC=GetWindowDC(hWnd))
      {
        if (hBrush=CreateSolidBrush(UIThemeGetColor(UITC_MENU)))
        {
          FillRect(hDC, &rcLine, hBrush);
          DeleteObject(hBrush);
        }
        ReleaseDC(hWnd, hDC);
      }
    }
    return TRUE;
  }
  return FALSE;
}

/********************************************************************
 *
 *  UIThemeIsDrawn
 *
 *Check that controls must be drawn with colors of the current theme.
 *
 *Returns: TRUE   draw with theme colors.
 *         FALSE  standard theme is active.
 ********************************************************************/
BOOL UIThemeIsDrawn()
{
  return (lpUIThemeCurrent != NULL);
}

/********************************************************************
 *
 *  UIThemeFillRect
 *
 *Fill rectangle with color of the current theme.
 *
 *[in] HDC hDC      Device context.
 *[in] int nLeft    Left coordinate.
 *[in] int nTop     Top coordinate.
 *[in] int nRight   Right coordinate.
 *[in] int nBottom  Bottom coordinate.
 *[in] int nColor   See UITC_* defines.
 ********************************************************************/
void UIThemeFillRect(HDC hDC, int nLeft, int nTop, int nRight, int nBottom, int nColor)
{
  RECT rc;
  HBRUSH hBrush;

  rc.left=nLeft;
  rc.top=nTop;
  rc.right=nRight;
  rc.bottom=nBottom;

  if (hBrush=CreateSolidBrush(UIThemeGetColor(nColor)))
  {
    FillRect(hDC, &rc, hBrush);
    DeleteObject(hBrush);
  }
}

/********************************************************************
 *
 *  UIThemeStatusMessages
 *
 *Draw status bar with colors of the current theme.
 *
 *[in] HWND hWnd          Status bar handle.
 *[in] UINT uMsg          Message.
 *[in] WPARAM wParam      First message parameter.
 *[in] LPARAM lParam      Second message parameter.
 *[out] LRESULT *lResult  Message result.
 *
 *Returns: TRUE   message is processed.
 *         FALSE  message is not processed.
 ********************************************************************/
BOOL UIThemeStatusMessages(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, LRESULT *lResult)
{
  if (!UIThemeIsDrawn())
    return FALSE;

  if (uMsg == WM_ERASEBKGND)
  {
    *lResult=1;
    return TRUE;
  }
  else if (uMsg == WM_SIZE)
  {
    //Size grip is moved
    InvalidateRect(hWnd, NULL, FALSE);
  }
  else if (uMsg == WM_PAINT)
  {
    PAINTSTRUCT ps;
    DRAWITEMSTRUCT dis;
    RECT rcClient;
    RECT rcPart;
    HDC hDC;
    HBITMAP hBitmap;
    HBITMAP hBitmapOld;
    HFONT hFont;
    HFONT hFontOld=NULL;
    HICON hIcon;
    wchar_t *wszText;
    wchar_t *wpText;
    LRESULT lTextData;
    DWORD dwLength;
    DWORD dwFormat;
    int nPartCount;
    int i;
    int x;
    int y;

    if (BeginPaint(hWnd, &ps))
    {
      GetClientRect(hWnd, &rcClient);
      hDC=CreateCompatibleDC(ps.hdc);
      hBitmap=CreateCompatibleBitmap(ps.hdc, rcClient.right, rcClient.bottom);
      hBitmapOld=(HBITMAP)SelectObject(hDC, hBitmap);
      if (hFont=(HFONT)SendMessage(hWnd, WM_GETFONT, 0, 0))
        hFontOld=(HFONT)SelectObject(hDC, hFont);
      SetBkMode(hDC, TRANSPARENT);
      SetTextColor(hDC, UIThemeGetColor(UITC_FACETEXT));

      UIThemeFillRect(hDC, 0, 0, rcClient.right, rcClient.bottom, UITC_FACE);
      UIThemeFillRect(hDC, 0, 0, rcClient.right, 1, UITC_BORDER);

      //Parts
      nPartCount=(int)SendMessage(hWnd, SB_GETPARTS, 0, 0);

      for (i=0; i < nPartCount; ++i)
      {
        if (!SendMessage(hWnd, SB_GETRECT, i, (LPARAM)&rcPart))
          continue;
        if (i < nPartCount - 1)
          UIThemeFillRect(hDC, rcPart.right, rcPart.top, rcPart.right + 1, rcPart.bottom, UITC_BORDER);

        dwLength=(DWORD)SendMessage(hWnd, SB_GETTEXTLENGTHW, i, 0);

        if (wszText=(wchar_t *)API_HeapAlloc(hHeap, HEAP_ZERO_MEMORY, (LOWORD(dwLength) + 1) * sizeof(wchar_t)))
        {
          lTextData=SendMessage(hWnd, SB_GETTEXTW, i, (LPARAM)wszText);

          if (HIWORD(dwLength) & SBT_OWNERDRAW)
          {
            xmemset(&dis, 0, sizeof(DRAWITEMSTRUCT));
            dis.CtlID=GetDlgCtrlID(hWnd);
            dis.itemID=i;
            dis.hwndItem=hWnd;
            dis.hDC=hDC;
            dis.rcItem=rcPart;
            dis.itemData=lTextData;
            SendMessage(GetParent(hWnd), WM_DRAWITEM, dis.CtlID, (LPARAM)&dis);
          }
          else
          {
            rcPart.left+=2;

            if (hIcon=(HICON)SendMessage(hWnd, SB_GETICON, i, 0))
            {
              x=GetSystemMetrics(SM_CXSMICON);
              y=GetSystemMetrics(SM_CYSMICON);
              DrawIconEx(hDC, rcPart.left, (rcPart.top + rcPart.bottom - y) / 2, hIcon, x, y, 0, NULL, DI_NORMAL);
              rcPart.left+=x + 2;
            }

            //One leading tab centers the text, two leading tabs align it to the right
            wpText=wszText;
            dwFormat=DT_LEFT;
            if (*wpText == L'\t')
            {
              dwFormat=DT_CENTER;
              if (*++wpText == L'\t')
              {
                dwFormat=DT_RIGHT;
                ++wpText;
              }
            }
            DrawTextW(hDC, wpText, -1, &rcPart, dwFormat|DT_VCENTER|DT_SINGLELINE|DT_NOPREFIX);
          }
          API_HeapFree(hHeap, 0, (LPVOID)wszText);
        }
      }

      //Size grip
      if ((GetWindowLongPtrA(hWnd, GWL_STYLE) & SBARS_SIZEGRIP) && !IsZoomed(GetParent(hWnd)))
        UIThemeDrawGrip(hDC, &rcClient);

      BitBlt(ps.hdc, 0, 0, rcClient.right, rcClient.bottom, hDC, 0, 0, SRCCOPY);
      if (hFontOld) SelectObject(hDC, hFontOld);
      SelectObject(hDC, hBitmapOld);
      DeleteObject(hBitmap);
      DeleteDC(hDC);
      EndPaint(hWnd, &ps);
    }
    *lResult=0;
    return TRUE;
  }
  return FALSE;
}

/********************************************************************
 *
 *  UIThemeTabMessages
 *
 *Draw tab control with colors of the current theme.
 *
 *[in] HWND hWnd          Tab control handle.
 *[in] UINT uMsg          Message.
 *[in] WPARAM wParam      First message parameter.
 *[in] LPARAM lParam      Second message parameter.
 *[out] LRESULT *lResult  Message result.
 *
 *Returns: TRUE   message is processed.
 *         FALSE  message is not processed.
 ********************************************************************/
BOOL UIThemeTabMessages(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, LRESULT *lResult)
{
  if (!UIThemeIsDrawn())
    return FALSE;

  if (uMsg == WM_ERASEBKGND)
  {
    *lResult=1;
    return TRUE;
  }
  else if (uMsg == WM_PAINT)
  {
    PAINTSTRUCT ps;
    TCHITTESTINFO thti;
    TCITEMW tcItem;
    RECT rcClient;
    RECT rcItem;
    RECT rcText;
    HDC hDC;
    HBITMAP hBitmap;
    HBITMAP hBitmapOld;
    HFONT hFont;
    HFONT hFontOld=NULL;
    HIMAGELIST hImageList;
    wchar_t wszItem[MAX_PATH];
    int nItemCount;
    int nItemSel;
    int nItemHot=-1;
    int nImageWidth=0;
    int nImageHeight=0;
    int nGap=GetSystemMetrics(SM_CXEDGE) * 2;
    int nWidth;
    int nColor;
    int i;
    int x;

    if (BeginPaint(hWnd, &ps))
    {
      GetClientRect(hWnd, &rcClient);
      hDC=CreateCompatibleDC(ps.hdc);
      hBitmap=CreateCompatibleBitmap(ps.hdc, rcClient.right, rcClient.bottom);
      hBitmapOld=(HBITMAP)SelectObject(hDC, hBitmap);
      if (hFont=(HFONT)SendMessage(hWnd, WM_GETFONT, 0, 0))
        hFontOld=(HFONT)SelectObject(hDC, hFont);
      SetBkMode(hDC, TRANSPARENT);
      UIThemeFillRect(hDC, 0, 0, rcClient.right, rcClient.bottom, UITC_FACE);

      if (hImageList=(HIMAGELIST)SendMessage(hWnd, TCM_GETIMAGELIST, 0, 0))
        ImageList_GetIconSize(hImageList, &nImageWidth, &nImageHeight);
      nItemCount=(int)SendMessage(hWnd, TCM_GETITEMCOUNT, 0, 0);
      nItemSel=(int)SendMessage(hWnd, TCM_GETCURSEL, 0, 0);

      //Tab under cursor
      GetCursorPos(&thti.pt);
      if (WindowFromPoint(thti.pt) == hWnd)
      {
        ScreenToClient(hWnd, &thti.pt);
        nItemHot=(int)SendMessage(hWnd, TCM_HITTEST, 0, (LPARAM)&thti);
      }

      for (i=0; i < nItemCount; ++i)
      {
        if (!SendMessage(hWnd, TCM_GETITEMRECT, i, (LPARAM)&rcItem))
          continue;
        if (rcItem.right <= rcClient.left || rcItem.left >= rcClient.right)
          continue;

        if (i == nItemSel)
          nColor=UITC_TABACTIVE;
        else if (i == nItemHot)
          nColor=UITC_HOT;
        else
          nColor=UITC_TAB;
        UIThemeFillRect(hDC, rcItem.left, rcItem.top, rcItem.right, rcItem.bottom, UITC_BORDER);
        UIThemeFillRect(hDC, rcItem.left + 1, rcItem.top + 1, rcItem.right - 1, rcItem.bottom - 1, nColor);

        wszItem[0]=L'\0';
        tcItem.mask=TCIF_TEXT|TCIF_IMAGE;
        tcItem.pszText=wszItem;
        tcItem.cchTextMax=MAX_PATH;
        tcItem.iImage=-1;
        SendMessage(hWnd, TCM_GETITEMW, i, (LPARAM)&tcItem);

        //Icon and text are centered
        SetRectEmpty(&rcText);
        DrawTextW(hDC, wszItem, -1, &rcText, DT_CALCRECT|DT_SINGLELINE);
        nWidth=wszItem[0]?rcText.right:0;
        if (hImageList && tcItem.iImage >= 0)
          nWidth+=nImageWidth + (wszItem[0]?nGap:0);
        x=max(rcItem.left + nGap, (rcItem.left + rcItem.right - nWidth) / 2);

        if (hImageList && tcItem.iImage >= 0)
        {
          ImageList_Draw(hImageList, tcItem.iImage, hDC, x, (rcItem.top + rcItem.bottom - nImageHeight) / 2, ILD_TRANSPARENT);
          x+=nImageWidth + nGap;
        }
        rcItem.left=x;
        SetTextColor(hDC, UIThemeGetColor((i == nItemSel)?UITC_WINDOWTEXT:UITC_FACETEXT));
        DrawTextW(hDC, wszItem, -1, &rcItem, DT_LEFT|DT_VCENTER|DT_SINGLELINE);
      }

      BitBlt(ps.hdc, 0, 0, rcClient.right, rcClient.bottom, hDC, 0, 0, SRCCOPY);
      if (hFontOld) SelectObject(hDC, hFontOld);
      SelectObject(hDC, hBitmapOld);
      DeleteObject(hBitmap);
      DeleteDC(hDC);
      EndPaint(hWnd, &ps);
    }
    *lResult=0;
    return TRUE;
  }
  return FALSE;
}

/********************************************************************
 *
 *  UIThemeSetScroll
 *
 *Set dark or usual scroll bars of the window according to the current theme.
 *
 *[in] HWND hWnd  Window handle.
 ********************************************************************/
void UIThemeSetScroll(HWND hWnd)
{
  if (hWnd && SetPreferredAppModePtr && SetWindowThemePtr)
  {
    SetWindowThemePtr(hWnd, (UIThemeGetType() == UITT_DARK)?L"DarkMode_Explorer":NULL, NULL);
    SetWindowPos(hWnd, NULL, 0, 0, 0, 0, SWP_NOMOVE|SWP_NOSIZE|SWP_NOZORDER|SWP_NOACTIVATE|SWP_FRAMECHANGED);
  }
}

/********************************************************************
 *
 *  UIThemeDrawEdge
 *
 *Draw window edge and corner between scroll bars with colors of the current theme.
 *
 *[in] HWND hWnd  Window handle.
 *
 *Note:
 *  Call it after WM_NCPAINT default processing.
 ********************************************************************/
void UIThemeDrawEdge(HWND hWnd)
{
  RECT rc;
  HDC hDC;
  HBRUSH hBrush;
  DWORD dwStyle=(DWORD)GetWindowLongPtrA(hWnd, GWL_STYLE);
  DWORD dwExStyle=(DWORD)GetWindowLongPtrA(hWnd, GWL_EXSTYLE);
  int nEdge=0;
  int i;

  if (dwExStyle & WS_EX_CLIENTEDGE)
    nEdge=GetSystemMetrics(SM_CXEDGE);
  else if ((dwExStyle & WS_EX_STATICEDGE) || (dwStyle & WS_CAPTION) == WS_BORDER)
    nEdge=GetSystemMetrics(SM_CXBORDER);

  if (UIThemeIsDrawn() && GetWindowRect(hWnd, &rc))
  {
    OffsetRect(&rc, -rc.left, -rc.top);

    if (hDC=GetWindowDC(hWnd))
    {
      for (i=0; i < nEdge; ++i)
      {
        UIThemeFillRect(hDC, i, i, rc.right - i, i + 1, i?UITC_WINDOW:UITC_BORDER);
        UIThemeFillRect(hDC, i, rc.bottom - i - 1, rc.right - i, rc.bottom - i, i?UITC_WINDOW:UITC_BORDER);
        UIThemeFillRect(hDC, i, i, i + 1, rc.bottom - i, i?UITC_WINDOW:UITC_BORDER);
        UIThemeFillRect(hDC, rc.right - i - 1, i, rc.right - i, rc.bottom - i, i?UITC_WINDOW:UITC_BORDER);
      }

      //Corner has the same color as dark scroll bars of the system
      if ((dwStyle & WS_HSCROLL) && (dwStyle & WS_VSCROLL) && UIThemeGetType() == UITT_DARK)
      {
        rc.right-=nEdge;
        rc.bottom-=nEdge;
        rc.left=rc.right - GetSystemMetrics(SM_CXVSCROLL);
        rc.top=rc.bottom - GetSystemMetrics(SM_CYHSCROLL);

        if (hBrush=CreateSolidBrush(RGB(0x17, 0x17, 0x17)))
        {
          FillRect(hDC, &rc, hBrush);
          DeleteObject(hBrush);
        }
      }
      ReleaseDC(hWnd, hDC);
    }
  }
}

/********************************************************************
 *
 *  UIThemeGetFrameButtons
 *
 *Get buttons of the MDI child window.
 *
 *[in] HWND hWnd       MDI child window handle.
 *[out] RECT *rcMin    Rectangle of the minimize button in window coordinates.
 *[out] RECT *rcMax    Rectangle of the maximize button in window coordinates.
 *[out] RECT *rcClose  Rectangle of the close button in window coordinates.
 *
 *Returns: TRUE   success.
 *         FALSE  window doesn't have visible buttons.
 *
 *Note:
 *  WM_GETTITLEBARINFOEX returns places of the classic buttons, so find real places with WM_NCHITTEST.
 ********************************************************************/
BOOL UIThemeGetFrameButtons(HWND hWnd, RECT *rcMin, RECT *rcMax, RECT *rcClose)
{
  RECT rcWindow;
  RECT rcClient;
  RECT *rcButton;
  int nHit;
  int nCaption;
  int x;
  int y;

  SetRectEmpty(rcMin);
  SetRectEmpty(rcMax);
  SetRectEmpty(rcClose);
  if (!GetWindowRect(hWnd, &rcWindow))
    return FALSE;
  if (IsIconic(hWnd))
    nCaption=rcWindow.bottom - rcWindow.top;
  else
  {
    GetClientRect(hWnd, &rcClient);
    MapWindowPoints(hWnd, NULL, (POINT *)&rcClient, 2);
    nCaption=rcClient.top - rcWindow.top;
  }

  //Horizontal bounds
  y=rcWindow.top + nCaption / 2;
  for (x=rcWindow.right - 1; x >= rcWindow.left; --x)
  {
    nHit=(int)DefWindowProcW(hWnd, WM_NCHITTEST, 0, MAKELPARAM(x, y));
    if (nHit == HTCLOSE)
      rcButton=rcClose;
    else if (nHit == HTMAXBUTTON)
      rcButton=rcMax;
    else if (nHit == HTMINBUTTON)
      rcButton=rcMin;
    else if (IsRectEmpty(rcMin))
      continue;
    else
      break;

    if (!rcButton->right)
      rcButton->right=x - rcWindow.left + 1;
    rcButton->left=x - rcWindow.left;
    rcButton->bottom=1;
  }
  if (IsRectEmpty(rcMin) || IsRectEmpty(rcMax) || IsRectEmpty(rcClose))
    return FALSE;

  //Vertical bounds
  x=rcWindow.left + (rcClose->left + rcClose->right) / 2;
  for (y=nCaption / 2; y > 0 && DefWindowProcW(hWnd, WM_NCHITTEST, 0, MAKELPARAM(x, rcWindow.top + y - 1)) == HTCLOSE; --y);
  rcMin->top=rcMax->top=rcClose->top=y;
  for (y=nCaption / 2; y < nCaption && DefWindowProcW(hWnd, WM_NCHITTEST, 0, MAKELPARAM(x, rcWindow.top + y)) == HTCLOSE; ++y);
  rcMin->bottom=rcMax->bottom=rcClose->bottom=y;
  return TRUE;
}

/********************************************************************
 *
 *  UIThemeDrawFrameButton
 *
 *Draw button of the MDI child window.
 *
 *[in] HDC hDC         Device context.
 *[in] const RECT *rc  Button rectangle.
 *[in] int nButton     HTMINBUTTON, HTMAXBUTTON or HTCLOSE.
 *[in] BOOL bRestore   TRUE   draw restore sign.
 *                     FALSE  draw sign of the button.
 *[in] BOOL bHot       TRUE   button is under cursor.
 *                     FALSE  button isn't under cursor.
 *[in] int nTextColor  Color of the sign, see UITC_* defines.
 ********************************************************************/
void UIThemeDrawFrameButton(HDC hDC, const RECT *rc, int nButton, BOOL bRestore, BOOL bHot, int nTextColor)
{
  HPEN hPen;
  HPEN hPenOld;
  HBRUSH hBrushOld;
  int nSize=MulDiv(GetSystemMetrics(SM_CXSMICON), 10, 16);
  int nWidth=max(GetSystemMetrics(SM_CXSMICON) / 16, 1);
  int nShift=nSize / 5;
  int x=(rc->left + rc->right - nSize) / 2;
  int y=(rc->top + rc->bottom - nSize) / 2;

  if (bHot)
    UIThemeFillRect(hDC, rc->left, rc->top, rc->right, rc->bottom, UITC_BORDER);

  if (hPen=CreatePen(PS_SOLID, nWidth, UIThemeGetColor(bHot?UITC_FACETEXT:nTextColor)))
  {
    hPenOld=(HPEN)SelectObject(hDC, hPen);
    hBrushOld=(HBRUSH)SelectObject(hDC, GetStockObject(NULL_BRUSH));

    if (nButton == HTCLOSE)
    {
      MoveToEx(hDC, x, y, NULL);
      LineTo(hDC, x + nSize, y + nSize);
      MoveToEx(hDC, x, y + nSize - 1, NULL);
      LineTo(hDC, x + nSize, y - 1);
    }
    else if (bRestore)
    {
      Rectangle(hDC, x, y + nShift, x + nSize - nShift, y + nSize);
      MoveToEx(hDC, x + nShift, y + nShift, NULL);
      LineTo(hDC, x + nShift, y);
      LineTo(hDC, x + nSize - 1, y);
      LineTo(hDC, x + nSize - 1, y + nSize - nShift - 1);
      LineTo(hDC, x + nSize - nShift - 1, y + nSize - nShift - 1);
    }
    else if (nButton == HTMAXBUTTON)
      Rectangle(hDC, x, y, x + nSize, y + nSize);
    else
    {
      MoveToEx(hDC, x, y + nSize / 2, NULL);
      LineTo(hDC, x + nSize, y + nSize / 2);
    }
    SelectObject(hDC, hBrushOld);
    SelectObject(hDC, hPenOld);
    DeleteObject(hPen);
  }
}

/********************************************************************
 *
 *  UIThemeDrawFrameWindow
 *
 *Draw caption and borders of the MDI child window with colors of the current theme.
 *
 *[in] HWND hWnd  MDI child window handle.
 ********************************************************************/
void UIThemeDrawFrameWindow(HWND hWnd)
{
  wchar_t wszText[MAX_PATH];
  NONCLIENTMETRICSW ncm;
  WINDOWINFO wi;
  RECT rcWindow;
  RECT rcClient;
  RECT rcMin;
  RECT rcMax;
  RECT rcClose;
  RECT rcText;
  HDC hDC;
  HDC hMemDC;
  HBITMAP hBitmap;
  HBITMAP hBitmapOld;
  HFONT hFont;
  HFONT hFontOld;
  HICON hIcon;
  BOOL bIconic=IsIconic(hWnd);
  int nBackColor;
  int nTextColor;
  int nIconSize=GetSystemMetrics(SM_CXSMICON);
  int nHot=(hWndUIThemeHot == hWnd)?nUIThemeHot:HTNOWHERE;

  wi.cbSize=sizeof(WINDOWINFO);
  if (!GetWindowInfo(hWnd, &wi) || !UIThemeGetFrameButtons(hWnd, &rcMin, &rcMax, &rcClose))
    return;
  nBackColor=(wi.dwWindowStatus & WS_ACTIVECAPTION)?UITC_HOT:UITC_FACE;
  nTextColor=(wi.dwWindowStatus & WS_ACTIVECAPTION)?UITC_CAPTIONTEXT:UITC_GRAYTEXT;

  rcWindow=wi.rcWindow;
  rcClient=wi.rcClient;
  OffsetRect(&rcClient, -rcWindow.left, -rcWindow.top);
  OffsetRect(&rcWindow, -rcWindow.left, -rcWindow.top);
  if (bIconic)
    SetRect(&rcClient, 0, rcWindow.bottom, rcWindow.right, rcWindow.bottom);

  if (hDC=GetWindowDC(hWnd))
  {
    //Borders
    UIThemeFillRect(hDC, 0, rcClient.top, rcClient.left, rcWindow.bottom, nBackColor);
    UIThemeFillRect(hDC, rcClient.right, rcClient.top, rcWindow.right, rcWindow.bottom, nBackColor);
    UIThemeFillRect(hDC, rcClient.left, rcClient.bottom, rcClient.right, rcWindow.bottom, nBackColor);

    //Caption
    if (hMemDC=CreateCompatibleDC(hDC))
    {
      if (hBitmap=CreateCompatibleBitmap(hDC, rcWindow.right, rcClient.top))
      {
        hBitmapOld=(HBITMAP)SelectObject(hMemDC, hBitmap);
        UIThemeFillRect(hMemDC, 0, 0, rcWindow.right, rcClient.top, nBackColor);

        rcText.left=(int)wi.cxWindowBorders;
        rcText.top=rcClose.top;
        rcText.right=rcMin.left - nIconSize / 4;
        rcText.bottom=rcClose.bottom;
        hIcon=(HICON)SendMessage(hWnd, WM_GETICON, ICON_SMALL, 0);

        //Minimized window doesn't have place for the icon
        if (hIcon && rcText.left + nIconSize <= rcMin.left)
        {
          DrawIconEx(hMemDC, rcText.left, (rcText.top + rcText.bottom - nIconSize) / 2, hIcon, nIconSize, nIconSize, 0, NULL, DI_NORMAL);
          rcText.left+=nIconSize + nIconSize / 4;
        }

        ncm.cbSize=sizeof(NONCLIENTMETRICSW);
        if (SystemParametersInfoW(SPI_GETNONCLIENTMETRICS, sizeof(NONCLIENTMETRICSW), &ncm, 0))
          hFont=CreateFontIndirectW(&ncm.lfCaptionFont);
        else
          hFont=NULL;
        hFontOld=(HFONT)SelectObject(hMemDC, hFont?hFont:GetStockObject(DEFAULT_GUI_FONT));
        SetBkMode(hMemDC, TRANSPARENT);
        SetTextColor(hMemDC, UIThemeGetColor(nTextColor));
        GetWindowTextW(hWnd, wszText, MAX_PATH);
        DrawTextW(hMemDC, wszText, -1, &rcText, DT_LEFT|DT_VCENTER|DT_SINGLELINE|DT_NOPREFIX|DT_END_ELLIPSIS);
        SelectObject(hMemDC, hFontOld);
        if (hFont) DeleteObject(hFont);

        UIThemeDrawFrameButton(hMemDC, &rcMin, HTMINBUTTON, bIconic, nHot == HTMINBUTTON, nTextColor);
        UIThemeDrawFrameButton(hMemDC, &rcMax, HTMAXBUTTON, IsZoomed(hWnd), nHot == HTMAXBUTTON, nTextColor);
        UIThemeDrawFrameButton(hMemDC, &rcClose, HTCLOSE, FALSE, nHot == HTCLOSE, nTextColor);

        BitBlt(hDC, 0, 0, rcWindow.right, rcClient.top, hMemDC, 0, 0, SRCCOPY);
        SelectObject(hMemDC, hBitmapOld);
        DeleteObject(hBitmap);
      }
      DeleteDC(hMemDC);
    }
    UIThemeDrawFrame(hDC, &rcWindow, UITC_BORDER);
    ReleaseDC(hWnd, hDC);
  }
}

/********************************************************************
 *
 *  UIThemeSetFrameHot
 *
 *Set button of the MDI child window that is under cursor.
 *
 *[in] HWND hWnd    MDI child window handle.
 *[in] int nButton  HTMINBUTTON, HTMAXBUTTON, HTCLOSE. Other value removes hot state.
 ********************************************************************/
void UIThemeSetFrameHot(HWND hWnd, int nButton)
{
  HWND hWndOld=hWndUIThemeHot;

  if (nButton != HTMINBUTTON && nButton != HTMAXBUTTON && nButton != HTCLOSE)
  {
    nButton=HTNOWHERE;
    hWnd=NULL;
  }
  if (hWndUIThemeHot != hWnd || nUIThemeHot != nButton)
  {
    hWndUIThemeHot=hWnd;
    nUIThemeHot=nButton;
    if (hWndOld && hWndOld != hWnd && IsWindow(hWndOld))
      UIThemeDrawFrameWindow(hWndOld);
    if (hWnd)
      UIThemeDrawFrameWindow(hWnd);
  }
}

/********************************************************************
 *
 *  UIThemeFrameMessages
 *
 *Draw MDI child window with colors of the current theme.
 *
 *[in] HWND hWnd          MDI child window handle.
 *[in] UINT uMsg          Message.
 *[in] WPARAM wParam      First message parameter.
 *[in] LPARAM lParam      Second message parameter.
 *[out] LRESULT *lResult  Message result.
 *
 *Returns: TRUE   message is processed.
 *         FALSE  message is not processed.
 ********************************************************************/
BOOL UIThemeFrameMessages(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, LRESULT *lResult)
{
  if (!UIThemeIsDrawn())
    return FALSE;

  if (uMsg == WM_NCPAINT || uMsg == WM_NCUAHDRAWCAPTION || uMsg == WM_NCUAHDRAWFRAME)
  {
    UIThemeDrawFrameWindow(hWnd);
    *lResult=0;
    return TRUE;
  }
  else if (uMsg == WM_NCACTIVATE)
  {
    //With -1 system changes state of the window, but doesn't draw it
    *lResult=DefMDIChildProcW(hWnd, uMsg, wParam, -1);
    UIThemeDrawFrameWindow(hWnd);
    return TRUE;
  }
  else if (uMsg == WM_NCMOUSEMOVE)
  {
    TRACKMOUSEEVENT tme;

    UIThemeSetFrameHot(hWnd, (int)wParam);
    if (hWndUIThemeHot)
    {
      tme.cbSize=sizeof(TRACKMOUSEEVENT);
      tme.dwFlags=TME_LEAVE|TME_NONCLIENT_UI;
      tme.hwndTrack=hWnd;
      tme.dwHoverTime=0;
      TrackMouseEvent(&tme);
    }
    *lResult=0;
    return TRUE;
  }
  else if (uMsg == WM_NCMOUSELEAVE_UI)
  {
    UIThemeSetFrameHot(NULL, HTNOWHERE);
  }
  else if (uMsg == WM_NCLBUTTONDOWN && (wParam == HTMINBUTTON || wParam == HTMAXBUTTON || wParam == HTCLOSE))
  {
    MSG msg;
    POINT pt;
    WPARAM wCommand;
    BOOL bClick=FALSE;

    //System draws buttons while mouse is pressed, so track mouse here
    UIThemeSetFrameHot(hWnd, (int)wParam);
    SetCapture(hWnd);

    while (GetCapture() == hWnd)
    {
      if (GetMessageW(&msg, NULL, 0, 0) <= 0)
      {
        PostQuitMessage((int)msg.wParam);
        break;
      }
      if (msg.message == WM_MOUSEMOVE || msg.message == WM_LBUTTONUP)
      {
        GetCursorPos(&pt);
        bClick=((WPARAM)SendMessage(hWnd, WM_NCHITTEST, 0, MAKELPARAM(pt.x, pt.y)) == wParam);
        UIThemeSetFrameHot(hWnd, bClick?(int)wParam:HTNOWHERE);
        if (msg.message == WM_LBUTTONUP)
          break;
        bClick=FALSE;
      }
      else
      {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
      }
    }
    if (GetCapture() == hWnd)
      ReleaseCapture();
    UIThemeSetFrameHot(NULL, HTNOWHERE);

    if (bClick)
    {
      if (wParam == HTCLOSE)
        wCommand=SC_CLOSE;
      else if (wParam == HTMINBUTTON)
        wCommand=IsIconic(hWnd)?SC_RESTORE:SC_MINIMIZE;
      else
        wCommand=IsZoomed(hWnd)?SC_RESTORE:SC_MAXIMIZE;
      SendMessage(hWnd, WM_SYSCOMMAND, wCommand, MAKELPARAM(pt.x, pt.y));
    }
    *lResult=0;
    return TRUE;
  }
  else if (uMsg == WM_SETTEXT || uMsg == WM_SETICON || uMsg == WM_SYSCOMMAND || uMsg == WM_NCLBUTTONDOWN)
  {
    //System draws caption in these messages
    *lResult=DefMDIChildProcW(hWnd, uMsg, wParam, lParam);
    if (IsWindow(hWnd) && IsWindowVisible(hWnd))
      UIThemeDrawFrameWindow(hWnd);
    return TRUE;
  }
  return FALSE;
}

/********************************************************************
 *
 *  UIThemeSubclass
 *
 *Set window procedure that draws control with colors of the current theme.
 *
 *[in] HWND hWnd         Window handle.
 *[in] WNDPROC lpfnProc  New window procedure.
 *
 *Note:
 *  Old procedure is stored in the window property. If window already has it, function do nothing.
 ********************************************************************/
void UIThemeSubclass(HWND hWnd, WNDPROC lpfnProc)
{
  if (!GetPropA(hWnd, UITHEME_PROP))
  {
    SetPropA(hWnd, UITHEME_PROP, (HANDLE)GetWindowLongPtrW(hWnd, GWLP_WNDPROC));
    SetWindowLongPtrW(hWnd, GWLP_WNDPROC, (LONG_PTR)lpfnProc);
  }
}

/********************************************************************
 *
 *  UIThemeCallProc
 *
 *Call old window procedure of the control.
 *
 *[in] HWND hWnd      Window handle.
 *[in] UINT uMsg      Message.
 *[in] WPARAM wParam  First message parameter.
 *[in] LPARAM lParam  Second message parameter.
 *
 *Returns: message result.
 ********************************************************************/
LRESULT UIThemeCallProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
  WNDPROC lpfnOldProc=(WNDPROC)GetPropA(hWnd, UITHEME_PROP);

  if (uMsg == WM_NCDESTROY)
    RemovePropA(hWnd, UITHEME_PROP);
  if (lpfnOldProc)
    return CallWindowProcW(lpfnOldProc, hWnd, uMsg, wParam, lParam);
  return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

/********************************************************************
 *
 *  UIThemeIsControl
 *
 *Check that window is a dialog or a control that is drawn with colors of the current theme.
 *
 *[in] HWND hWnd  Window handle.
 *
 *Returns: TRUE   window is drawn with theme colors.
 *         FALSE  window is drawn by the system.
 ********************************************************************/
BOOL UIThemeIsControl(HWND hWnd)
{
  return (UIThemeIsDrawn() && GetPropA(hWnd, UITHEME_PROP));
}

/********************************************************************
 *
 *  UIThemeDrawFrame
 *
 *Draw one pixel frame with color of the current theme.
 *
 *[in] HDC hDC         Device context.
 *[in] const RECT *rc  Frame rectangle.
 *[in] int nColor      See UITC_* defines.
 ********************************************************************/
void UIThemeDrawFrame(HDC hDC, const RECT *rc, int nColor)
{
  UIThemeFillRect(hDC, rc->left, rc->top, rc->right, rc->top + 1, nColor);
  UIThemeFillRect(hDC, rc->left, rc->bottom - 1, rc->right, rc->bottom, nColor);
  UIThemeFillRect(hDC, rc->left, rc->top, rc->left + 1, rc->bottom, nColor);
  UIThemeFillRect(hDC, rc->right - 1, rc->top, rc->right, rc->bottom, nColor);
}

/********************************************************************
 *
 *  UIThemeDrawGrip
 *
 *Draw size grip with color of the current theme.
 *
 *[in] HDC hDC               Device context.
 *[in] const RECT *rcClient  Client rectangle of the window.
 ********************************************************************/
void UIThemeDrawGrip(HDC hDC, const RECT *rcClient)
{
  int nSize=GetSystemMetrics(SM_CXVSCROLL) / 5;
  int nDot=(nSize + 1) / 2;
  int x;
  int y;

  for (y=0; y < 3; ++y)
  {
    for (x=0; x < 3 - y; ++x)
      UIThemeFillRect(hDC, rcClient->right - (x + 1) * nSize, rcClient->bottom - (y + 1) * nSize, rcClient->right - (x + 1) * nSize + nDot, rcClient->bottom - (y + 1) * nSize + nDot, UITC_GRAYTEXT);
  }
}

/********************************************************************
 *
 *  UIThemeDrawTrackbar
 *
 *Draw channel of the trackbar control with colors of the current theme.
 *
 *[in] NMCUSTOMDRAW *nmcd  Parameter of the NM_CUSTOMDRAW notification.
 *
 *Returns: notification result, see CDRF_* defines.
 ********************************************************************/
LRESULT UIThemeDrawTrackbar(NMCUSTOMDRAW *nmcd)
{
  if (nmcd->dwDrawStage == CDDS_PREPAINT)
    return CDRF_NOTIFYITEMDRAW;
  if (nmcd->dwDrawStage == CDDS_ITEMPREPAINT && nmcd->dwItemSpec == TBCD_CHANNEL)
  {
    FillRect(nmcd->hdc, &nmcd->rc, hUIThemeWindowBrush);
    UIThemeDrawFrame(nmcd->hdc, &nmcd->rc, UITC_BORDER);
    return CDRF_SKIPDEFAULT;
  }
  return CDRF_DODEFAULT;
}

/********************************************************************
 *
 *  UIThemeDialogProc
 *
 *Dialog procedure. Set colors of the dialog and its controls.
 *
 *[in] HWND hWnd      Window handle.
 *[in] UINT uMsg      Message.
 *[in] WPARAM wParam  First message parameter.
 *[in] LPARAM lParam  Second message parameter.
 *
 *Returns: message result.
 ********************************************************************/
LRESULT CALLBACK UIThemeDialogProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
  if (UIThemeIsDrawn())
  {
    if (uMsg == WM_CTLCOLORDLG || uMsg == WM_CTLCOLORSTATIC || uMsg == WM_CTLCOLORBTN)
    {
      SetTextColor((HDC)wParam, UIThemeGetColor(IsWindowEnabled((HWND)lParam)?UITC_FACETEXT:UITC_GRAYTEXT));
      SetBkColor((HDC)wParam, UIThemeGetColor(UITC_FACE));
      return (LRESULT)hUIThemeFaceBrush;
    }
    else if (uMsg == WM_CTLCOLOREDIT || uMsg == WM_CTLCOLORLISTBOX)
    {
      LRESULT lResult;

      //Dialog can set its own colors
      lResult=UIThemeCallProc(hWnd, uMsg, wParam, lParam);
      if (lResult && lResult != (LRESULT)GetSysColorBrush(COLOR_WINDOW))
        return lResult;

      SetTextColor((HDC)wParam, UIThemeGetColor(UITC_WINDOWTEXT));
      SetBkColor((HDC)wParam, UIThemeGetColor(UITC_WINDOW));
      return (LRESULT)hUIThemeWindowBrush;
    }
    else if (uMsg == WM_ERASEBKGND)
    {
      RECT rcClient;

      GetClientRect(hWnd, &rcClient);
      FillRect((HDC)wParam, &rcClient, hUIThemeFaceBrush);
      return 1;
    }
    else if (uMsg == WM_NOTIFY && ((NMHDR *)lParam)->code == NM_CUSTOMDRAW)
    {
      LRESULT lResult;
      wchar_t wszClass[MAX_PATH];

      //Dialog can draw control itself
      if (lResult=UIThemeCallProc(hWnd, uMsg, wParam, lParam))
        return lResult;

      GetClassNameW(((NMHDR *)lParam)->hwndFrom, wszClass, MAX_PATH);
      if (!xstrcmpiW(wszClass, L"msctls_trackbar32"))
        return UIThemeDrawTrackbar((NMCUSTOMDRAW *)lParam);
      return lResult;
    }
    else if (uMsg == WM_PAINT)
    {
      LRESULT lResult;
      RECT rcClient;
      DWORD dwStyle=(DWORD)GetWindowLongPtrW(hWnd, GWL_STYLE);
      HDC hDC;

      lResult=UIThemeCallProc(hWnd, uMsg, wParam, lParam);

      if ((dwStyle & WS_THICKFRAME) && !(dwStyle & WS_CHILD) && !IsZoomed(hWnd))
      {
        if (hDC=GetDCEx(hWnd, NULL, DCX_CACHE|DCX_CLIPCHILDREN))
        {
          GetClientRect(hWnd, &rcClient);
          UIThemeFillRect(hDC, rcClient.right - GetSystemMetrics(SM_CXVSCROLL), rcClient.bottom - GetSystemMetrics(SM_CYVSCROLL), rcClient.right, rcClient.bottom, UITC_FACE);
          UIThemeDrawGrip(hDC, &rcClient);
          ReleaseDC(hWnd, hDC);
        }
      }
      return lResult;
    }
  }
  return UIThemeCallProc(hWnd, uMsg, wParam, lParam);
}

/********************************************************************
 *
 *  UIThemeEdgeProc
 *
 *Procedure of the control that needs only its edge to be drawn.
 *
 *[in] HWND hWnd      Window handle.
 *[in] UINT uMsg      Message.
 *[in] WPARAM wParam  First message parameter.
 *[in] LPARAM lParam  Second message parameter.
 *
 *Returns: message result.
 ********************************************************************/
LRESULT CALLBACK UIThemeEdgeProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
  LRESULT lResult;

  lResult=UIThemeCallProc(hWnd, uMsg, wParam, lParam);
  if (uMsg == WM_NCPAINT)
    UIThemeDrawEdge(hWnd);
  else if (uMsg == WM_CTLCOLOREDIT && UIThemeIsDrawn())
  {
    //Label edit control of the tree or list. Program can set its own colors.
    if (!lResult || lResult == (LRESULT)GetSysColorBrush(COLOR_WINDOW))
    {
      SetTextColor((HDC)wParam, UIThemeGetColor(UITC_WINDOWTEXT));
      SetBkColor((HDC)wParam, UIThemeGetColor(UITC_WINDOW));
      return (LRESULT)hUIThemeWindowBrush;
    }
  }
  return lResult;
}

/********************************************************************
 *
 *  UIThemeListProc
 *
 *List control procedure. System sets COLOR_BTNFACE as background of the disabled list, see UIThemeSysColor.
 *
 *[in] HWND hWnd      Window handle.
 *[in] UINT uMsg      Message.
 *[in] WPARAM wParam  First message parameter.
 *[in] LPARAM lParam  Second message parameter.
 *
 *Returns: message result.
 ********************************************************************/
LRESULT CALLBACK UIThemeListProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
  LRESULT lResult;

  if (uMsg == WM_ENABLE)
    bUIThemeListEnable=TRUE;
  lResult=UIThemeEdgeProc(hWnd, uMsg, wParam, lParam);
  bUIThemeListEnable=FALSE;
  return lResult;
}

/********************************************************************
 *
 *  UIThemeSetTip
 *
 *Set tooltip colors according to the current theme.
 *
 *[in] HWND hWnd  Tooltip window handle.
 ********************************************************************/
void UIThemeSetTip(HWND hWnd)
{
  if (UIThemeIsDrawn())
  {
    //Tooltip with visual style ignores colors
    if (SetWindowThemePtr) SetWindowThemePtr(hWnd, L"", L"");
    SendMessage(hWnd, TTM_SETTIPBKCOLOR, UIThemeGetColor(UITC_FACE), 0);
    SendMessage(hWnd, TTM_SETTIPTEXTCOLOR, UIThemeGetColor(UITC_FACETEXT), 0);
  }
  else
  {
    if (SetWindowThemePtr) SetWindowThemePtr(hWnd, NULL, NULL);
    SendMessage(hWnd, TTM_SETTIPBKCOLOR, GetSysColor(COLOR_INFOBK), 0);
    SendMessage(hWnd, TTM_SETTIPTEXTCOLOR, GetSysColor(COLOR_INFOTEXT), 0);
  }
}

/********************************************************************
 *
 *  UIThemeTipProc
 *
 *Tooltip procedure.
 *
 *[in] HWND hWnd      Window handle.
 *[in] UINT uMsg      Message.
 *[in] WPARAM wParam  First message parameter.
 *[in] LPARAM lParam  Second message parameter.
 *
 *Returns: message result.
 ********************************************************************/
LRESULT CALLBACK UIThemeTipProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
  LRESULT lResult;

  lResult=UIThemeCallProc(hWnd, uMsg, wParam, lParam);

  if (uMsg == WM_CREATE)
  {
    UIThemeSetTip(hWnd);
  }
  else if ((uMsg == WM_PAINT || uMsg == WM_NCPAINT || uMsg == WM_PRINT) && UIThemeIsDrawn())
  {
    RECT rc;
    HDC hDC;

    //System draws edge with color of the text
    if (GetWindowRect(hWnd, &rc))
    {
      OffsetRect(&rc, -rc.left, -rc.top);

      if (uMsg == WM_PRINT)
        UIThemeDrawFrame((HDC)wParam, &rc, UITC_BORDER);
      else if (hDC=GetWindowDC(hWnd))
      {
        UIThemeDrawFrame(hDC, &rc, UITC_BORDER);
        ReleaseDC(hWnd, hDC);
      }
    }
  }
  return lResult;
}

/********************************************************************
 *
 *  UIThemeRecolorMenuArrow
 *
 *Change colors of the scroll arrow in the popup menu. See UITHEMEPIXELPROC.
 ********************************************************************/
BOOL UIThemeRecolorMenuArrow(DWORD *lpPixels, int nWidth, int nHeight)
{
  DWORD dwFace=UITHEME_PIXEL(GetSysColor(COLOR_MENU));
  DWORD dwLight=UITHEME_PIXEL(GetSysColor(COLOR_BTNHIGHLIGHT));
  DWORD dwShadow=UITHEME_PIXEL(GetSysColor(COLOR_BTNSHADOW));
  DWORD dwText=UITHEME_PIXEL(GetSysColor(COLOR_MENUTEXT));
  DWORD dwBk=lpPixels[nWidth * nHeight - 1] & 0x00FFFFFF;
  DWORD dwPixel;
  BOOL bDark=(UIThemeGetType() == UITT_DARK);
  BOOL bChanged=FALSE;
  int i;

  //Right side of the row has no arrow, so it is a menu background
  for (i=0; i < nWidth * nHeight; ++i)
  {
    dwPixel=lpPixels[i] & 0x00FFFFFF;

    if (dwPixel == dwFace || dwPixel == dwLight)
      dwPixel=dwBk;
    else if (bDark && dwPixel == dwShadow)
      dwPixel=UITHEME_PIXEL(UIThemeGetColor(UITC_GRAYTEXT));
    else if (bDark && dwPixel == dwText)
      dwPixel=UITHEME_PIXEL(UIThemeGetColor(UITC_MENUTEXT));
    else
      continue;

    lpPixels[i]=dwPixel;
    bChanged=TRUE;
  }
  return bChanged;
}

/********************************************************************
 *
 *  UIThemeMenuProc
 *
 *Popup menu procedure. System draws scroll arrows of the long menu with standard colors.
 *
 *[in] See WindowProc.
 *
 *Returns: message result.
 ********************************************************************/
LRESULT CALLBACK UIThemeMenuProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
  LRESULT lResult;

  lResult=UIThemeCallProc(hWnd, uMsg, wParam, lParam);

  if ((uMsg == WM_NCPAINT || uMsg == WM_PRINT || uMsg == WM_TIMER || (uMsg >= MN_FIRST_UI && uMsg <= MN_LAST_UI)) && UIThemeIsDrawn())
  {
    RECT rcWindow;
    RECT rcClient;
    RECT rc;
    HDC hDC;

    if (GetWindowRect(hWnd, &rcWindow) && GetClientRect(hWnd, &rcClient))
    {
      MapWindowPoints(hWnd, NULL, (POINT *)&rcClient, 2);
      OffsetRect(&rcClient, -rcWindow.left, -rcWindow.top);
      OffsetRect(&rcWindow, -rcWindow.left, -rcWindow.top);

      //Arrows are outside of the client area
      if (rcClient.top >= GetSystemMetrics(SM_CYMENUCHECK) && rcClient.right > rcClient.left)
      {
        if (hDC=(uMsg == WM_PRINT)?(HDC)wParam:GetWindowDC(hWnd))
        {
          SetRect(&rc, rcClient.left, 1, rcClient.right, rcClient.top);
          UIThemeRecolorDC(hDC, &rc, UIThemeRecolorMenuArrow);
          SetRect(&rc, rcClient.left, rcClient.bottom, rcClient.right, rcWindow.bottom - 1);
          UIThemeRecolorDC(hDC, &rc, UIThemeRecolorMenuArrow);

          if (uMsg != WM_PRINT)
            ReleaseDC(hWnd, hDC);
        }
      }
    }
  }
  return lResult;
}

/********************************************************************
 *
 *  UIThemeCBTProc
 *
 *Hook procedure. Subclass tooltips when they are created.
 *
 *[in] int iCode      Hook code.
 *[in] WPARAM wParam  First parameter.
 *[in] LPARAM lParam  Second parameter.
 *
 *Returns: result of the next hook procedure.
 *
 *Note:
 *  Tooltips are created by the system controls of the program and plugins when they are needed for the first time.
 ********************************************************************/
LRESULT CALLBACK UIThemeCBTProc(int iCode, WPARAM wParam, LPARAM lParam)
{
  wchar_t wszClass[MAX_PATH];

  if (iCode == HCBT_CREATEWND)
  {
    if (GetClassNameW((HWND)wParam, wszClass, MAX_PATH))
    {
      if (!xstrcmpiW(wszClass, L"tooltips_class32"))
        UIThemeSubclass((HWND)wParam, UIThemeTipProc);
      else if (!xstrcmpiW(wszClass, L"#32768"))
        UIThemeSubclass((HWND)wParam, UIThemeMenuProc);
      else if (lpfnUIThemeNextDialog && !xstrcmpiW(wszClass, L"#32770"))
      {
        UIThemeSubclass((HWND)wParam, lpfnUIThemeNextDialog);
        lpfnUIThemeNextDialog=NULL;
      }
    }
  }
  else if (iCode == HCBT_ACTIVATE)
  {
    //System color dialog, it can be opened by the plugin
    if (!GetPropA((HWND)wParam, UITHEME_PROP) && GetDlgItem((HWND)wParam, IDC_COLOR_RAINBOW_UI) && GetDlgItem((HWND)wParam, IDC_COLOR_ADD_UI) && GetDlgItem((HWND)wParam, IDC_COLOR_BOX_UI))
    {
      UIThemeSubclass((HWND)wParam, UIThemeColorProc);
      UIThemeSubclass(GetDlgItem((HWND)wParam, IDC_COLOR_BOX_UI), UIThemeColorBoxProc);
      UIThemeSubclass(GetDlgItem((HWND)wParam, IDC_COLOR_CUSTOM_UI), UIThemeColorBoxProc);
      UIThemeSetDialog((HWND)wParam);
    }
    //System message box, it can be shown by the plugin
    else if (!GetPropA((HWND)wParam, UITHEME_PROP) && UIThemeIsMessageBox((HWND)wParam))
    {
      UIThemeSetDialog((HWND)wParam);
    }
  }
  return CallNextHookEx(hUIThemeHook, iCode, wParam, lParam);
}

/********************************************************************
 *
 *  UIThemeEnumTipsProc
 *
 *Set colors of the existing tooltips.
 *
 *[in] HWND hWnd      Window handle.
 *[in] LPARAM lParam  Not used.
 *
 *Returns: TRUE  continue enumeration.
 ********************************************************************/
BOOL CALLBACK UIThemeEnumTipsProc(HWND hWnd, LPARAM lParam)
{
  wchar_t wszClass[MAX_PATH];

  if (GetClassNameW(hWnd, wszClass, MAX_PATH) && !xstrcmpiW(wszClass, L"tooltips_class32"))
  {
    UIThemeSubclass(hWnd, UIThemeTipProc);
    UIThemeSetTip(hWnd);
  }
  return TRUE;
}

/********************************************************************
 *
 *  UIThemeSetTips
 *
 *Set colors of all tooltips of the program and plugins according to the current theme.
 ********************************************************************/
void UIThemeSetTips()
{
  if (lpUIThemeCurrent)
  {
    if (!hUIThemeHook)
      hUIThemeHook=SetWindowsHookEx(WH_CBT, UIThemeCBTProc, NULL, GetCurrentThreadId());
  }
  else if (hUIThemeHook)
  {
    UnhookWindowsHookEx(hUIThemeHook);
    hUIThemeHook=NULL;
  }
  EnumThreadWindows(GetCurrentThreadId(), UIThemeEnumTipsProc, 0);
}

/********************************************************************
 *
 *  UIThemeButtonProc
 *
 *Button procedure. Draw push buttons, check boxes, radio buttons and group boxes.
 *
 *[in] HWND hWnd      Window handle.
 *[in] UINT uMsg      Message.
 *[in] WPARAM wParam  First message parameter.
 *[in] LPARAM lParam  Second message parameter.
 *
 *Returns: message result.
 ********************************************************************/
LRESULT CALLBACK UIThemeButtonProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
  LRESULT lResult;
  DWORD dwStyle=(DWORD)GetWindowLongPtrW(hWnd, GWL_STYLE);
  DWORD dwType=dwStyle & BS_TYPEMASK;

  if (!UIThemeIsDrawn())
    return UIThemeCallProc(hWnd, uMsg, wParam, lParam);
  if (dwType >= BS_OWNERDRAW)
    return UIThemeEdgeProc(hWnd, uMsg, wParam, lParam);

  if (uMsg == WM_ERASEBKGND)
    return 1;
  if (uMsg == WM_PAINT)
  {
    PAINTSTRUCT ps;
    HDC hDC;
    HBITMAP hBitmap;
    HBITMAP hBitmapOld;
    HFONT hFont;
    HFONT hFontOld=NULL;
    HTHEME_UI hTheme;
    HANDLE hImage;
    SIZE sizeBox={13, 13};
    RECT rcClient;
    RECT rcText;
    RECT rcBox;
    wchar_t wszText[MAX_PATH];
    DWORD dwState;
    DWORD dwUIState;
    DWORD dwFormat=0;
    BOOL bEnabled=IsWindowEnabled(hWnd);
    int nHeight;
    int nState;

    if (BeginPaint(hWnd, &ps))
    {
      GetClientRect(hWnd, &rcClient);
      GetWindowTextW(hWnd, wszText, MAX_PATH);
      dwState=(DWORD)SendMessage(hWnd, BM_GETSTATE, 0, 0);
      dwUIState=(DWORD)SendMessage(hWnd, WM_QUERYUISTATE, 0, 0);
      if (dwUIState & UISF_HIDEACCEL)
        dwFormat|=DT_HIDEPREFIX;

      if (dwType == BS_GROUPBOX)
      {
        //Other controls can be placed inside of the frame, so draw only frame and text
        hDC=ps.hdc;
        hBitmap=NULL;
        hBitmapOld=NULL;
      }
      else
      {
        hDC=CreateCompatibleDC(ps.hdc);
        hBitmap=CreateCompatibleBitmap(ps.hdc, rcClient.right, rcClient.bottom);
        hBitmapOld=(HBITMAP)SelectObject(hDC, hBitmap);
        UIThemeFillRect(hDC, 0, 0, rcClient.right, rcClient.bottom, UITC_FACE);
      }
      if (hFont=(HFONT)SendMessage(hWnd, WM_GETFONT, 0, 0))
        hFontOld=(HFONT)SelectObject(hDC, hFont);
      SetBkMode(hDC, TRANSPARENT);
      SetTextColor(hDC, UIThemeGetColor(bEnabled?UITC_FACETEXT:UITC_GRAYTEXT));

      //Text size
      rcText=rcClient;
      nHeight=DrawTextW(hDC, wszText[0]?wszText:L"W", -1, &rcText, DT_CALCRECT|DT_SINGLELINE);

      if (dwType == BS_GROUPBOX)
      {
        rcBox=rcClient;
        rcBox.top+=nHeight / 2;
        UIThemeDrawFrame(hDC, &rcBox, UITC_BORDER);

        if (wszText[0])
        {
          OffsetRect(&rcText, nHeight / 2, 0);
          UIThemeFillRect(hDC, rcText.left - 2, rcText.top, rcText.right + 2, rcText.bottom, UITC_FACE);
          DrawTextW(hDC, wszText, -1, &rcText, dwFormat|DT_SINGLELINE);
        }
      }
      else if (dwType == BS_PUSHBUTTON || dwType == BS_DEFPUSHBUTTON || (dwStyle & BS_PUSHLIKE))
      {
        if ((dwState & BST_PUSHED) || (dwState & BST_CHECKED))
          nState=UITC_BORDER;
        else if (dwState & BST_HOT_UI)
          nState=UITC_HOT;
        else
          nState=UITC_TAB;
        UIThemeFillRect(hDC, 0, 0, rcClient.right, rcClient.bottom, nState);
        UIThemeDrawFrame(hDC, &rcClient, (bEnabled && dwType == BS_DEFPUSHBUTTON)?UITC_GRAYTEXT:UITC_BORDER);

        if ((dwStyle & BS_ICON) && (hImage=(HANDLE)SendMessage(hWnd, BM_GETIMAGE, IMAGE_ICON, 0)))
          DrawStateA(hDC, NULL, NULL, (LPARAM)hImage, 0, (rcClient.right - GetSystemMetrics(SM_CXSMICON)) / 2, (rcClient.bottom - GetSystemMetrics(SM_CYSMICON)) / 2, GetSystemMetrics(SM_CXSMICON), GetSystemMetrics(SM_CYSMICON), DST_ICON|(bEnabled?0:DSS_DISABLED));
        else
        {
          rcText=rcClient;
          if (dwStyle & BS_MULTILINE)
          {
            nHeight=DrawTextW(hDC, wszText, -1, &rcText, DT_CALCRECT|DT_WORDBREAK);
            rcText.left=0;
            rcText.right=rcClient.right;
            rcText.top=(rcClient.bottom - nHeight) / 2;
            rcText.bottom=rcText.top + nHeight;
            dwFormat|=DT_WORDBREAK;
          }
          else dwFormat|=DT_SINGLELINE|DT_VCENTER;
          DrawTextW(hDC, wszText, -1, &rcText, dwFormat|DT_CENTER);
        }

        if ((dwState & BST_FOCUS) && !(dwUIState & UISF_HIDEFOCUS))
        {
          rcText=rcClient;
          InflateRect(&rcText, -3, -3);
          DrawFocusRect(hDC, &rcText);
        }
      }
      else
      {
        //State numbers are the same for check boxes and radio buttons
        if (!bEnabled)
          nState=4;
        else if (dwState & BST_PUSHED)
          nState=3;
        else if (dwState & BST_HOT_UI)
          nState=2;
        else
          nState=1;
        if ((dwState & 0x3) == BST_CHECKED)
          nState+=4;
        else if ((dwState & 0x3) == BST_INDETERMINATE)
          nState+=8;

        hTheme=OpenThemeDataPtr?OpenThemeDataPtr(hWnd, (UIThemeGetType() == UITT_DARK)?L"DarkMode_Explorer::Button":L"Button"):NULL;
        dwType=(dwType == BS_RADIOBUTTON || dwType == BS_AUTORADIOBUTTON)?UITHEME_BP_RADIO:UITHEME_BP_CHECK;
        if (hTheme && GetThemePartSizePtr)
          GetThemePartSizePtr(hTheme, hDC, dwType, nState, NULL, 1 /*TS_TRUE*/, &sizeBox);

        rcBox.left=(dwStyle & BS_LEFTTEXT)?rcClient.right - sizeBox.cx:0;
        rcBox.right=rcBox.left + sizeBox.cx;
        if ((dwStyle & BS_VCENTER) == BS_TOP)
          rcBox.top=0;
        else
          rcBox.top=(rcClient.bottom - sizeBox.cy) / 2;
        rcBox.bottom=rcBox.top + sizeBox.cy;

        if (hTheme && DrawThemeBackgroundPtr)
          DrawThemeBackgroundPtr(hTheme, hDC, dwType, nState, &rcBox, NULL);
        else
          DrawFrameControl(hDC, &rcBox, DFC_BUTTON, ((dwType == UITHEME_BP_RADIO)?DFCS_BUTTONRADIO:DFCS_BUTTONCHECK)|((nState > 4)?DFCS_CHECKED:0)|(bEnabled?0:DFCS_INACTIVE));
        if (hTheme && CloseThemeDataPtr)
          CloseThemeDataPtr(hTheme);

        rcText=rcClient;
        if (dwStyle & BS_LEFTTEXT)
          rcText.right=rcBox.left - 3;
        else
          rcText.left=rcBox.right + 3;
        if (dwStyle & BS_MULTILINE)
        {
          rcBox=rcText;
          nHeight=DrawTextW(hDC, wszText, -1, &rcBox, DT_CALCRECT|DT_WORDBREAK);
          dwFormat|=DT_WORDBREAK;
        }
        else dwFormat|=DT_SINGLELINE;
        if ((dwStyle & BS_VCENTER) != BS_TOP)
          rcText.top=(rcClient.bottom - nHeight) / 2;
        rcText.bottom=rcText.top + nHeight;
        if ((dwStyle & BS_CENTER) == BS_RIGHT)
        {
          rcBox=rcText;
          DrawTextW(hDC, wszText, -1, &rcBox, dwFormat|DT_CALCRECT);
          rcText.left=max(rcText.left, rcText.right - (rcBox.right - rcBox.left));
        }
        DrawTextW(hDC, wszText, -1, &rcText, dwFormat);

        if ((dwState & BST_FOCUS) && !(dwUIState & UISF_HIDEFOCUS) && wszText[0])
        {
          DrawTextW(hDC, wszText, -1, &rcText, dwFormat|DT_CALCRECT);
          InflateRect(&rcText, 1, 0);
          DrawFocusRect(hDC, &rcText);
        }
      }

      if (hFontOld) SelectObject(hDC, hFontOld);
      if (hBitmap)
      {
        BitBlt(ps.hdc, 0, 0, rcClient.right, rcClient.bottom, hDC, 0, 0, SRCCOPY);
        SelectObject(hDC, hBitmapOld);
        DeleteObject(hBitmap);
        DeleteDC(hDC);
      }
      EndPaint(hWnd, &ps);
    }
    return 0;
  }

  lResult=UIThemeCallProc(hWnd, uMsg, wParam, lParam);

  //System can draw button without WM_PAINT
  if (uMsg == WM_NCPAINT)
    UIThemeDrawEdge(hWnd);
  else if (uMsg == BM_SETSTATE || uMsg == BM_SETCHECK || uMsg == BM_SETSTYLE || uMsg == WM_ENABLE || uMsg == WM_SETTEXT || uMsg == WM_SETFOCUS || uMsg == WM_KILLFOCUS || uMsg == WM_UPDATEUISTATE)
    InvalidateRect(hWnd, NULL, FALSE);
  return lResult;
}

/********************************************************************
 *
 *  UIThemeComboProc
 *
 *Combobox procedure.
 *
 *[in] HWND hWnd      Window handle.
 *[in] UINT uMsg      Message.
 *[in] WPARAM wParam  First message parameter.
 *[in] LPARAM lParam  Second message parameter.
 *
 *Returns: message result.
 ********************************************************************/
LRESULT CALLBACK UIThemeComboProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
  LRESULT lResult;
  DWORD dwStyle=(DWORD)GetWindowLongPtrW(hWnd, GWL_STYLE);
  DWORD dwType=dwStyle & 0x3;

  if (!UIThemeIsDrawn())
    return UIThemeCallProc(hWnd, uMsg, wParam, lParam);

  if (uMsg == WM_ERASEBKGND)
    return 1;
  if (uMsg == WM_PAINT && dwType == CBS_SIMPLE)
  {
    PAINTSTRUCT ps;
    COMBOBOXINFO cbi;
    RECT rcClient;
    RECT rcEdit;
    RECT rcList;

    if (BeginPaint(hWnd, &ps))
    {
      GetClientRect(hWnd, &rcClient);
      cbi.cbSize=sizeof(COMBOBOXINFO);

      if (GetComboBoxInfo(hWnd, &cbi))
      {
        //Edit control and list draw itself
        GetWindowRect(cbi.hwndItem, &rcEdit);
        MapWindowPoints(NULL, hWnd, (POINT *)&rcEdit, 2);
        ExcludeClipRect(ps.hdc, rcEdit.left, rcEdit.top, rcEdit.right, rcEdit.bottom);
        GetWindowRect(cbi.hwndList, &rcList);
        MapWindowPoints(NULL, hWnd, (POINT *)&rcList, 2);
        ExcludeClipRect(ps.hdc, rcList.left, rcList.top, rcList.right, rcList.bottom);

        UIThemeFillRect(ps.hdc, 0, 0, rcClient.right, rcClient.bottom, UITC_FACE);
        rcClient.bottom=min(rcEdit.bottom + rcEdit.top, rcList.top);
        UIThemeFillRect(ps.hdc, 0, 0, rcClient.right, rcClient.bottom, UITC_WINDOW);
        UIThemeDrawFrame(ps.hdc, &rcClient, (GetFocus() == cbi.hwndItem)?UITC_GRAYTEXT:UITC_BORDER);
      }
      EndPaint(hWnd, &ps);
    }
    return 0;
  }
  if (uMsg == WM_PAINT)
  {
    PAINTSTRUCT ps;
    HWND hWndEdit;
    HDC hDC;
    HBITMAP hBitmap;
    HBITMAP hBitmapOld;
    HFONT hFont;
    HFONT hFontOld=NULL;
    HPEN hPen;
    HPEN hPenOld;
    RECT rcClient;
    RECT rcText;
    wchar_t wszText[MAX_PATH];
    COLORREF crText;
    BOOL bEnabled=IsWindowEnabled(hWnd);
    int nArrow=GetSystemMetrics(SM_CXVSCROLL);
    int nSize=nArrow / 4;
    int x;
    int y;

    if (BeginPaint(hWnd, &ps))
    {
      GetClientRect(hWnd, &rcClient);
      hDC=CreateCompatibleDC(ps.hdc);
      hBitmap=CreateCompatibleBitmap(ps.hdc, rcClient.right, rcClient.bottom);
      hBitmapOld=(HBITMAP)SelectObject(hDC, hBitmap);
      if (hFont=(HFONT)SendMessage(hWnd, WM_GETFONT, 0, 0))
        hFontOld=(HFONT)SelectObject(hDC, hFont);
      crText=UIThemeGetColor(bEnabled?UITC_WINDOWTEXT:UITC_GRAYTEXT);

      UIThemeFillRect(hDC, 0, 0, rcClient.right, rcClient.bottom, bEnabled?UITC_WINDOW:UITC_FACE);
      UIThemeDrawFrame(hDC, &rcClient, (bEnabled && GetFocus() == hWnd)?UITC_GRAYTEXT:UITC_BORDER);

      if (dwType == CBS_DROPDOWNLIST && (dwStyle & (CBS_OWNERDRAWFIXED|CBS_OWNERDRAWVARIABLE)))
      {
        DRAWITEMSTRUCT dis;

        //Item is drawn by the dialog
        dis.CtlType=ODT_COMBOBOX;
        dis.CtlID=GetDlgCtrlID(hWnd);
        dis.itemID=(UINT)SendMessage(hWnd, CB_GETCURSEL, 0, 0);
        dis.itemAction=ODA_DRAWENTIRE;
        dis.itemState=ODS_COMBOBOXEDIT|(bEnabled?0:ODS_DISABLED);
        dis.hwndItem=hWnd;
        dis.hDC=hDC;
        dis.rcItem=rcClient;
        InflateRect(&dis.rcItem, -3, -3);
        dis.rcItem.right-=nArrow;
        dis.itemData=(ULONG_PTR)SendMessage(hWnd, CB_GETITEMDATA, dis.itemID, 0);
        if (dis.itemID != (UINT)CB_ERR)
          SendMessage(GetParent(hWnd), WM_DRAWITEM, (WPARAM)dis.CtlID, (LPARAM)&dis);
      }
      else if (dwType == CBS_DROPDOWNLIST)
      {
        rcText=rcClient;
        rcText.left+=5;
        rcText.right-=nArrow;
        SetBkMode(hDC, TRANSPARENT);
        SetTextColor(hDC, crText);
        GetWindowTextW(hWnd, wszText, MAX_PATH);
        DrawTextW(hDC, wszText, -1, &rcText, DT_SINGLELINE|DT_VCENTER|DT_NOPREFIX|DT_END_ELLIPSIS);
      }
      else if (hWndEdit=GetWindow(hWnd, GW_CHILD))
      {
        //Text is drawn by the edit control
        GetWindowRect(hWndEdit, &rcText);
        MapWindowPoints(NULL, hWnd, (POINT *)&rcText, 2);
        ExcludeClipRect(ps.hdc, rcText.left, rcText.top, rcText.right, rcText.bottom);
      }

      //Arrow
      if (hPen=CreatePen(PS_SOLID, max(1, nArrow / 12), crText))
      {
        hPenOld=(HPEN)SelectObject(hDC, hPen);
        x=rcClient.right - nArrow / 2 - 1;
        y=(rcClient.bottom + nSize) / 2;
        MoveToEx(hDC, x - nSize, y - nSize, NULL);
        LineTo(hDC, x, y);
        LineTo(hDC, x + nSize + 1, y - nSize - 1);
        SelectObject(hDC, hPenOld);
        DeleteObject(hPen);
      }

      BitBlt(ps.hdc, 0, 0, rcClient.right, rcClient.bottom, hDC, 0, 0, SRCCOPY);
      if (hFontOld) SelectObject(hDC, hFontOld);
      SelectObject(hDC, hBitmapOld);
      DeleteObject(hBitmap);
      DeleteDC(hDC);
      EndPaint(hWnd, &ps);
    }
    return 0;
  }

  lResult=UIThemeCallProc(hWnd, uMsg, wParam, lParam);

  //System can draw combobox without WM_PAINT
  if (uMsg == CB_SETCURSEL || uMsg == CB_SELECTSTRING || uMsg == CB_SHOWDROPDOWN || uMsg == WM_COMMAND || uMsg == WM_KEYDOWN || uMsg == WM_CHAR || uMsg == WM_MOUSEWHEEL ||
      uMsg == WM_LBUTTONDOWN || uMsg == WM_LBUTTONUP || uMsg == WM_ENABLE || uMsg == WM_SETTEXT || uMsg == WM_SETFOCUS || uMsg == WM_KILLFOCUS)
    InvalidateRect(hWnd, NULL, FALSE);
  return lResult;
}

/********************************************************************
 *
 *  UIThemeStaticProc
 *
 *Static control procedure. Draw disabled text and etched lines, because system draws them with own colors.
 *
 *[in] HWND hWnd      Window handle.
 *[in] UINT uMsg      Message.
 *[in] WPARAM wParam  First message parameter.
 *[in] LPARAM lParam  Second message parameter.
 *
 *Returns: message result.
 ********************************************************************/
LRESULT CALLBACK UIThemeStaticProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
  DWORD dwStyle=(DWORD)GetWindowLongPtrW(hWnd, GWL_STYLE);
  DWORD dwType=dwStyle & SS_TYPEMASK;

  if (uMsg == WM_PAINT && UIThemeIsDrawn() && !IsWindowEnabled(hWnd) && (dwType <= SS_RIGHT || dwType == SS_LEFTNOWORDWRAP))
  {
    PAINTSTRUCT ps;
    HFONT hFont;
    HFONT hFontOld=NULL;
    RECT rcClient;
    wchar_t wszText[MAX_PATH];
    DWORD dwFormat=DT_EXPANDTABS;

    if (dwType == SS_CENTER)
      dwFormat|=DT_CENTER;
    else if (dwType == SS_RIGHT)
      dwFormat|=DT_RIGHT;
    if (dwStyle & SS_CENTERIMAGE)
      dwFormat|=DT_SINGLELINE|DT_VCENTER;
    else if (dwType != SS_LEFTNOWORDWRAP)
      dwFormat|=DT_WORDBREAK;
    if (dwStyle & SS_NOPREFIX)
      dwFormat|=DT_NOPREFIX;

    if (BeginPaint(hWnd, &ps))
    {
      if (hFont=(HFONT)SendMessage(hWnd, WM_GETFONT, 0, 0))
        hFontOld=(HFONT)SelectObject(ps.hdc, hFont);
      GetClientRect(hWnd, &rcClient);
      GetWindowTextW(hWnd, wszText, MAX_PATH);
      UIThemeFillRect(ps.hdc, 0, 0, rcClient.right, rcClient.bottom, UITC_FACE);
      SetBkMode(ps.hdc, TRANSPARENT);
      SetTextColor(ps.hdc, UIThemeGetColor(UITC_GRAYTEXT));
      DrawTextW(ps.hdc, wszText, -1, &rcClient, dwFormat);
      if (hFontOld) SelectObject(ps.hdc, hFontOld);
      EndPaint(hWnd, &ps);
    }
    return 0;
  }
  else if (uMsg == WM_PAINT && UIThemeIsDrawn() && (dwType == SS_ETCHEDHORZ || dwType == SS_ETCHEDVERT || dwType == SS_ETCHEDFRAME))
  {
    PAINTSTRUCT ps;
    RECT rcClient;

    if (BeginPaint(hWnd, &ps))
    {
      GetClientRect(hWnd, &rcClient);
      UIThemeFillRect(ps.hdc, 0, 0, rcClient.right, rcClient.bottom, UITC_FACE);

      //Etched edge is two pixels wide, draw it as a single line
      if (dwType == SS_ETCHEDHORZ || rcClient.bottom <= 2)
        rcClient.bottom=1;
      if (dwType == SS_ETCHEDVERT || rcClient.right <= 2)
        rcClient.right=1;
      UIThemeDrawFrame(ps.hdc, &rcClient, UITC_BORDER);
      EndPaint(hWnd, &ps);
    }
    return 0;
  }
  else if (uMsg == WM_ENABLE && UIThemeIsDrawn())
  {
    //System draws text at once without WM_PAINT
    InvalidateRect(hWnd, NULL, TRUE);
    return 0;
  }
  return UIThemeEdgeProc(hWnd, uMsg, wParam, lParam);
}

/********************************************************************
 *
 *  UIThemeHeaderProc
 *
 *List header procedure.
 *
 *[in] HWND hWnd      Window handle.
 *[in] UINT uMsg      Message.
 *[in] WPARAM wParam  First message parameter.
 *[in] LPARAM lParam  Second message parameter.
 *
 *Returns: message result.
 ********************************************************************/
LRESULT CALLBACK UIThemeHeaderProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
  if (!UIThemeIsDrawn())
    return UIThemeCallProc(hWnd, uMsg, wParam, lParam);

  if (uMsg == WM_ERASEBKGND)
    return 1;
  if (uMsg == WM_PAINT)
  {
    PAINTSTRUCT ps;
    HDITEMW hdi;
    HDC hDC;
    HBITMAP hBitmap;
    HBITMAP hBitmapOld;
    HFONT hFont;
    HFONT hFontOld=NULL;
    HPEN hPen;
    HPEN hPenOld;
    RECT rcClient;
    RECT rcItem;
    wchar_t wszText[MAX_PATH];
    DWORD dwFormat;
    int nArrow=GetSystemMetrics(SM_CXVSCROLL);
    int nSize=nArrow / 5;
    int nCount;
    int x;
    int y;
    int i;

    if (BeginPaint(hWnd, &ps))
    {
      GetClientRect(hWnd, &rcClient);
      hDC=CreateCompatibleDC(ps.hdc);
      hBitmap=CreateCompatibleBitmap(ps.hdc, rcClient.right, rcClient.bottom);
      hBitmapOld=(HBITMAP)SelectObject(hDC, hBitmap);
      if (hFont=(HFONT)SendMessage(hWnd, WM_GETFONT, 0, 0))
        hFontOld=(HFONT)SelectObject(hDC, hFont);
      SetBkMode(hDC, TRANSPARENT);
      SetTextColor(hDC, UIThemeGetColor(UITC_FACETEXT));
      UIThemeFillRect(hDC, 0, 0, rcClient.right, rcClient.bottom, UITC_FACE);
      UIThemeFillRect(hDC, 0, rcClient.bottom - 1, rcClient.right, rcClient.bottom, UITC_BORDER);

      nCount=(int)SendMessage(hWnd, HDM_GETITEMCOUNT, 0, 0);

      for (i=0; i < nCount; ++i)
      {
        if (!SendMessage(hWnd, HDM_GETITEMRECT, i, (LPARAM)&rcItem))
          continue;
        UIThemeFillRect(hDC, rcItem.right - 1, rcItem.top, rcItem.right, rcItem.bottom, UITC_BORDER);

        wszText[0]=L'\0';
        hdi.mask=HDI_TEXT|HDI_FORMAT;
        hdi.pszText=wszText;
        hdi.cchTextMax=MAX_PATH;
        hdi.fmt=0;
        SendMessage(hWnd, HDM_GETITEMW, i, (LPARAM)&hdi);
        if ((hdi.fmt & HDF_JUSTIFYMASK) == HDF_CENTER)
          dwFormat=DT_CENTER;
        else if ((hdi.fmt & HDF_JUSTIFYMASK) == HDF_RIGHT)
          dwFormat=DT_RIGHT;
        else
          dwFormat=DT_LEFT;
        InflateRect(&rcItem, -6, 0);
        DrawTextW(hDC, wszText, -1, &rcItem, dwFormat|DT_SINGLELINE|DT_VCENTER|DT_NOPREFIX|DT_END_ELLIPSIS);

        //Sort mark at the top of the column, as system does
        if (hdi.fmt & (HDF_SORTUP_UI|HDF_SORTDOWN_UI))
        {
          if (hPen=CreatePen(PS_SOLID, max(1, nArrow / 12), UIThemeGetColor(UITC_FACETEXT)))
          {
            hPenOld=(HPEN)SelectObject(hDC, hPen);
            x=(rcItem.left + rcItem.right) / 2;
            y=rcItem.top + 1;
            if (hdi.fmt & HDF_SORTUP_UI)
            {
              MoveToEx(hDC, x - nSize, y + nSize, NULL);
              LineTo(hDC, x, y);
              LineTo(hDC, x + nSize + 1, y + nSize + 1);
            }
            else
            {
              MoveToEx(hDC, x - nSize, y, NULL);
              LineTo(hDC, x, y + nSize);
              LineTo(hDC, x + nSize + 1, y - 1);
            }
            SelectObject(hDC, hPenOld);
            DeleteObject(hPen);
          }
        }
      }

      BitBlt(ps.hdc, 0, 0, rcClient.right, rcClient.bottom, hDC, 0, 0, SRCCOPY);
      if (hFontOld) SelectObject(hDC, hFontOld);
      SelectObject(hDC, hBitmapOld);
      DeleteObject(hBitmap);
      DeleteDC(hDC);
      EndPaint(hWnd, &ps);
    }
    return 0;
  }
  return UIThemeCallProc(hWnd, uMsg, wParam, lParam);
}

/********************************************************************
 *
 *  UIThemeTabProc
 *
 *Tab control procedure.
 *
 *[in] HWND hWnd      Window handle.
 *[in] UINT uMsg      Message.
 *[in] WPARAM wParam  First message parameter.
 *[in] LPARAM lParam  Second message parameter.
 *
 *Returns: message result.
 ********************************************************************/
LRESULT CALLBACK UIThemeTabProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
  LRESULT lResult;

  if (UIThemeTabMessages(hWnd, uMsg, wParam, lParam, &lResult))
    return lResult;

  return UIThemeCallProc(hWnd, uMsg, wParam, lParam);
}

/********************************************************************
 *
 *  UIThemeHotkeyProc
 *
 *Hotkey control procedure.
 *
 *[in] HWND hWnd      Window handle.
 *[in] UINT uMsg      Message.
 *[in] WPARAM wParam  First message parameter.
 *[in] LPARAM lParam  Second message parameter.
 *
 *Returns: message result.
 ********************************************************************/
LRESULT CALLBACK UIThemeHotkeyProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
  LRESULT lResult;

  if (!UIThemeIsDrawn())
    return UIThemeCallProc(hWnd, uMsg, wParam, lParam);

  if (uMsg == WM_PAINT)
  {
    RECT rcClient;
    HDC hDC;
    HBRUSH hBrush;
    HBRUSH hBrushOld;
    COLORREF crText=UIThemeGetColor(UITC_WINDOWTEXT);
    COLORREF crBk=UIThemeGetColor(UITC_WINDOW);

    //Control has no messages to change colors, so replace colors in the drawn picture:
    //white is replaced with crBk and black is replaced with crText.
    InvalidateRect(hWnd, NULL, TRUE);
    HideCaret(hWnd);
    lResult=UIThemeCallProc(hWnd, uMsg, wParam, lParam);

    if (hDC=GetDC(hWnd))
    {
      GetClientRect(hWnd, &rcClient);

      if (hBrush=CreateSolidBrush(crBk ^ crText))
      {
        hBrushOld=(HBRUSH)SelectObject(hDC, hBrush);
        PatBlt(hDC, 0, 0, rcClient.right, rcClient.bottom, 0x00A000C9 /*DPa*/);
        SelectObject(hDC, hBrushOld);
        DeleteObject(hBrush);
      }
      if (hBrush=CreateSolidBrush(crText))
      {
        hBrushOld=(HBRUSH)SelectObject(hDC, hBrush);
        PatBlt(hDC, 0, 0, rcClient.right, rcClient.bottom, PATINVERT);
        SelectObject(hDC, hBrushOld);
        DeleteObject(hBrush);
      }
      ReleaseDC(hWnd, hDC);
    }
    ShowCaret(hWnd);
    return lResult;
  }

  lResult=UIThemeCallProc(hWnd, uMsg, wParam, lParam);

  if (uMsg == WM_NCPAINT)
    UIThemeDrawEdge(hWnd);
  else if (uMsg == WM_KEYDOWN || uMsg == WM_SYSKEYDOWN || uMsg == WM_KEYUP || uMsg == WM_SYSKEYUP || uMsg == WM_CHAR || uMsg == WM_SETFOCUS || uMsg == WM_KILLFOCUS || uMsg == WM_ENABLE || uMsg == HKM_SETHOTKEY)
    InvalidateRect(hWnd, NULL, TRUE);
  return lResult;
}

/********************************************************************
 *
 *  UIThemeRecolorSpin
 *
 *Replace background between spin buttons. System draws it with system color.
 *
 *[in] DWORD *lpPixels  Pixels.
 *[in] int nWidth       Width in pixels.
 *[in] int nHeight      Height in pixels.
 *
 *Returns: TRUE   pixels are changed.
 *         FALSE  pixels aren't changed.
 ********************************************************************/
BOOL UIThemeRecolorSpin(DWORD *lpPixels, int nWidth, int nHeight)
{
  DWORD dwSystem=UITHEME_PIXEL(GetSysColor(COLOR_BTNFACE));
  DWORD dwFace=UITHEME_PIXEL(UIThemeGetColor(UITC_FACE));
  BOOL bChanged=FALSE;
  int i;

  for (i=0; i < nWidth * nHeight; ++i)
  {
    if ((lpPixels[i] & 0x00FFFFFF) == dwSystem)
    {
      lpPixels[i]=dwFace;
      bChanged=TRUE;
    }
  }
  return bChanged;
}

/********************************************************************
 *
 *  UIThemeSpinProc
 *
 *Spin control procedure.
 *
 *[in] HWND hWnd      Window handle.
 *[in] UINT uMsg      Message.
 *[in] WPARAM wParam  First message parameter.
 *[in] LPARAM lParam  Second message parameter.
 *
 *Returns: message result.
 ********************************************************************/
LRESULT CALLBACK UIThemeSpinProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
  LRESULT lResult;
  RECT rc;

  lResult=UIThemeCallProc(hWnd, uMsg, wParam, lParam);
  if (uMsg == WM_PAINT && UIThemeIsDrawn())
  {
    GetClientRect(hWnd, &rc);
    UIThemeRecolorRect(hWnd, &rc, UIThemeRecolorSpin);
  }
  return lResult;
}

/********************************************************************
 *
 *  UIThemeGripProc
 *
 *Procedure of the size grip control. Such control is used in dialogs that are created by the system.
 *
 *[in] HWND hWnd      Window handle.
 *[in] UINT uMsg      Message.
 *[in] WPARAM wParam  First message parameter.
 *[in] LPARAM lParam  Second message parameter.
 *
 *Returns: message result.
 ********************************************************************/
LRESULT CALLBACK UIThemeGripProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
  PAINTSTRUCT ps;
  RECT rcClient;

  if (uMsg == WM_PAINT && UIThemeIsDrawn())
  {
    if (BeginPaint(hWnd, &ps))
    {
      GetClientRect(hWnd, &rcClient);
      FillRect(ps.hdc, &rcClient, hUIThemeFaceBrush);
      UIThemeDrawGrip(ps.hdc, &rcClient);
      EndPaint(hWnd, &ps);
    }
    return 0;
  }
  return UIThemeCallProc(hWnd, uMsg, wParam, lParam);
}

/********************************************************************
 *
 *  UIThemeSetListChecks
 *
 *Set check box images of the list according to the current theme.
 *
 *[in] HWND hWnd  List handle.
 *
 *Note:
 *  System always draws these images for the light background.
 ********************************************************************/
void UIThemeSetListChecks(HWND hWnd)
{
  HIMAGELIST hImageList;
  HIMAGELIST hImageListOld;
  HTHEME_UI hTheme;
  HDC hDC;
  HDC hMemDC;
  HBITMAP hBitmap;
  HBITMAP hBitmapOld;
  HBRUSH hBrush;
  RECT rcImage;
  RECT rcBox;
  SIZE sizeBox;
  COLORREF crBk=UIThemeGetColor(UITC_WINDOW);
  int nWidth;
  int nHeight;
  int i;

  if (!(SendMessage(hWnd, LVM_GETEXTENDEDLISTVIEWSTYLE, 0, 0) & LVS_EX_CHECKBOXES))
    return;
  if (!(hImageListOld=(HIMAGELIST)SendMessage(hWnd, LVM_GETIMAGELIST, LVSIL_STATE, 0)))
    return;
  if (!OpenThemeDataPtr || !CloseThemeDataPtr || !DrawThemeBackgroundPtr || !GetThemePartSizePtr)
    return;
  if (!ImageList_GetIconSize(hImageListOld, &nWidth, &nHeight))
    return;

  //List has its own window theme, in which dark check box isn't found, so use parent window
  if (hTheme=OpenThemeDataPtr(GetParent(hWnd), (UIThemeGetType() == UITT_DARK)?L"DarkMode_Explorer::Button":L"Button"))
  {
    if (hDC=GetDC(hWnd))
    {
      if (hImageList=ImageList_Create(nWidth, nHeight, ILC_COLOR32|ILC_MASK, 2, 0))
      {
        hMemDC=CreateCompatibleDC(hDC);
        hBitmap=CreateCompatibleBitmap(hDC, nWidth * 2, nHeight);
        hBitmapOld=(HBITMAP)SelectObject(hMemDC, hBitmap);

        SetRect(&rcImage, 0, 0, nWidth * 2, nHeight);
        if (hBrush=CreateSolidBrush(crBk))
        {
          FillRect(hMemDC, &rcImage, hBrush);
          DeleteObject(hBrush);
        }

        //Unchecked and checked images
        for (i=0; i < 2; ++i)
        {
          sizeBox.cx=nWidth;
          sizeBox.cy=nHeight;
          GetThemePartSizePtr(hTheme, hMemDC, UITHEME_BP_CHECK, i * 4 + 1, NULL, 1 /*TS_TRUE*/, &sizeBox);
          sizeBox.cx=min(sizeBox.cx, nWidth);
          sizeBox.cy=min(sizeBox.cy, nHeight);
          rcBox.left=i * nWidth + (nWidth - sizeBox.cx) / 2;
          rcBox.top=(nHeight - sizeBox.cy) / 2;
          rcBox.right=rcBox.left + sizeBox.cx;
          rcBox.bottom=rcBox.top + sizeBox.cy;
          DrawThemeBackgroundPtr(hTheme, hMemDC, UITHEME_BP_CHECK, i * 4 + 1, &rcBox, NULL);
        }
        SelectObject(hMemDC, hBitmapOld);
        DeleteDC(hMemDC);

        if (ImageList_AddMasked(hImageList, hBitmap, crBk) == 0)
        {
          //List destroys last image list itself
          SendMessage(hWnd, LVM_SETIMAGELIST, LVSIL_STATE, (LPARAM)hImageList);
          ImageList_Destroy(hImageListOld);
        }
        else ImageList_Destroy(hImageList);

        DeleteObject(hBitmap);
      }
      ReleaseDC(hWnd, hDC);
    }
    CloseThemeDataPtr(hTheme);
  }
}

/********************************************************************
 *
 *  UIThemeEnumControlsProc
 *
 *Set colors of the dialog control. Callback for EnumChildWindows.
 *
 *[in] HWND hWnd      Control handle.
 *[in] LPARAM lParam  Not used.
 *
 *Returns: TRUE  continue enumeration.
 ********************************************************************/
BOOL CALLBACK UIThemeEnumControlsProc(HWND hWnd, LPARAM lParam)
{
  wchar_t wszClass[MAX_PATH];

  GetClassNameW(hWnd, wszClass, MAX_PATH);

  if (!xstrcmpiW(wszClass, L"Button"))
  {
    UIThemeSubclass(hWnd, UIThemeButtonProc);
  }
  else if (!xstrcmpiW(wszClass, L"ComboBox"))
  {
    COMBOBOXINFO cbi;

    cbi.cbSize=sizeof(COMBOBOXINFO);
    if (GetComboBoxInfo(hWnd, &cbi))
      UIThemeSetScroll(cbi.hwndList);
    UIThemeSubclass(hWnd, UIThemeComboProc);
  }
  else if (!xstrcmpiW(wszClass, L"Edit") || !xstrcmpiW(wszClass, L"ListBox") || !xstrcmpiW(wszClass, L"ComboLBox") || !xstrcmpiW(wszClass, L"AkelEditA") || !xstrcmpiW(wszClass, L"AkelEditW") || !xstrcmpiW(wszClass, L"RichEdit20W") || !xstrcmpiW(wszClass, L"AkelPad Print Preview"))
  {
    UIThemeSetScroll(hWnd);
    UIThemeSubclass(hWnd, UIThemeEdgeProc);
  }
  else if (!xstrcmpiW(wszClass, L"Static"))
  {
    UIThemeSubclass(hWnd, UIThemeStaticProc);
  }
  else if (!xstrcmpiW(wszClass, L"SysListView32"))
  {
    UIThemeSetScroll(hWnd);
    SendMessage(hWnd, LVM_SETBKCOLOR, 0, UIThemeGetColor(UITC_WINDOW));
    SendMessage(hWnd, LVM_SETTEXTBKCOLOR, 0, UIThemeGetColor(UITC_WINDOW));
    SendMessage(hWnd, LVM_SETTEXTCOLOR, 0, UIThemeGetColor(UITC_WINDOWTEXT));

    //Color of the grid lines can't be changed
    if (UIThemeIsDrawn())
      SendMessage(hWnd, LVM_SETEXTENDEDLISTVIEWSTYLE, LVS_EX_GRIDLINES, 0);
    UIThemeSetListChecks(hWnd);
    UIThemeSubclass(hWnd, UIThemeListProc);

    //Background of the disabled list is set in WM_ENABLE
    if (!IsWindowEnabled(hWnd))
    {
      SendMessage(hWnd, WM_ENABLE, TRUE, 0);
      SendMessage(hWnd, WM_ENABLE, FALSE, 0);
    }
  }
  else if (!xstrcmpiW(wszClass, L"SysTreeView32"))
  {
    UIThemeSetScroll(hWnd);
    SendMessage(hWnd, TVM_SETBKCOLOR, 0, UIThemeGetColor(UITC_WINDOW));
    SendMessage(hWnd, TVM_SETTEXTCOLOR, 0, UIThemeGetColor(UITC_WINDOWTEXT));
    SendMessage(hWnd, TVM_SETLINECOLOR, 0, UIThemeGetColor(UITC_GRAYTEXT));
    UIThemeSubclass(hWnd, UIThemeEdgeProc);
  }
  else if (!xstrcmpiW(wszClass, L"SysLink"))
  {
    LITEM_UI *lpItem;

    if (lpItem=(LITEM_UI *)API_HeapAlloc(hHeap, HEAP_ZERO_MEMORY, sizeof(LITEM_UI)))
    {
      lpItem->uMask=LIF_ITEMINDEX_UI|LIF_STATE_UI;
      lpItem->uState=UIThemeIsDrawn()?LIS_DEFAULTCOLORS_UI:0;
      lpItem->uStateMask=LIS_DEFAULTCOLORS_UI;
      while (SendMessage(hWnd, LM_SETITEM_UI, 0, (LPARAM)lpItem))
        ++lpItem->nLink;
      API_HeapFree(hHeap, 0, (LPVOID)lpItem);
    }
  }
  else if (!xstrcmpiW(wszClass, L"SysHeader32"))
  {
    UIThemeSubclass(hWnd, UIThemeHeaderProc);
  }
  else if (!xstrcmpiW(wszClass, L"SysTabControl32"))
  {
    UIThemeSubclass(hWnd, UIThemeTabProc);
  }
  else if (!xstrcmpiW(wszClass, L"msctls_hotkey32"))
  {
    UIThemeSubclass(hWnd, UIThemeHotkeyProc);
  }
  else if (!xstrcmpiW(wszClass, L"msctls_updown32"))
  {
    UIThemeSetScroll(hWnd);
    UIThemeSubclass(hWnd, UIThemeSpinProc);
  }
  else if (!xstrcmpiW(wszClass, L"msctls_trackbar32"))
  {
    //Control keeps its picture, so make it draw a new one
    SendMessage(hWnd, WM_THEMECHANGED, 0, 0);
  }
  else if (!xstrcmpiW(wszClass, L"ComboBoxEx32"))
  {
    UIThemeSubclass(hWnd, UIThemeComboExProc);
  }
  else if (!xstrcmpiW(wszClass, L"ScrollBar"))
  {
    if (GetWindowLongPtrW(hWnd, GWL_STYLE) & (SBS_SIZEBOX|SBS_SIZEGRIP))
      UIThemeSubclass(hWnd, UIThemeGripProc);
  }
  else if (!xstrcmpiW(wszClass, L"#32770"))
  {
    UIThemeSubclass(hWnd, UIThemeDialogProc);
  }
  return TRUE;
}

/********************************************************************
 *
 *  UIThemeSetDialog
 *
 *Set colors of the dialog and its controls according to the current theme.
 *
 *[in] HWND hDlg  Dialog handle.
 *
 *Note:
 *  Dialogs opened in standard theme aren't changed until other theme is set.
 ********************************************************************/
void UIThemeSetDialog(HWND hDlg)
{
  if (hDlg && (UIThemeIsDrawn() || GetPropA(hDlg, UITHEME_PROP)))
  {
    if (!(GetWindowLongPtrW(hDlg, GWL_STYLE) & WS_CHILD))
      UIThemeSetCaption(hDlg);
    UIThemeSubclass(hDlg, UIThemeIsMessageBox(hDlg)?UIThemeMessageBoxProc:UIThemeDialogProc);
    EnumChildWindows(hDlg, UIThemeEnumControlsProc, 0);
    RedrawWindow(hDlg, NULL, NULL, RDW_INVALIDATE|RDW_ERASE|RDW_FRAME|RDW_ALLCHILDREN);
  }
}

/********************************************************************
 *
 *  UIThemeSetNextDialog
 *
 *Set window procedure for the next created dialog. It is used for dialogs that are created by the system.
 *
 *[in] WNDPROC lpfnProc  New window procedure. NULL to cancel.
 *
 *Note:
 *  Procedure is responsible for calling UIThemeSetDialog on WM_INITDIALOG.
 ********************************************************************/
void UIThemeSetNextDialog(WNDPROC lpfnProc)
{
  if (UIThemeIsDrawn())
    lpfnUIThemeNextDialog=lpfnProc;
  else
    lpfnUIThemeNextDialog=NULL;
}

/********************************************************************
 *
 *  UIThemeIsMessageBox
 *
 *Checks is window a message box of the system.
 *
 *[in] HWND hWnd  Window handle.
 *
 *Returns: TRUE  window is created with MessageBox function.
 *         FALSE other window.
 ********************************************************************/
BOOL UIThemeIsMessageBox(HWND hWnd)
{
  wchar_t wszClass[MAX_PATH];

  //Other dialogs belong to the module that creates them
  if ((HMODULE)GetWindowLongPtrW(hWnd, GWLP_HINSTANCE) == GetModuleHandleW(L"user32.dll"))
  {
    if (GetClassNameW(hWnd, wszClass, MAX_PATH) && !xstrcmpiW(wszClass, L"#32770"))
      return TRUE;
  }
  return FALSE;
}

/********************************************************************
 *
 *  UIThemeMessageBoxProc
 *
 *Procedure of the system message box.
 *
 *[in] HWND hWnd      Window handle.
 *[in] UINT uMsg      Message.
 *[in] WPARAM wParam  First message parameter.
 *[in] LPARAM lParam  Second message parameter.
 *
 *Returns: message result.
 ********************************************************************/
LRESULT CALLBACK UIThemeMessageBoxProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
  if (uMsg == WM_PAINT && UIThemeIsDrawn())
  {
    PAINTSTRUCT ps;

    //System draws light bar under the buttons, so leave only background from WM_ERASEBKGND
    if (BeginPaint(hWnd, &ps))
      EndPaint(hWnd, &ps);
    return 0;
  }
  return UIThemeDialogProc(hWnd, uMsg, wParam, lParam);
}

/********************************************************************
 *
 *  UIThemeGetBkShare
 *
 *Get share of the white background in pixel of the smoothed icon edge.
 *
 *[in] DWORD dwPixel  Pixel of the 32-bit bitmap.
 *
 *Returns: from 0 (pixel of the icon) to 255 (pixel of the background).
 ********************************************************************/
int UIThemeGetBkShare(DWORD dwPixel)
{
  int nMin=min(min(GetRValue(dwPixel), GetGValue(dwPixel)), GetBValue(dwPixel));

  return max(nMin - 0xC0, 0) * 0xFF / 0x3F;
}

/********************************************************************
 *
 *  UIThemeRecolorItem
 *
 *Draw item with the old dialog procedure and replace system colors with colors of the current theme.
 *
 *[in] HWND hDlg                    Dialog handle.
 *[in] WPARAM wParam                First parameter of the WM_DRAWITEM message.
 *[in] const DRAWITEMSTRUCT *lpdis  Second parameter of the WM_DRAWITEM message.
 *[in] BOOL bIcon                   TRUE   item has small icon before the text, only background of the icon is replaced.
 *                                  FALSE  item has only text.
 ********************************************************************/
void UIThemeRecolorItem(HWND hDlg, WPARAM wParam, const DRAWITEMSTRUCT *lpdis, BOOL bIcon)
{
  DRAWITEMSTRUCT dis=*lpdis;
  BITMAPINFO bmi;
  HBITMAP hBitmap;
  HBITMAP hBitmapOld;
  HFONT hFontOld;
  BYTE *lpBits;
  BYTE *lpPixel;
  DWORD *lpRow;
  COLORREF crSysBk=GetSysColor(COLOR_WINDOW);
  COLORREF crSysText=GetSysColor(COLOR_WINDOWTEXT);
  COLORREF crBk=UIThemeGetColor((lpdis->itemState & ODS_SELECTED)?UITC_SELECTION:UITC_WINDOW);
  COLORREF crText=UIThemeGetColor((lpdis->itemState & ODS_SELECTED)?UITC_SELECTIONTEXT:UITC_WINDOWTEXT);
  int nWidth=lpdis->rcItem.right - lpdis->rcItem.left;
  int nHeight=lpdis->rcItem.bottom - lpdis->rcItem.top;
  int nShift;
  int nFrom;
  int nTo;
  int nDiff;
  int nColor;
  int nText=0;
  int nShare;
  int x;
  int y;
  int i;
  int c;

  if (nWidth <= 0 || nHeight <= 0)
    return;

  xmemset(&bmi, 0, sizeof(BITMAPINFO));
  bmi.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);
  bmi.bmiHeader.biWidth=nWidth;
  bmi.bmiHeader.biHeight=nHeight;
  bmi.bmiHeader.biPlanes=1;
  bmi.bmiHeader.biBitCount=32;
  bmi.bmiHeader.biCompression=BI_RGB;

  if (hBitmap=CreateDIBSection(lpdis->hDC, &bmi, DIB_RGB_COLORS, (void **)&lpBits, NULL, 0))
  {
    dis.hDC=CreateCompatibleDC(lpdis->hDC);
    hBitmapOld=(HBITMAP)SelectObject(dis.hDC, hBitmap);
    hFontOld=(HFONT)SelectObject(dis.hDC, GetCurrentObject(lpdis->hDC, OBJ_FONT));
    SetRect(&dis.rcItem, 0, 0, nWidth, nHeight);
    FillRect(dis.hDC, &dis.rcItem, GetSysColorBrush(COLOR_WINDOW));
    SetTextColor(dis.hDC, crSysText);
    SetBkColor(dis.hDC, crSysBk);

    //Draw as normal item
    dis.itemState&=~(ODS_SELECTED|ODS_FOCUS);
    dis.itemAction=ODA_DRAWENTIRE;
    UIThemeCallProc(hDlg, WM_DRAWITEM, wParam, (LPARAM)&dis);
    GdiFlush();

    if (bIcon)
    {
      //High byte is used for share of the background
      for (i=0; i < nWidth * nHeight; ++i)
        ((DWORD *)lpBits)[i]&=0x00FFFFFF;

      //Icon ends at the first empty column after its expected right edge
      for (i=0, x=0; x < nWidth; ++x)
      {
        for (y=0; y < nHeight && UIThemeGetBkShare(((DWORD *)lpBits)[y * nWidth + x]) == 0xFF; ++y);
        if (y < nHeight && !i)
          i=x + GetSystemMetrics(SM_CXSMICON) * 3 / 4;
        else if (y == nHeight && i && x >= i)
          break;
      }
      nText=x;

      //Replace background around the icon, but not light places inside of it
      for (y=0; y < nHeight; ++y)
      {
        lpRow=(DWORD *)lpBits + y * nWidth;
        for (i=0; i < 2; ++i)
        {
          for (x=i?nText - 1:0; x >= 0 && x < nText && !(lpRow[x] & 0xFF000000) && (nShare=UIThemeGetBkShare(lpRow[x])); x+=i?-1:1)
            lpRow[x]|=(DWORD)nShare << 24;
        }
      }
    }

    //Each channel is moved separately to keep smoothing of the font. Order of the channels is blue, green, red.
    for (c=0; c < 3; ++c)
    {
      nShift=(2 - c) * 8;
      nFrom=(crSysText >> nShift) & 0xFF;
      nTo=(crText >> nShift) & 0xFF;
      nDiff=(int)((crSysBk >> nShift) & 0xFF) - nFrom;
      if (!nDiff) nDiff=1;
      lpPixel=lpBits + c;

      for (i=0; i < nWidth * nHeight; ++i)
      {
        if (i % nWidth >= nText)
          nColor=nTo + ((int)((crBk >> nShift) & 0xFF) - nTo) * (*lpPixel - nFrom) / nDiff;
        else if (((DWORD *)lpBits)[i] >> 24)
          nColor=*lpPixel + ((int)((crBk >> nShift) & 0xFF) - 0xFF) * (int)(((DWORD *)lpBits)[i] >> 24) / 0xFF;
        else
          nColor=*lpPixel;
        *lpPixel=(BYTE)max(0, min(nColor, 0xFF));
        lpPixel+=4;
      }
    }
    BitBlt(lpdis->hDC, lpdis->rcItem.left, lpdis->rcItem.top, nWidth, nHeight, dis.hDC, 0, 0, SRCCOPY);

    SelectObject(dis.hDC, hFontOld);
    SelectObject(dis.hDC, hBitmapOld);
    DeleteDC(dis.hDC);
    DeleteObject(hBitmap);
  }
}

/********************************************************************
 *
 *  UIThemeFontProc
 *
 *Procedure of the system font dialog. Set colors of the dialog and its controls.
 *
 *[in] HWND hWnd      Window handle.
 *[in] UINT uMsg      Message.
 *[in] WPARAM wParam  First message parameter.
 *[in] LPARAM lParam  Second message parameter.
 *
 *Returns: message result.
 ********************************************************************/
LRESULT CALLBACK UIThemeFontProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
  LRESULT lResult;

  if (UIThemeIsDrawn())
  {
    if (uMsg == WM_INITDIALOG)
    {
      lResult=UIThemeCallProc(hWnd, uMsg, wParam, lParam);
      UIThemeSetDialog(hWnd);
      return lResult;
    }
    else if (uMsg == WM_DRAWITEM)
    {
      if (((DRAWITEMSTRUCT *)lParam)->CtlType == ODT_COMBOBOX)
      {
        UIThemeRecolorItem(hWnd, wParam, (DRAWITEMSTRUCT *)lParam, FALSE);
        return TRUE;
      }
    }
    else if (uMsg == WM_PAINT)
    {
      LOGFONTW lf;
      HFONT hFont;
      HFONT hFontOld;
      HWND hWndSample=GetDlgItem(hWnd, IDC_FONT_SAMPLE_UI);
      HDC hDC;
      RECT rcSample;
      wchar_t wszText[MAX_PATH];

      if (hWndSample)
      {
        //Sample is drawn on the dialog in place of the hidden control
        GetWindowRect(hWndSample, &rcSample);
        MapWindowPoints(NULL, hWnd, (POINT *)&rcSample, 2);
        ValidateRect(hWnd, &rcSample);
      }
      lResult=UIThemeDialogProc(hWnd, uMsg, wParam, lParam);

      if (hWndSample && (hDC=GetDC(hWnd)))
      {
        UIThemeFillRect(hDC, rcSample.left, rcSample.top, rcSample.right, rcSample.bottom, UITC_FACE);
        xmemset(&lf, 0, sizeof(LOGFONTW));
        SendMessageW(hWnd, WM_CHOOSEFONT_GETLOGFONT, 0, (LPARAM)&lf);

        if (hFont=CreateFontIndirectW(&lf))
        {
          hFontOld=(HFONT)SelectObject(hDC, hFont);
          SetBkMode(hDC, TRANSPARENT);
          SetTextColor(hDC, UIThemeGetColor(UITC_FACETEXT));
          GetWindowTextW(hWndSample, wszText, MAX_PATH);
          DrawTextW(hDC, wszText, -1, &rcSample, DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_NOPREFIX);
          SelectObject(hDC, hFontOld);
          DeleteObject(hFont);
        }
        ReleaseDC(hWnd, hDC);
      }
      return lResult;
    }
  }
  return UIThemeDialogProc(hWnd, uMsg, wParam, lParam);
}

/********************************************************************
 *
 *  UIThemeComboExProc
 *
 *Extended combobox procedure. List items are drawn by the control itself.
 *
 *[in] HWND hWnd      Window handle.
 *[in] UINT uMsg      Message.
 *[in] WPARAM wParam  First message parameter.
 *[in] LPARAM lParam  Second message parameter.
 *
 *Returns: message result.
 ********************************************************************/
LRESULT CALLBACK UIThemeComboExProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
  if (uMsg == WM_DRAWITEM && UIThemeIsDrawn())
  {
    UIThemeRecolorItem(hWnd, wParam, (DRAWITEMSTRUCT *)lParam, FALSE);
    return TRUE;
  }
  return UIThemeDialogProc(hWnd, uMsg, wParam, lParam);
}

/********************************************************************
 *
 *  UIThemeFolderComboProc
 *
 *Procedure of the folder combobox in the system file dialog. Dialog draws icon of the folder.
 *
 *[in] HWND hWnd      Window handle.
 *[in] UINT uMsg      Message.
 *[in] WPARAM wParam  First message parameter.
 *[in] LPARAM lParam  Second message parameter.
 *
 *Returns: message result.
 ********************************************************************/
LRESULT CALLBACK UIThemeFolderComboProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
  LRESULT lResult;
  DRAWITEMSTRUCT dis;
  COMBOBOXINFO cbi;

  lResult=UIThemeComboProc(hWnd, uMsg, wParam, lParam);

  if (uMsg == WM_PAINT && UIThemeIsDrawn())
  {
    cbi.cbSize=sizeof(COMBOBOXINFO);
    xmemset(&dis, 0, sizeof(DRAWITEMSTRUCT));
    dis.itemID=(UINT)SendMessage(hWnd, CB_GETCURSEL, 0, 0);

    if ((int)dis.itemID >= 0 && GetComboBoxInfo(hWnd, &cbi))
    {
      if (dis.hDC=GetDC(hWnd))
      {
        dis.CtlType=ODT_COMBOBOX;
        dis.CtlID=(UINT)GetDlgCtrlID(hWnd);
        dis.itemAction=ODA_DRAWENTIRE;
        dis.itemState=ODS_COMBOBOXEDIT;
        dis.hwndItem=hWnd;
        dis.rcItem=cbi.rcItem;
        dis.itemData=(ULONG_PTR)SendMessage(hWnd, CB_GETITEMDATA, dis.itemID, 0);
        SelectObject(dis.hDC, (HFONT)SendMessage(hWnd, WM_GETFONT, 0, 0));
        SendMessage(GetParent(hWnd), WM_DRAWITEM, dis.CtlID, (LPARAM)&dis);
        ReleaseDC(hWnd, dis.hDC);
      }
    }
  }
  return lResult;
}

/********************************************************************
 *
 *  UIThemeDrawToolbar
 *
 *Draw toolbar of the system dialog with colors of the current theme.
 *
 *[in,out] NMTBCUSTOMDRAW *tbcd  Parameter of the NM_CUSTOMDRAW notification.
 *
 *Returns: notification result.
 ********************************************************************/
LRESULT UIThemeDrawToolbar(NMTBCUSTOMDRAW *tbcd)
{
  RECT rc=tbcd->nmcd.rc;

  if (tbcd->nmcd.dwDrawStage == CDDS_PREERASE || tbcd->nmcd.dwDrawStage == CDDS_PREPAINT)
  {
    GetClientRect(tbcd->nmcd.hdr.hwndFrom, &rc);
    UIThemeFillRect(tbcd->nmcd.hdc, rc.left, rc.top, rc.right, rc.bottom, UITC_FACE);
    return (tbcd->nmcd.dwDrawStage == CDDS_PREERASE)?CDRF_SKIPDEFAULT:CDRF_NOTIFYITEMDRAW;
  }
  if (tbcd->nmcd.dwDrawStage == CDDS_ITEMPREPAINT)
  {
    if (tbcd->nmcd.uItemState & (CDIS_HOT|CDIS_SELECTED|CDIS_CHECKED))
      UIThemeFillRect(tbcd->nmcd.hdc, rc.left, rc.top, rc.right, rc.bottom, UITC_HOT);
    tbcd->clrText=UIThemeGetColor(UITC_FACETEXT);
    tbcd->clrTextHighlight=tbcd->clrText;
    return TBCDRF_NOBACKGROUND|TBCDRF_NOEDGES|TBCDRF_USECDCOLORS_UI;
  }
  return CDRF_DODEFAULT;
}

/********************************************************************
 *
 *  UIThemeFileProc
 *
 *Procedure of the system file dialog. Set colors of the dialog and its controls.
 *
 *[in] HWND hWnd      Window handle.
 *[in] UINT uMsg      Message.
 *[in] WPARAM wParam  First message parameter.
 *[in] LPARAM lParam  Second message parameter.
 *
 *Returns: message result.
 ********************************************************************/
LRESULT CALLBACK UIThemeFileProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
  wchar_t wszClass[MAX_PATH];

  if (UIThemeIsDrawn())
  {
    if (uMsg == WM_DRAWITEM && wParam == IDC_FILE_FOLDER_UI)
    {
      UIThemeRecolorItem(hWnd, wParam, (DRAWITEMSTRUCT *)lParam, TRUE);
      return TRUE;
    }
    else if (uMsg == WM_NOTIFY && ((NMHDR *)lParam)->code == NM_CUSTOMDRAW)
    {
      GetClassNameW(((NMHDR *)lParam)->hwndFrom, wszClass, MAX_PATH);
      if (!xstrcmpiW(wszClass, L"ToolbarWindow32"))
        return UIThemeDrawToolbar((NMTBCUSTOMDRAW *)lParam);
    }
    else if (uMsg == WM_PARENTNOTIFY && LOWORD(wParam) == WM_CREATE)
    {
      //New folder view, set colors before it is shown
      GetClassNameW((HWND)lParam, wszClass, MAX_PATH);
      if (!xstrcmpiW(wszClass, L"SHELLDLL_DefView"))
        UIThemeSubclass((HWND)lParam, UIThemeFileViewProc);
    }
  }
  return UIThemeDialogProc(hWnd, uMsg, wParam, lParam);
}

/********************************************************************
 *
 *  UIThemeFileListProc
 *
 *Procedure of the file list in the system file dialog.
 *
 *[in] HWND hWnd      Window handle.
 *[in] UINT uMsg      Message.
 *[in] WPARAM wParam  First message parameter.
 *[in] LPARAM lParam  Second message parameter.
 *
 *Returns: message result.
 ********************************************************************/
LRESULT CALLBACK UIThemeFileListProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
  if (uMsg == WM_THEMECHANGED && bUIThemeListLock)
    return 0;
  if (!UIThemeIsDrawn())
    return UIThemeEdgeProc(hWnd, uMsg, wParam, lParam);

  if (uMsg == WM_PAINT)
  {
    //Background of the sorted column can't be changed. System sets this column without messages.
    if ((int)UIThemeCallProc(hWnd, LVM_GETSELECTEDCOLUMN_UI, 0, 0) != -1)
      UIThemeCallProc(hWnd, LVM_SETSELECTEDCOLUMN_UI, (WPARAM)-1, 0);
  }
  else if (uMsg == WM_ERASEBKGND)
  {
    //List erases itself with system color, while it is being filled
    RECT rcClient;

    GetClientRect(hWnd, &rcClient);
    FillRect((HDC)wParam, &rcClient, hUIThemeWindowBrush);
    return 1;
  }
  else if (uMsg == LVM_SETBKCOLOR || uMsg == LVM_SETTEXTBKCOLOR)
  {
    //System sets its own colors after creation of the list
    lParam=UIThemeGetColor(UITC_WINDOW);
  }
  else if (uMsg == LVM_SETTEXTCOLOR)
    lParam=UIThemeGetColor(UITC_WINDOWTEXT);
  else if (uMsg == WM_PARENTNOTIFY && LOWORD(wParam) == WM_CREATE)
    UIThemeEnumControlsProc((HWND)lParam, 0);
  return UIThemeEdgeProc(hWnd, uMsg, wParam, lParam);
}

/********************************************************************
 *
 *  UIThemeFileViewProc
 *
 *Procedure of the folder view in the system file dialog. View is a parent of the file list.
 *
 *[in] HWND hWnd      Window handle.
 *[in] UINT uMsg      Message.
 *[in] WPARAM wParam  First message parameter.
 *[in] LPARAM lParam  Second message parameter.
 *
 *Returns: message result.
 ********************************************************************/
LRESULT CALLBACK UIThemeFileViewProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
  wchar_t wszClass[MAX_PATH];
  RECT rcClient;

  if (UIThemeIsDrawn())
  {
    if (uMsg == WM_ERASEBKGND)
    {
      GetClientRect(hWnd, &rcClient);
      FillRect((HDC)wParam, &rcClient, hUIThemeWindowBrush);
      return 1;
    }
    else if (uMsg == WM_PARENTNOTIFY && LOWORD(wParam) == WM_CREATE)
    {
      GetClassNameW((HWND)lParam, wszClass, MAX_PATH);
      if (!xstrcmpiW(wszClass, L"SysListView32"))
        UIThemeSetFileList(GetParent(hWnd));
    }
  }
  return UIThemeCallProc(hWnd, uMsg, wParam, lParam);
}

/********************************************************************
 *
 *  UIThemeSetFileDialog
 *
 *Set colors of the system file dialog according to the current theme.
 *
 *[in] HWND hDlg  Dialog handle.
 ********************************************************************/
void UIThemeSetFileDialog(HWND hDlg)
{
  HWND hWndFolder;

  if (UIThemeIsDrawn())
  {
    UIThemeSubclass(hDlg, UIThemeFileProc);
    if (hWndFolder=GetDlgItem(hDlg, IDC_FILE_FOLDER_UI))
      UIThemeSubclass(hWndFolder, UIThemeFolderComboProc);
    UIThemeSetFileList(hDlg);
    UIThemeSetDialog(hDlg);
  }
}

/********************************************************************
 *
 *  UIThemeSetFileList
 *
 *Set colors of the file list in the system file dialog. System creates new list for each folder.
 *
 *[in] HWND hDlg  Dialog handle.
 ********************************************************************/
void UIThemeSetFileList(HWND hDlg)
{
  HWND hWndView=NULL;
  HWND hWndList;

  if (UIThemeIsDrawn())
  {
    //View of the previous folder can still exist
    while (hWndView=FindWindowExW(hDlg, hWndView, L"SHELLDLL_DefView", NULL))
    {
      UIThemeSubclass(hWndView, UIThemeFileViewProc);
      if (hWndList=FindWindowExW(hWndView, NULL, L"SysListView32", NULL))
      {
        UIThemeSubclass(hWndList, UIThemeFileListProc);
      }
      EnumChildWindows(hWndView, UIThemeEnumControlsProc, 0);
      if (hWndList && SetPreferredAppModePtr && SetWindowThemePtr)
      {
        if (UIThemeGetType() == UITT_DARK)
        {
          //First theme has visible header of the group, but light scroll bars. Second theme has dark scroll bars, list isn't notified about it.
          SetWindowThemePtr(hWndList, L"DarkMode_ItemsView", NULL);
          bUIThemeListLock=TRUE;
          UIThemeSetScroll(hWndList);
          bUIThemeListLock=FALSE;
        }
        else SetWindowThemePtr(hWndList, L"Explorer", NULL);
      }
      RedrawWindow(hWndView, NULL, NULL, RDW_INVALIDATE|RDW_ERASE|RDW_FRAME|RDW_ALLCHILDREN);
    }
  }
}

/********************************************************************
 *
 *  UIThemeGetArrowRect
 *
 *Get place of the luminosity arrow in the system color dialog.
 *
 *[in] HWND hDlg  Dialog handle.
 *[out] RECT *rc  Rectangle in client coordinates.
 *
 *Returns: TRUE   success.
 *         FALSE  arrow isn't displayed.
 ********************************************************************/
BOOL UIThemeGetArrowRect(HWND hDlg, RECT *rc)
{
  HWND hWndLum=GetDlgItem(hDlg, IDC_COLOR_LUM_UI);
  RECT rcClient;
  int nSize=GetSystemMetrics(SM_CXVSCROLL);

  if (!hWndLum || !IsWindowVisible(hWndLum))
    return FALSE;
  GetClientRect(hDlg, &rcClient);
  GetWindowRect(hWndLum, rc);
  MapWindowPoints(NULL, hDlg, (POINT *)rc, 2);
  rc->left=rc->right;
  rc->right=min(rc->left + nSize, rcClient.right);
  rc->top=max(rc->top - nSize, 0);
  rc->bottom+=nSize;
  return (rc->left < rc->right);
}

/********************************************************************
 *
 *  UIThemeGetBoxRect
 *
 *Get place of the color boxes in the system color dialog.
 *
 *[in] HWND hDlg  Dialog handle.
 *[in] int nID    IDC_COLOR_BOX_UI or IDC_COLOR_CUSTOM_UI.
 *[out] RECT *rc  Rectangle in client coordinates with frame of the selected box.
 *
 *Returns: TRUE   success.
 *         FALSE  no such control.
 ********************************************************************/
BOOL UIThemeGetBoxRect(HWND hDlg, int nID, RECT *rc)
{
  HWND hWndBox=GetDlgItem(hDlg, nID);

  if (!hWndBox)
    return FALSE;
  GetWindowRect(hWndBox, rc);
  MapWindowPoints(NULL, hDlg, (POINT *)rc, 2);
  InflateRect(rc, 4, 4);
  return TRUE;
}

/********************************************************************
 *
 *  UIThemeRecolorRect
 *
 *Change pixels that are already drawn in the window.
 *
 *[in] HWND hWnd                  Window handle.
 *[in] const RECT *rc             Rectangle in client coordinates.
 *[in] UITHEMEPIXELPROC lpfnProc  Procedure that changes pixels. First pixel is top left.
 ********************************************************************/
void UIThemeRecolorRect(HWND hWnd, const RECT *rc, UITHEMEPIXELPROC lpfnProc)
{
  HDC hDC;

  if (hDC=GetDC(hWnd))
  {
    UIThemeRecolorDC(hDC, rc, lpfnProc);
    ReleaseDC(hWnd, hDC);
  }
}

/********************************************************************
 *
 *  UIThemeRecolorDC
 *
 *Change pixels of the device context.
 *
 *[in] HDC hDC                    Device context.
 *[in] const RECT *rc             Rectangle.
 *[in] UITHEMEPIXELPROC lpfnProc  Function that changes pixels.
 ********************************************************************/
void UIThemeRecolorDC(HDC hDC, const RECT *rc, UITHEMEPIXELPROC lpfnProc)
{
  BITMAPINFO bmi;
  HBITMAP hBitmap;
  HBITMAP hBitmapOld;
  HDC hMemDC;
  DWORD *lpPixels;
  int nWidth=rc->right - rc->left;
  int nHeight=rc->bottom - rc->top;

  xmemset(&bmi, 0, sizeof(BITMAPINFO));
  bmi.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);
  bmi.bmiHeader.biWidth=nWidth;
  bmi.bmiHeader.biHeight=-nHeight;
  bmi.bmiHeader.biPlanes=1;
  bmi.bmiHeader.biBitCount=32;
  bmi.bmiHeader.biCompression=BI_RGB;

  if (hBitmap=CreateDIBSection(hDC, &bmi, DIB_RGB_COLORS, (void **)&lpPixels, NULL, 0))
  {
    hMemDC=CreateCompatibleDC(hDC);
    hBitmapOld=(HBITMAP)SelectObject(hMemDC, hBitmap);
    BitBlt(hMemDC, 0, 0, nWidth, nHeight, hDC, rc->left, rc->top, SRCCOPY);
    GdiFlush();

    if (lpfnProc(lpPixels, nWidth, nHeight))
      BitBlt(hDC, rc->left, rc->top, nWidth, nHeight, hMemDC, 0, 0, SRCCOPY);

    SelectObject(hMemDC, hBitmapOld);
    DeleteDC(hMemDC);
    DeleteObject(hBitmap);
  }
}

/********************************************************************
 *
 *  UIThemeRecolorArrow
 *
 *Black luminosity arrow of the system color dialog isn't visible on dark background, so replace its color.
 *
 *[in] DWORD *lpPixels  Pixels.
 *[in] int nWidth       Width in pixels.
 *[in] int nHeight      Height in pixels.
 *
 *Returns: TRUE   pixels are changed.
 *         FALSE  pixels aren't changed.
 ********************************************************************/
BOOL UIThemeRecolorArrow(DWORD *lpPixels, int nWidth, int nHeight)
{
  DWORD dwText=UITHEME_PIXEL(UIThemeGetColor(UITC_FACETEXT));
  BOOL bChanged=FALSE;
  int i;

  for (i=0; i < nWidth * nHeight; ++i)
  {
    if (!(lpPixels[i] & 0x00FFFFFF))
    {
      lpPixels[i]=dwText;
      bChanged=TRUE;
    }
  }
  return bChanged;
}

/********************************************************************
 *
 *  UIThemeRecolorBoxes
 *
 *Replace sunken edges of the color boxes with one pixel frame.
 *
 *[in] DWORD *lpPixels  Pixels.
 *[in] int nWidth       Width in pixels.
 *[in] int nHeight      Height in pixels.
 *
 *Returns: TRUE   pixels are changed.
 *         FALSE  pixels aren't changed.
 ********************************************************************/
BOOL UIThemeRecolorBoxes(DWORD *lpPixels, int nWidth, int nHeight)
{
  DWORD dwOuter=UITHEME_PIXEL(GetSysColor(COLOR_3DSHADOW));
  DWORD dwInner=UITHEME_PIXEL(GetSysColor(COLOR_3DDKSHADOW));
  DWORD dwLight=UITHEME_PIXEL(GetSysColor(COLOR_3DHILIGHT));
  DWORD dwBorder=UITHEME_PIXEL(UIThemeGetColor(UITC_BORDER));
  DWORD dwText=UITHEME_PIXEL(UIThemeGetColor(UITC_FACETEXT));
  DWORD dwRing;
  DWORD *lpBox;
  BOOL bChanged=FALSE;
  int nBoxWidth;
  int nBoxHeight;
  int nRing;
  int x;
  int y;
  int i;

  for (y=1; y < nHeight - 4; ++y)
  {
    for (x=1; x < nWidth - 4; ++x)
    {
      //Find top left corner of the sunken edge
      lpBox=lpPixels + y * nWidth + x;
      if ((lpBox[0] & 0x00FFFFFF) != dwOuter || (lpBox[nWidth + 1] & 0x00FFFFFF) != dwInner)
        continue;
      for (nBoxWidth=1; x + nBoxWidth < nWidth - 1 && (lpBox[nBoxWidth] & 0x00FFFFFF) == dwOuter; ++nBoxWidth);
      for (nBoxHeight=1; y + nBoxHeight < nHeight - 1 && (lpBox[nBoxHeight * nWidth] & 0x00FFFFFF) == dwOuter; ++nBoxHeight);
      if (nBoxWidth < 4 || nBoxHeight < 4 || (lpBox[nBoxWidth] & 0x00FFFFFF) != dwLight || (lpBox[nBoxHeight * nWidth] & 0x00FFFFFF) != dwLight)
        continue;
      ++nBoxWidth;
      ++nBoxHeight;

      //Ring: -1 frame of the selected box, 0 outer edge, 1 inner edge
      for (nRing=-1; nRing <= 1; ++nRing)
      {
        if (nRing == -1)
        {
          if ((lpBox[-nWidth - 1] & 0x00FFFFFF) || (lpBox[nBoxHeight * nWidth + nBoxWidth] & 0x00FFFFFF))
            continue;
          dwRing=dwText;
        }
        else if (nRing == 0)
          dwRing=dwBorder;
        else
          dwRing=lpBox[2 * nWidth + 2];

        for (i=nRing; i < nBoxWidth - nRing; ++i)
        {
          lpBox[nRing * nWidth + i]=dwRing;
          lpBox[(nBoxHeight - 1 - nRing) * nWidth + i]=dwRing;
        }
        for (i=nRing; i < nBoxHeight - nRing; ++i)
        {
          lpBox[i * nWidth + nRing]=dwRing;
          lpBox[i * nWidth + nBoxWidth - 1 - nRing]=dwRing;
        }
      }
      bChanged=TRUE;
      x+=nBoxWidth - 1;
    }
  }
  return bChanged;
}

/********************************************************************
 *
 *  UIThemeRedrawBoxes
 *
 *System color dialog erases frame of the previous selected color with system color, so redraw all boxes.
 *
 *[in] HWND hDlg  Dialog handle.
 ********************************************************************/
void UIThemeRedrawBoxes(HWND hDlg)
{
  RECT rc;

  if (UIThemeGetBoxRect(hDlg, IDC_COLOR_BOX_UI, &rc))
    InvalidateRect(hDlg, &rc, TRUE);
  if (UIThemeGetBoxRect(hDlg, IDC_COLOR_CUSTOM_UI, &rc))
    InvalidateRect(hDlg, &rc, TRUE);
}

/********************************************************************
 *
 *  UIThemeColorBoxProc
 *
 *Procedure of the color boxes in the system color dialog.
 *
 *[in] HWND hWnd      Window handle.
 *[in] UINT uMsg      Message.
 *[in] WPARAM wParam  First message parameter.
 *[in] LPARAM lParam  Second message parameter.
 *
 *Returns: message result.
 ********************************************************************/
LRESULT CALLBACK UIThemeColorBoxProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
  //Dialog processes WM_KEYDOWN in the message hook
  if (uMsg == WM_KEYUP && UIThemeIsDrawn())
    UIThemeRedrawBoxes(GetParent(hWnd));
  return UIThemeStaticProc(hWnd, uMsg, wParam, lParam);
}

/********************************************************************
 *
 *  UIThemeColorProc
 *
 *Procedure of the system color dialog. Set colors of the dialog and its controls.
 *
 *[in] HWND hWnd      Window handle.
 *[in] UINT uMsg      Message.
 *[in] WPARAM wParam  First message parameter.
 *[in] LPARAM lParam  Second message parameter.
 *
 *Returns: message result.
 ********************************************************************/
LRESULT CALLBACK UIThemeColorProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
  LRESULT lResult;
  RECT rc;

  lResult=UIThemeDialogProc(hWnd, uMsg, wParam, lParam);

  if (UIThemeIsDrawn() && IsWindow(hWnd))
  {
    if (uMsg == WM_PAINT)
    {
      if (UIThemeGetBoxRect(hWnd, IDC_COLOR_BOX_UI, &rc))
        UIThemeRecolorRect(hWnd, &rc, UIThemeRecolorBoxes);
      if (UIThemeGetBoxRect(hWnd, IDC_COLOR_CUSTOM_UI, &rc))
        UIThemeRecolorRect(hWnd, &rc, UIThemeRecolorBoxes);
    }
    else if (uMsg == WM_LBUTTONDOWN)
    {
      if (UIThemeGetBoxRect(hWnd, IDC_COLOR_BOX_UI, &rc) && (short)LOWORD(lParam) < rc.right)
        UIThemeRedrawBoxes(hWnd);
    }
    else if (uMsg == WM_COMMAND && LOWORD(wParam) == IDC_COLOR_ADD_UI)
      UIThemeRedrawBoxes(hWnd);

    if (UIThemeGetType() == UITT_DARK && UIThemeGetArrowRect(hWnd, &rc))
    {
      if (uMsg == WM_PAINT || uMsg == WM_MOUSEMOVE || uMsg == WM_LBUTTONDOWN || uMsg == WM_LBUTTONUP)
        UIThemeRecolorRect(hWnd, &rc, UIThemeRecolorArrow);
      else if (uMsg == WM_COMMAND)
      {
        //Arrow can be moved after this message
        InvalidateRect(hWnd, &rc, TRUE);
      }
    }
  }
  return lResult;
}

#endif //THEME_FUNCTIONS
