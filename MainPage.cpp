#include "MainPage.h"


LRESULT CALLBACK MainPageProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_CREATE:
    {
        // 创建字体对象
        HFONT Ttitle = CreateFont(
            54,                        // 字体高度
            0,                         // 字体宽度
            0,                         // 字体方向
            0,                         // 字符集
            FW_BOLD,                   // 字体粗细
            FALSE,                     // 是否斜体
            FALSE,                     // 是否下划线
            FALSE,                     // 是否删除线
            DEFAULT_CHARSET,           // 字符集
            OUT_DEFAULT_PRECIS,        // 输出精度
            CLIP_DEFAULT_PRECIS,       // 剪切精度
            DEFAULT_QUALITY,           // 输出质量
            DEFAULT_PITCH | FF_SWISS,  // 字体族
            L"Arial");                 // 字体名称

        HFONT Tcontent = CreateFont(
            30,                        // 字体高度
            0,                         // 字体宽度
            0,                         // 字体方向
            0,                         // 字符集
            FW_BOLD,                   // 字体粗细
            FALSE,                     // 是否斜体
            FALSE,                     // 是否下划线
            FALSE,                     // 是否删除线
            DEFAULT_CHARSET,           // 字符集
            OUT_DEFAULT_PRECIS,        // 输出精度
            CLIP_DEFAULT_PRECIS,       // 剪切精度
            DEFAULT_QUALITY,           // 输出质量
            DEFAULT_PITCH | FF_SWISS,  // 字体族
            L"微软雅黑");                 // 字体名称
        // 创建静态文本控件
        HWND titlemsg=CreateWindowW(
            L"STATIC", 
            L"主页",
            WS_CHILD | WS_VISIBLE | SS_LEFT,
            10, 10, 280, 50,
            hwnd, 
            NULL,
            NULL, 
            NULL);
        SendMessage(titlemsg, WM_SETFONT, (WPARAM)Ttitle, MAKELPARAM(FALSE, 0));


        HWND mainmsg=CreateWindowW(
            L"STATIC",
            L"欢迎使用图书管理系统\n本图书管理系统专注于借书管理与借书信息\n记录。它为图书馆提供高效管理工具，支\n持图书借阅、归还操作，实时更新库存状态。系\n统详细记录借书信息，包括借阅人、借阅时间、归还期\n限等，方便查询与统计。通过优化借书流程，提升管理效率，\n确保图书资源合理利用，满足读者需求。",
            WS_CHILD | WS_VISIBLE | SS_LEFT | SS_LEFTNOWORDWRAP,
            10, 90, 700, 500,
            hwnd,
            NULL,
            NULL,
            NULL);
        SendMessage(mainmsg, WM_SETFONT, (WPARAM)Tcontent, MAKELPARAM(FALSE, 0));
        break;
    }
    break;

    case WM_COMMAND:
    {

    }
    break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    case WM_CTLCOLORSTATIC:
        SetBkMode((HDC)wParam, TRANSPARENT);
        break;
    default:
        return DefWindowProc(hwnd, message, wParam, lParam);
    }
    return 0;
}