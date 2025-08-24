#pragma comment(linker,"\"/manifestdependency:type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")

#include <windows.h>
#include "resource.h"

#include <shellscalingapi.h>   // SetProcessDpiAwarenessContext
#pragma comment(lib, "shcore.lib")

HINSTANCE g_hInst;
HICON g_hIcon = NULL;
int   g_iconSize = 64;   // 基準アイコンサイズ(px)
UINT  g_baseDPI = 96;    // 初期 DPI

void LoadScaledIcon(UINT dpi)
{
    int size = MulDiv(g_iconSize, dpi, 96);

    if (g_hIcon)
    {
        DestroyIcon(g_hIcon);
        g_hIcon = NULL;
    }

    g_hIcon = (HICON)LoadImage(
        g_hInst,
        MAKEINTRESOURCE(IDI_ICON1),    // または MAKEINTRESOURCE(IDI_MYICON)
        IMAGE_ICON,
        size, size,
        LR_DEFAULTSIZE);
}

//----------------------------------------------
// アイコンを中央に描画
//----------------------------------------------
void DrawIconInDialog(HWND hDlg, HDC hdc)
{
    if (!g_hIcon) return;

    RECT rc;
    GetClientRect(hDlg, &rc);

    ICONINFO info;
    BITMAP bm;
    GetIconInfo(g_hIcon, &info);
    GetObject(info.hbmColor, sizeof(bm), &bm);
    int w = bm.bmWidth;
    int h = bm.bmHeight;
    DeleteObject(info.hbmColor);
    DeleteObject(info.hbmMask);

    int x = w / 4;
    int y = h / 4;

    DrawIconEx(hdc, x, y, g_hIcon, w, h, 0, NULL, DI_NORMAL);
}

//----------------------------------------------
// ダイアログプロシージャ
//----------------------------------------------
INT_PTR CALLBACK DlgProc(HWND hDlg, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
    case WM_INITDIALOG:
    {
        // 初期 DPI を取得
        g_baseDPI = GetDpiForWindow(hDlg);

        LoadScaledIcon(g_baseDPI);
        return TRUE;
    }

    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hDlg, &ps);
        DrawIconInDialog(hDlg, hdc);
        EndPaint(hDlg, &ps);
        return TRUE;
    }

    case WM_DPICHANGED:
    {
        // OS が自動でリサイズ & レイアウト済み
        UINT newDPI = HIWORD(wParam);

        // アイコンサイズだけ自前でスケーリング
        LoadScaledIcon(newDPI);
        InvalidateRect(hDlg, NULL, TRUE);

        return 0;
    }

    case WM_CLOSE:
        EndDialog(hDlg, 0);
        return TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return TRUE;
        }
        break;
    }

    return FALSE;
}

//----------------------------------------------
// WinMain
//----------------------------------------------
int APIENTRY wWinMain(HINSTANCE hInstance, HINSTANCE, LPWSTR, int)
{
    g_hInst = hInstance;

    // アプリ全体を Per-Monitor v2 DPI Aware にする
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

    // 標準ダイアログを起動（リソース IDD_MAIN 使用）
    return (int)DialogBoxParam(hInstance, MAKEINTRESOURCE(IDD_DIALOG1), NULL, DlgProc, 0);
}