#include "AffairConsole.h"
#include "CommonData.h"
#include "Userup.h"
#include "BookBorrowInfo.h"
extern STU* st;
extern STU* headptr;
HWND hEditUserName = NULL;
HWND hEditSchoolNumber = NULL;
HWND hCombo = NULL;
HWND hEditBookNumber = NULL;
extern HWND hListView;
LRESULT CALLBACK AffairConsoleProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_CREATE:
    {
        HFONT Ttitle = CreateFont(
            54, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Arial");

        HFONT Tcontent = CreateFont(
            30, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, L"微软雅黑");

        HWND titlemsg = CreateWindowW(
            L"STATIC", L"事务处理",
            WS_CHILD | WS_VISIBLE | SS_LEFT,
            10, 10, 250, 50, hwnd, NULL, NULL, NULL);
        SendMessage(titlemsg, WM_SETFONT, (WPARAM)Ttitle, MAKELPARAM(FALSE, 0));

        HWND UserNameLabel = CreateWindowW(
            L"STATIC", L"姓名",
            WS_CHILD | WS_VISIBLE | SS_LEFT,
            10, 90, 150, 50, hwnd, NULL, NULL, NULL);
        SendMessage(UserNameLabel, WM_SETFONT, (WPARAM)Tcontent, MAKELPARAM(FALSE, 0));

        hEditUserName = CreateWindowExW(
            0, L"Edit", L"",
            WS_CHILD | WS_VISIBLE | WS_BORDER | ES_LEFT,
            200, 90, 400, 40,
            hwnd, (HMENU)3001, NULL, NULL);
        SendMessage(hEditUserName, WM_SETFONT, (WPARAM)Tcontent, MAKELPARAM(FALSE, 0));

        HWND SchoolNumberLabel = CreateWindowW(
            L"STATIC", L"学号",
            WS_CHILD | WS_VISIBLE | SS_LEFT,
            10, 150, 150, 50, hwnd, NULL, NULL, NULL);
        SendMessage(SchoolNumberLabel, WM_SETFONT, (WPARAM)Tcontent, MAKELPARAM(FALSE, 0));

        hEditSchoolNumber = CreateWindowExW(
            0, L"Edit", L"",
            WS_CHILD | WS_VISIBLE | WS_BORDER | ES_LEFT,
            200, 150, 400, 40,
            hwnd, (HMENU)3001, NULL, NULL);
        SendMessage(hEditSchoolNumber, WM_SETFONT, (WPARAM)Tcontent, MAKELPARAM(FALSE, 0));

        HWND BTypeLabel = CreateWindowW(
            L"STATIC", L"借书类型",
            WS_CHILD | WS_VISIBLE | SS_LEFT,
            10, 210, 150, 50, 
            hwnd, NULL, NULL, NULL);
        SendMessage(BTypeLabel, WM_SETFONT, (WPARAM)Tcontent, MAKELPARAM(FALSE, 0));

        hCombo = CreateWindowW(
            L"ComboBox", NULL,
            WS_VISIBLE | WS_CHILD | WS_BORDER | CBS_HASSTRINGS | CBS_DROPDOWNLIST,
            200, 210, 250, 130, 
            hwnd, (HMENU)3005, NULL, NULL);
        SendMessage(hCombo, WM_SETFONT, (WPARAM)Tcontent, MAKELPARAM(FALSE, 0));
        SendMessage(hCombo, CB_ADDSTRING, 0, (LPARAM)L"正常借书");
        SendMessage(hCombo, CB_ADDSTRING, 1, (LPARAM)L"预约借书");
        SendMessage(hCombo, CB_ADDSTRING, 2, (LPARAM)L"续借");
        SendMessage(hCombo, CB_SETCURSEL, 0, 0);

        HWND BookNumberLabel = CreateWindowW(
            L"STATIC", L"借书数量",
            WS_CHILD | WS_VISIBLE | SS_LEFT,
            10, 270, 150, 50, hwnd, NULL, NULL, NULL);
        SendMessage(BookNumberLabel, WM_SETFONT, (WPARAM)Tcontent, MAKELPARAM(FALSE, 0));

        hEditBookNumber = CreateWindowExW(
            0, L"Edit", L"",
            WS_CHILD | WS_VISIBLE | WS_BORDER | ES_LEFT,
            200, 270, 400, 40,
            hwnd, (HMENU)3002, NULL, NULL);
        SendMessage(hEditBookNumber, WM_SETFONT, (WPARAM)Tcontent, MAKELPARAM(FALSE, 0));

        HWND logout = CreateWindowW(
            L"BUTTON", L"添加信息",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            10, 600, 150, 50,
            hwnd, (HMENU)3020, NULL, NULL);
        SendMessage(logout, WM_SETFONT, (WPARAM)Tcontent, MAKELPARAM(FALSE, 0));
    }
    break;

    case WM_COMMAND:
    {
        if (LOWORD(wParam) == 3020)
        {
            // 获取编辑框内容
            WCHAR wUserName[25] = { 0 };
            WCHAR wSchoolNumber[25] = { 0 };
            int wType = -1;
            WCHAR wBookNumber[25] = { 0 };
            int wbookNumber;
            GetWindowText(hEditUserName, wUserName, 100);
            GetWindowText(hEditSchoolNumber, wSchoolNumber, 100);
            wType = SendMessage(hCombo, CB_GETCURSEL, 0, 0);
            GetWindowText(hEditBookNumber, wBookNumber, 100);
            wbookNumber = (int)wcstol(wBookNumber, NULL, 10);
            if (wcslen(wUserName) &&
                wcslen(wSchoolNumber) &&
                wcslen(wBookNumber) &&
                wType != -1) {
                if (headptr != NULL) {
                    if (find_name(TCHARToChar(wUserName)) == -1 ||
                        find_id(TCHARToChar(wSchoolNumber)) == -1) {
                        AddNewNode_after(TCHARToChar(wUserName),
                            TCHARToChar(wSchoolNumber),
                            wbookNumber,
                            wType);
                    }
                    else {
                        ChangeNode(TCHARToChar(wUserName),
                            TCHARToChar(wSchoolNumber),
                            wbookNumber,
                            wType,
                            find_name(TCHARToChar(wUserName)));
                    }
                    ListView_DeleteAllItems(hListView);
                    RenderData(hListView, NULL, NULL);
                    SetWindowText(hEditUserName, L"");
                    SetWindowText(hEditSchoolNumber, L"");
                    SendMessage(hCombo, CB_SETCURSEL, 0, 0);
                    SetWindowText(hEditBookNumber, L"");
                }
                else {
                    if (headptr != NULL) {
                        if (find_name(TCHARToChar(wUserName)) == -1 ||
                            find_id(TCHARToChar(wSchoolNumber)) == -1) {
                            NodeInit(TCHARToChar(wUserName),
                                TCHARToChar(wSchoolNumber),
                                wbookNumber,
                                wType);
                        }
                        else {
                            ChangeNode(TCHARToChar(wUserName),
                                TCHARToChar(wSchoolNumber),
                                wbookNumber,
                                wType,
                                find_name(TCHARToChar(wUserName)));
                        }
                        ListView_DeleteAllItems(hListView);
                        RenderData(hListView, NULL, NULL);
                        SetWindowText(hEditUserName, L"");
                        SetWindowText(hEditSchoolNumber, L"");
                        SendMessage(hCombo, CB_SETCURSEL, 0, 0);
                        SetWindowText(hEditBookNumber, L"");
                    }
                    if (WriteIn(st)) {
                        MessageBoxW(hwnd, L"添加数据成功！", L"提示", MB_OK);
                    }
                    else {
                        MessageBoxW(hwnd, L"添加数据失败！", L"提示", MB_OK);
                    }
                }
            }
            else {
                MessageBoxW(hwnd, L"信息没有填写完全！\n请检查！", L"警告", MB_OK);
            }
        }
    }
    break;

    case WM_DESTROY:
    {
        PostQuitMessage(0);
    }break;

    case WM_CTLCOLORSTATIC:
        SetBkMode((HDC)wParam, TRANSPARENT);
        break;

    default:
        return DefWindowProc(hwnd, message, wParam, lParam);
    }
    return 0;
}