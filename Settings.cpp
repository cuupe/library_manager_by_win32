#include "Settings.h"
#include "Userup.h"
#include "SettingData.h"

HWND changeUserName = NULL;
HWND changeUserPsd = NULL;

LRESULT CALLBACK SettingsProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{

    switch (message)
    {
    case WM_CREATE:
    {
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
            L"微软雅黑");               // 字体名称

        // 创建静态文本控件
        HWND titlemsg = CreateWindowW(
            L"STATIC",
            L"设置",
            WS_CHILD | WS_VISIBLE | SS_LEFT,
            10, 10, 100, 50,
            hwnd,
            NULL,
            NULL,
            NULL);
        SendMessage(titlemsg, WM_SETFONT, (WPARAM)Ttitle, MAKELPARAM(FALSE, 0));
        
        HWND username = CreateWindowW(
            L"STATIC",
            L"修改用户名",
            WS_CHILD | WS_VISIBLE | SS_LEFT,
            10, 90, 150, 50,
            hwnd,
            NULL,
            NULL,
            NULL);
        SendMessage(username, WM_SETFONT, (WPARAM)Tcontent, MAKELPARAM(FALSE, 0));
        changeUserName = CreateWindowEx(
            0,
            L"Edit",
            L"",
            WS_CHILD | WS_VISIBLE | WS_BORDER | SS_LEFT,
            200, 90, 400, 40,
            hwnd,
            (HMENU)37,
            NULL,
            NULL);
        SendMessage(changeUserName, WM_SETFONT, (WPARAM)Tcontent, MAKELPARAM(FALSE, 0));
        HWND CNameSure = CreateWindowW(
            L"BUTTON",
            L"确定更改用户名",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            650, 90, 175, 50,
            hwnd,
            (HMENU)32,
            NULL,
            NULL);
        SendMessage(CNameSure, WM_SETFONT, (WPARAM)Tcontent, MAKELPARAM(FALSE, 0));
        
        HWND userpsd = CreateWindowW(
            L"STATIC",
            L"修改密码",
            WS_CHILD | WS_VISIBLE | SS_LEFT,
            10, 170, 150, 50,
            hwnd,
            NULL,
            NULL,
            NULL);
        SendMessage(userpsd, WM_SETFONT, (WPARAM)Tcontent, MAKELPARAM(FALSE, 0));
        changeUserPsd = CreateWindowEx(
            0,
            L"Edit",
            L"",
            WS_CHILD | WS_VISIBLE | WS_BORDER | SS_LEFT,
            200, 170, 400, 40,
            hwnd,
            (HMENU)36,
            NULL,
            NULL);
        SendMessage(changeUserPsd,WM_SETFONT, (WPARAM)Tcontent, MAKELPARAM(FALSE, 0));
        HWND CPsdSure = CreateWindowW(
            L"BUTTON",
            L"确定更改密码",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            650, 170, 175, 50,
            hwnd,
            (HMENU)33,
            NULL,
            NULL);
        SendMessage(CPsdSure, WM_SETFONT, (WPARAM)Tcontent, MAKELPARAM(FALSE, 0));

        HWND deleteuser = CreateWindowW(
            L"BUTTON",
            L"注销用户",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            10, 500, 150, 50,
            hwnd,
            (HMENU)34,
            NULL,
            NULL);
        SendMessage(deleteuser, WM_SETFONT, (WPARAM)Tcontent, MAKELPARAM(FALSE, 0));
    


        HWND logout = CreateWindowW(
            L"BUTTON",
            L"退出登录",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            10, 600, 150, 50,
            hwnd,
            (HMENU)35,
            NULL,
            NULL);
        SendMessage(logout, WM_SETFONT, (WPARAM)Tcontent, MAKELPARAM(FALSE, 0));
        
    }
    break;

        case WM_COMMAND:
        {
            int wmId = LOWORD(wParam);
            switch (wmId)
            {
            case 32: // 确定更改用户名
            {
                TCHAR newUsername[25];
                GetWindowText(changeUserName, newUsername, 25);

                if (_tcslen(newUsername) == 0) {
                    MessageBox(hwnd, L"未输入新的用户名", L"错误", MB_OK);
                    break;
                }
                // 更新当前用户UID记录
                if (updateNodeUID(hwnd, TCHARToChar(newUsername))) {

                    // 保存更改到文件
                    if (saveUserListToFile()) {
                        MessageBox(hwnd, L"用户名已更改并保存", L"提示", MB_OK | MB_ICONINFORMATION);
                    }
                    else {
                        MessageBox(hwnd, L"用户名已更改但保存失败", L"警告", MB_OK | MB_ICONWARNING);
                    }

                    SetWindowText(changeUserName, L"");
                }
                else {
                    MessageBox(hwnd, L"更改用户名失败", L"错误", MB_OK | MB_ICONERROR);
                }
            }
            break;

            case 33: // 确定更改密码
            {
                TCHAR newPassword[26] = { 0 };
                GetWindowText(changeUserPsd, newPassword, 26);

                if (_tcslen(newPassword) == 0) {
                    MessageBox(hwnd, L"未输入新密码", L"错误", MB_OK | MB_ICONERROR);
                    break;
                }

                if (updateNodePassword(hwnd, TCHARToChar(newPassword))) {
                    // 保存更改到文件
                    if (saveUserListToFile()) {
                        MessageBox(hwnd, L"密码已更改并保存", L"提示", MB_OK | MB_ICONINFORMATION);
                    }
                    else {
                        MessageBox(hwnd, L"密码已更改但保存失败", L"警告", MB_OK | MB_ICONWARNING);
                    }

                    SetWindowText(changeUserPsd, L"");
                }
                else {
                    MessageBox(hwnd, L"更改密码失败", L"错误", MB_OK | MB_ICONERROR);
                }
            }
            break;

            case 34: // 注销用户
            {
                int result = MessageBox(hwnd, L"确定要注销用户吗？", L"确认", MB_YESNO | MB_ICONQUESTION);
                if (result == IDYES)
                {
                    // 执行注销用户操作并保存
                    if (deleteNodeByUID(hwnd)) {
                        MessageBox(hwnd, L"用户已注销并保存", L"提示", MB_OK | MB_ICONINFORMATION);
                    }
                    else {
                        MessageBox(hwnd, L"用户已注销但保存失败", L"警告", MB_OK | MB_ICONWARNING);
                    }

                    // 退出设置窗口
                    PostMessage(hwnd, WM_CLOSE, 0, 0);
                }
                else {
                    MessageBoxW(hwnd, L"注销失败！", L"错误！", MB_OK);
                }
            }
            break;

            case 35: // 退出登录
            {
                int result = MessageBox(hwnd, L"确定要退出登录吗？", L"确认", MB_YESNO | MB_ICONQUESTION);
                if (result == IDYES)
                {
                    PostQuitMessage(0);
                }
            }
            break;
            }
        }
        break;
    case WM_CHAR:
        if (GetFocus() == changeUserName) {
            // 获取当前编辑框的文本长度
            int nLength = GetWindowTextLength(changeUserName);
            if (nLength >= 25) {
                MessageBox(hwnd, L"用户名过长", L"警告", MB_YESNO | MB_ICONEXCLAMATION);
                return 0;
            }
        }
        else if (GetFocus() == changeUserPsd) {
            int nLength = GetWindowTextLength(changeUserPsd);
            if (nLength >= 25) {
                MessageBox(hwnd, L"密码过长", L"警告", MB_YESNO | MB_ICONEXCLAMATION);
                return 0;
            }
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