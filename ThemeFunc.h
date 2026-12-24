/*****************************************************************
 *                  Window themes header v1.0                    *
 *                                                               *
 *                                                               *
 *Functions:                                                     *
 * UIThemeGetByIndex, UIThemeGetByName, UIThemeGetCurrent        *
 * UIThemeGetType, UIThemeGetColor, UIThemeSet                   *
 *****************************************************************/

#ifndef _THEMEFUNC_H_
#define _THEMEFUNC_H_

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

#endif //_THEMEFUNC_H_

#ifdef THEME_FUNCTIONS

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

  SendMessage(hWnd, AKDN_UITHEME, (WPARAM)UIThemeGetType(), 0);
  return TRUE;
}

#endif //THEME_FUNCTIONS
