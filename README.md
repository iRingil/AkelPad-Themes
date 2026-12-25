# AkelPad Themes

A fork of [AkelPad](https://sourceforge.net/projects/akelpad/) by Alexander Shengalts (Instructor) that adds window themes to the editor itself, without a separate plugin.

![Deep dark, Dark gray, Light gray and a user theme](.github/themes.png)

*Deep dark, Dark gray, Light gray and a theme created by user*

## What is different

- Three window themes: **Deep dark**, **Dark gray** and **Light gray**. Choose one in `View > Colors...`.
- **Standard** is active by default. It draws windows as the original AkelPad does.
- Themes that you save in the same dialog recolor the whole program too.
- The theme covers menus, tabs, status bar, scroll bars, dialogs and the plugins that have own windows.
- Plugins can ask for the theme colors and are notified when the theme is changed.
- Several fixes that don't depend on themes.

Window themes need Windows 10 1903 or newer. On older systems the program looks like the original one.

## For plugin authors

Everything is described in [AkelDLL.h](AkelFiles/Plugs/AkelDLL/AkelDLL.h):

| Message | Purpose |
|---|---|
| `AKD_GETUITHEME` | Get type of the window theme: standard, dark or light |
| `AKD_GETUICOLOR` | Get color of the window theme |
| `AKD_SETUIDIALOG` | Draw dialog and its controls with colors of the window theme |
| `AKDN_UITHEME` | Notification: window theme has been changed |

For a plugin with an ordinary settings dialog one line at the end of `WM_INITDIALOG` is enough:

```c
SendMessage(hMainWnd, AKD_SETUIDIALOG, (WPARAM)hDlg, 0);
```

## Source

The tag `upstream-r4554` is an unchanged copy of `trunk/akelpad_4` at SVN revision 4554. [All changes since it](https://github.com/iRingil/AkelPad-Themes/compare/upstream-r4554...main) are made as small separate commits. Most of the theme code is in [ThemeFunc.h](ThemeFunc.h).

## License

BSD, the same as the original AkelPad.
