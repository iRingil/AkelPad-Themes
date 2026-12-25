/*****************************************************************
 *                  Window themes header v1.0                    *
 *                                                               *
 *                                                               *
 *Functions:                                                     *
 * UIThemeGetByIndex, UIThemeGetByName, UIThemeGetCurrent        *
 * UIThemeGetType, UIThemeGetColor, UIThemeSet, UIThemeApply     *
 * UIThemeDrawMenuBitmap, UIThemeMessages, UIThemeIsDrawn        *
 * UIThemeFillRect, UIThemeStatusMessages, UIThemeTabMessages    *
 * UIThemeSetScroll, UIThemeDrawEdge                             *
 *****************************************************************/

#ifndef _THEMEFUNC_H_
#define _THEMEFUNC_H_

//Undocumented menu bar messages (Vista+)
#define WM_UAHDRAWMENU      0x0091 //lParam is a pointer to a UAHMENU structure.
#define WM_UAHDRAWMENUITEM  0x0092 //lParam is a pointer to a UAHDRAWMENUITEM structure.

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

//Windows 10 1903, first build with SetPreferredAppMode
#define UITHEME_MINBUILD    18362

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
  const wchar_t *wpName;         //Theme name.
  int nType;                     //See UITT_* defines.
  COLORREF crColors[UITC_COUNT]; //Colors, see UITC_* defines.
  AECOLORS aec;                  //Edit colors.
} UITHEME;

const UITHEME* UIThemeGetByIndex(int nIndex);
const UITHEME* UIThemeGetByName(const wchar_t *wpName);
const UITHEME* UIThemeGetCurrent();
int UIThemeGetType();
COLORREF UIThemeGetColor(int nColor);
BOOL UIThemeSet(HWND hWnd, const UITHEME *lpTheme);
void UIThemeApply(HWND hWnd);
BOOL UIThemeDrawMenuBitmap(HDC hDC, HMENU hMenu, int nPosition, const RECT *rcItem, COLORREF crText);
BOOL UIThemeMessages(HWND hWnd, HWND hWndMdiClient, UINT uMsg, WPARAM wParam, LPARAM lParam, LRESULT *lResult);
BOOL UIThemeIsDrawn();
void UIThemeFillRect(HDC hDC, int nLeft, int nTop, int nRight, int nBottom, int nColor);
BOOL UIThemeStatusMessages(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, LRESULT *lResult);
BOOL UIThemeTabMessages(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, LRESULT *lResult);
void UIThemeSetScroll(HWND hWnd);
void UIThemeDrawEdge(HWND hWnd);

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
     RGB(0x3C, 0x3C, 0x3C),   //UITC_BORDER
     RGB(0x38, 0x38, 0x38),   //UITC_HOT
     RGB(0x18, 0x18, 0x18),   //UITC_WINDOW
     RGB(0xE0, 0xE0, 0xE0),   //UITC_WINDOWTEXT
     RGB(0x26, 0x4F, 0x78),   //UITC_SELECTION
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
     RGB(0x26, 0x4F, 0x78),  //crSelBk
     RGB(0xD4, 0xD4, 0xD4),  //crActiveLineText
     RGB(0x24, 0x24, 0x24),  //crActiveLineBk
     RGB(0x6C, 0xB2, 0xF0),  //crUrlText
     RGB(0x2E, 0x2E, 0x2E),  //crActiveColumn
     RGB(0x3C, 0x3C, 0x3C),  //crColumnMarker
     RGB(0x9C, 0xCB, 0xF5),  //crUrlCursorText
     RGB(0xB4, 0x9C, 0xDC),  //crUrlVisitText
     RGB(0x30, 0x30, 0x30),  //crActiveLineBorder
     RGB(0xD4, 0xD4, 0xD4),  //crAltLineText
     RGB(0x1D, 0x1D, 0x1D),  //crAltLineBk
     RGB(0x24, 0x24, 0x24)}}, //crAltLineBorder
  {L"Dark gray", UITT_DARK,
    {RGB(0x48, 0x48, 0x48),
     RGB(0xE6, 0xE6, 0xE6),
     RGB(0x9A, 0x9A, 0x9A),
     RGB(0x5E, 0x5E, 0x5E),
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
     RGB(0x8C, 0xC4, 0xF5),
     RGB(0x50, 0x50, 0x50),
     RGB(0x5E, 0x5E, 0x5E),
     RGB(0xB0, 0xD6, 0xF8),
     RGB(0xC8, 0xB4, 0xE8),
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

//GetProcAddress
static BOOL bUIThemeInit=FALSE;
static HRESULT (WINAPI *DwmSetWindowAttributePtr)(HWND, DWORD, LPCVOID, DWORD)=NULL;
static int (WINAPI *SetPreferredAppModePtr)(int)=NULL;
static void (WINAPI *FlushMenuThemesPtr)(void)=NULL;
static HRESULT (WINAPI *SetWindowThemePtr)(HWND, LPCWSTR, LPCWSTR)=NULL;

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
 *[in] const UITHEME *lpTheme  Theme to set, NULL for standard theme.
 *
 *Returns: TRUE   theme is changed.
 *         FALSE  theme is already active.
 ********************************************************************/
BOOL UIThemeSet(HWND hWnd, const UITHEME *lpTheme)
{
  if (lpUIThemeCurrent == lpTheme)
    return FALSE;
  lpUIThemeCurrent=lpTheme;

  UIThemeApply(hWnd);
  SendMessage(hWnd, AKDN_UITHEME, (WPARAM)UIThemeGetType(), 0);
  return TRUE;
}

/********************************************************************
 *
 *  UIThemeApply
 *
 *Apply current theme to the window caption and menus.
 *
 *[in] HWND hWnd  Main window handle.
 *
 *Note:
 *  Do nothing on systems older than Windows 10 1903.
 ********************************************************************/
void UIThemeApply(HWND hWnd)
{
  COLORREF crCaption=DWMWA_DEFAULTCOLOR;
  COLORREF crCaptionText=DWMWA_DEFAULTCOLOR;
  COLORREF crBorder=DWMWA_DEFAULTCOLOR;
  BOOL bDark=(UIThemeGetType() == UITT_DARK);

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
      if (hModule=LoadLibraryA("dwmapi.dll"))
        DwmSetWindowAttributePtr=(HRESULT (WINAPI *)(HWND, DWORD, LPCVOID, DWORD))GetProcAddress(hModule, "DwmSetWindowAttribute");
      if (hModule=LoadLibraryA("uxtheme.dll"))
      {
        SetPreferredAppModePtr=(int (WINAPI *)(int))GetProcAddress(hModule, MAKEINTRESOURCEA(135));
        FlushMenuThemesPtr=(void (WINAPI *)(void))GetProcAddress(hModule, MAKEINTRESOURCEA(136));
        SetWindowThemePtr=(HRESULT (WINAPI *)(HWND, LPCWSTR, LPCWSTR))GetProcAddress(hModule, "SetWindowTheme");
      }
    }
  }

  //Popup menus
  if (SetPreferredAppModePtr && FlushMenuThemesPtr)
  {
    SetPreferredAppModePtr(bDark?PAM_FORCEDARK:PAM_DEFAULT);
    FlushMenuThemesPtr();
  }

  //Caption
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
  //Without dark popup menus leave menu bar to the system
  if (!lpUIThemeCurrent || !SetPreferredAppModePtr)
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
 *         FALSE  standard theme is active or system is older than Windows 10 1903.
 ********************************************************************/
BOOL UIThemeIsDrawn()
{
  return (lpUIThemeCurrent && SetPreferredAppModePtr);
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
    int nSize;
    int nDot;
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
      {
        nSize=GetSystemMetrics(SM_CXVSCROLL) / 5;
        nDot=(nSize + 1) / 2;

        for (y=0; y < 3; ++y)
        {
          for (x=0; x < 3 - y; ++x)
            UIThemeFillRect(hDC, rcClient.right - (x + 1) * nSize, rcClient.bottom - (y + 1) * nSize, rcClient.right - (x + 1) * nSize + nDot, rcClient.bottom - (y + 1) * nSize + nDot, UITC_GRAYTEXT);
        }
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
  else if (dwExStyle & WS_EX_STATICEDGE)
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

#endif //THEME_FUNCTIONS
