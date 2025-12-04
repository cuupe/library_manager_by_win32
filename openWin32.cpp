#include "openWin32.h"
#include "D2dFc.h"
#include "MainPage.h"
#include "AffairConsole.h"
#include "BookBorrowInfo.h"
#include "Settings.h"
#include <commctrl.h>
#include "Userup.h"
extern int WW;
extern int WH;
extern HINSTANCE hInst;                                // 当前实例
extern WCHAR szTitle[MAX_LOADSTRING];                  // 标题栏文本
extern WCHAR szWindowClass[MAX_LOADSTRING];            // 主窗口类名
extern ATOM                MyRegisterClass(HINSTANCE hInstance);
extern BOOL                InitInstance(HINSTANCE, int);
extern LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    Areyousure(HWND, UINT, WPARAM, LPARAM);
HWND child_Main_Page = NULL;
HWND child_Affair_Console = NULL;
HWND child_Book_Borrow_Info = NULL;
HWND child_Settings_ = NULL;

void CenterWindow(HWND hWnd)
{
    if (hWnd == nullptr) return;
    // 获取屏幕尺寸
    int screenWidth = GetSystemMetrics(SM_CXSCREEN);
    int screenHeight = GetSystemMetrics(SM_CYSCREEN);
    // 计算窗口的左上角坐标
    int x = (screenWidth - WW) / 2;
    int y = (screenHeight - WH) / 2;
    // 设置窗口位置
    MoveWindow(hWnd, x, y, WW, WH, TRUE);
}

VOID Init(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    CenterWindow(hwnd);
    // 创建高质量字体
    HFONT hFont = CreateFont(
        25,                // 字体高度
        0,                // 字体宽度
        0,                // 字体角度
        0,                // 字体方向
        FW_NORMAL,        // 字体粗细
        FALSE,            // 是否斜体
        FALSE,            // 是否下划线
        FALSE,            // 是否删除线
        DEFAULT_CHARSET,  // 字符集
        OUT_DEFAULT_PRECIS, // 输出精度
        CLIP_DEFAULT_PRECIS, // 剪辑精度
        CLEARTYPE_QUALITY,   // 渲染质量（使用 ClearType）
        DEFAULT_PITCH | FF_DONTCARE, // 字体间距和系列
        L"微软雅黑"       // 字体名称
    );
    
    // 创建分组框
    HWND hwndGroupBox = CreateWindowW(
        L"BUTTON",
        L"导航栏",
        WS_CHILD | WS_VISIBLE | BS_GROUPBOX,
        0, 0, 200, 750,
        hwnd,               
        NULL,
        (HINSTANCE)GetWindowLongPtr(hwnd, GWLP_HINSTANCE),                // 当前实例
        NULL);
    SendMessage(hwndGroupBox, WM_SETFONT, (WPARAM)hFont, MAKELPARAM(TRUE, 0));
    
    HWND Button = CreateWindowW(
        L"button",
        L"主页",
        WS_CHILD | WS_VISIBLE | BS_AUTORADIOBUTTON | WS_TABSTOP,
        WW*0.02, WH*0.04, 150, 40,
        hwnd,
        (HMENU)MainPage, 
        (HINSTANCE)GetWindowLongPtr(hwnd, GWLP_HINSTANCE),
        NULL);
    SendMessage(Button, WM_SETFONT, (WPARAM)hFont, MAKELPARAM(TRUE, 0));

    HWND Button1 = CreateWindowW(
        L"button",
        L"借书详情",
        WS_CHILD | WS_VISIBLE | BS_AUTORADIOBUTTON | WS_TABSTOP,
        WW * 0.02, WH * 0.04 + 100, 150, 40,
        hwnd,
        (HMENU)BookBorrowInfo,
        (HINSTANCE)GetWindowLongPtr(hwnd, GWLP_HINSTANCE),
        NULL);
    SendMessage(Button1, WM_SETFONT, (WPARAM)hFont, MAKELPARAM(TRUE, 0));

    HWND Button2 = CreateWindowW(
        L"button",
        L"事务处理",
        WS_CHILD | WS_VISIBLE | BS_AUTORADIOBUTTON | WS_TABSTOP,
        WW * 0.02, WH * 0.04 + 200, 150, 40,
        hwnd,
        (HMENU)AffairConsole,
        (HINSTANCE)GetWindowLongPtr(hwnd, GWLP_HINSTANCE),
        NULL);
    SendMessage(Button2, WM_SETFONT, (WPARAM)hFont, MAKELPARAM(TRUE, 0));

    HWND Button3 = CreateWindowW(
        L"button",
        L"设置",
        WS_CHILD | WS_VISIBLE | BS_AUTORADIOBUTTON | WS_TABSTOP,
        WW * 0.02, WH * 0.04 + 300, 150, 40,
        hwnd,
        (HMENU)Settings,
        (HINSTANCE)GetWindowLongPtr(hwnd, GWLP_HINSTANCE),
        NULL);
    SendMessage(Button3, WM_SETFONT, (WPARAM)hFont, MAKELPARAM(TRUE, 0));
    // 注册子窗口类
    WNDCLASS Main_Page = { 0 };
    Main_Page.lpfnWndProc = MainPageProc;
    Main_Page.hInstance = ((LPCREATESTRUCT)lParam)->hInstance;
    Main_Page.lpszClassName = L"MainPageClass";
    RegisterClass(&Main_Page);

    WNDCLASS Affair_Console = { 0 };
    Affair_Console.lpfnWndProc = AffairConsoleProc;
    Affair_Console.hInstance = ((LPCREATESTRUCT)lParam)->hInstance;
    Affair_Console.lpszClassName = L"AffairConsoleClass";
    RegisterClass(&Affair_Console);

    WNDCLASS Book_Borrow_Info = { 0 };
    Book_Borrow_Info.lpfnWndProc = BookBorrowInfoProc;
    Book_Borrow_Info.hInstance = ((LPCREATESTRUCT)lParam)->hInstance;
    Book_Borrow_Info.lpszClassName = L"BookBorrowInfoClass";
    RegisterClass(&Book_Borrow_Info);

    WNDCLASS Settings_ = { 0 };
    Settings_.lpfnWndProc = SettingsProc;
    Settings_.hInstance = ((LPCREATESTRUCT)lParam)->hInstance;
    Settings_.lpszClassName = L"SettingsClass";
    RegisterClass(&Settings_);

    // 创建子窗口
    child_Main_Page = CreateWindowEx(
        0, L"MainPageClass", NULL,
        WS_CHILD | WS_VISIBLE,
        250, 0, 1000, 750,
        hwnd, (HMENU)600, NULL, NULL);

    child_Affair_Console = CreateWindowEx(
        0, L"AffairConsoleClass", NULL,
        WS_CHILD | WS_VISIBLE,
        250, 0, 1000, 750,
        hwnd, (HMENU)601, NULL, NULL);
    ShowWindow(child_Affair_Console, SW_HIDE);
    
    child_Book_Borrow_Info = CreateWindowEx(
        0, L"BookBorrowInfoClass", NULL,
        WS_CHILD | WS_VISIBLE,
        250, 0, 1000, 750,
        hwnd, (HMENU)602, NULL, NULL);
    ShowWindow(child_Book_Borrow_Info, SW_HIDE);

    
    child_Settings_ = CreateWindowEx(
        0, L"SettingsClass", NULL,
        WS_CHILD | WS_VISIBLE,
        250, 0, 1000, 750,
        hwnd, (HMENU)603, NULL, NULL);
    ShowWindow(child_Settings_, SW_HIDE);


    SendMessage(Button, BM_SETCHECK, BST_CHECKED, 0);
}

INT_PTR CALLBACK toLogin(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam) {
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG: {
        return (INT_PTR)TRUE;
    }
    case WM_COMMAND:
    {
        if (LOWORD(wParam) == IDLOGIN)
        {
            // 获取用户名和密码
            TCHAR UName[25];
            TCHAR UPassword[25];

            // 从编辑框中获取文本
            GetWindowText(GetDlgItem(hDlg, U_NAME), UName, 25);
            GetWindowText(GetDlgItem(hDlg, U_PASSWORD), UPassword, 25);

            if (Login(hDlg, TCHARToChar(UName), TCHARToChar(UPassword))) {
                EndDialog(hDlg, LOWORD(wParam));
                return (INT_PTR)TRUE;
            }
        }
        else if (LOWORD(wParam) == IDREGISTER) {
            DialogBox(hInst, MAKEINTRESOURCE(REGISTERPAGE), hDlg, toRegister);
        }
        else if (LOWORD(wParam) == IDCANCEL) {
            DestroyWindow(hDlg);
            return (INT_PTR)FALSE;
        }
    }
        break;
    case WM_CLOSE: {
        DestroyWindow(hDlg);
        return (INT_PTR)FALSE;
    }
    break;
    }
    return (INT_PTR)FALSE;
}

INT_PTR CALLBACK toRegister(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam) {
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;

    case WM_COMMAND:
    {
        if (LOWORD(wParam) == TOREGISTER) {
            // 获取用户名和密码
            TCHAR UName[25];
            TCHAR UPassword[25];

            // 从编辑框中获取文本
            GetWindowText(GetDlgItem(hDlg, U_NAME_R), UName, 25);
            GetWindowText(GetDlgItem(hDlg, U_PASSWORD_R), UPassword, 25);

            if (_tcslen(UName) > 0 && 
                _tcslen(UPassword)> 0 &&
                _tcslen(UName) < 25 &&
                _tcslen(UPassword) < 25) {
                Register(hDlg, TCHARToChar(UName), TCHARToChar(UPassword));
                EndDialog(hDlg, LOWORD(wParam));
            }
            if (_tcslen(UName) == 0) {
                MessageBoxW(hDlg, L"用户名不得为空！", L"警告", MB_OK);
            }
            else if (_tcslen(UName) > 25) {
                MessageBoxW(hDlg, L"用户名过长！", L"警告", MB_OK);
            }
            if (_tcslen(UPassword) == 0) {
                MessageBoxW(hDlg, L"密码不得为空！", L"警告", MB_OK);
            }
            else if (_tcslen(UPassword) > 25) {
                MessageBoxW(hDlg, L"密码过长！", L"警告", MB_OK);
            }


        }
        else if (LOWORD(wParam) == IDCANCEL) {
            EndDialog(hDlg, LOWORD(wParam));
        }
    }
    break;
    case WM_CLOSE: {
        EndDialog(hDlg, LOWORD(wParam));
        return (INT_PTR)FALSE;
    }
    }
    return (INT_PTR)FALSE;
}