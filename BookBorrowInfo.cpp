#define _CRT_SECURE_NO_WARNINGS

#include "BookBorrowInfo.h"
extern STU* headptr;
HWND hListView = NULL;
HWND Search = NULL;
HWND filterType = NULL;
HWND DeleteItem = NULL;
HWND inputPlace = NULL;

LRESULT CALLBACK BookBorrowInfoProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_CREATE: {
        HFONT Ttitle = CreateFont(
            54, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
            CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Arial");

        HFONT Tcontent = CreateFont(
            30, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, L"微软雅黑");
        HFONT hFont = CreateFont(
            20, 0, 0, 10, FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"微软雅黑");
        // 创建列表视图
        hListView = CreateWindowEx(WS_EX_COMPOSITED,
            WC_LISTVIEW,
            NULL,
            WS_CHILD | WS_VISIBLE | LVS_REPORT | LVS_EDITLABELS | WS_VSCROLL | WS_CLIPCHILDREN | LVS_SHOWSELALWAYS,
            20, 80, 800, 600, hwnd, NULL, NULL, NULL);
        SendMessage(hListView, WM_SETFONT, (WPARAM)hFont, TRUE);
        // 设置列表视图列
        LVCOLUMN col = { 0 };
        col.mask = LVCF_TEXT | LVCF_WIDTH;

        col.pszText = (WCHAR*)L"姓名";
        col.cx = 250;
        ListView_InsertColumn(hListView, 0, &col);

        col.pszText = (WCHAR*)L"学号";
        col.cx = 250;
        ListView_InsertColumn(hListView, 1, &col);

        col.pszText = (WCHAR*)L"借书数量";
        col.cx = 100;
        ListView_InsertColumn(hListView, 2, &col);

        col.pszText = (WCHAR*)L"借书类型";
        col.cx = 200;
        ListView_InsertColumn(hListView, 3, &col);


        HWND titlemsg = CreateWindowW(
            L"STATIC",
            L"借书详情",
            WS_CHILD | WS_VISIBLE | SS_LEFT,
            10, 10, 280, 80,
            hwnd,
            NULL,
            NULL,
            NULL);
        SendMessage(titlemsg, WM_SETFONT, (WPARAM)Ttitle, MAKELPARAM(FALSE, 0));

        inputPlace = CreateWindowExW(
            0, L"Edit", L"",
            WS_CHILD | WS_VISIBLE | WS_BORDER | ES_LEFT,
            400, 10, 400, 40,
            hwnd, (HMENU)7000, NULL, NULL);
        SendMessage(inputPlace, WM_SETFONT, (WPARAM)Tcontent, MAKELPARAM(FALSE, 0));

        filterType = CreateWindowW(
            L"ComboBox", NULL,
            WS_VISIBLE | WS_CHILD | WS_BORDER | CBS_HASSTRINGS | CBS_DROPDOWNLIST,
            850, 10, 150, 40,
            hwnd, (HMENU)7001, NULL, NULL);
        SendMessage(filterType, WM_SETFONT, (WPARAM)Tcontent, MAKELPARAM(FALSE, 0));
        SendMessage(filterType, CB_ADDSTRING, 0, (LPARAM)L"根据姓名");
        SendMessage(filterType, CB_ADDSTRING, 1, (LPARAM)L"根据学号");
        SendMessage(filterType, CB_SETCURSEL, 0, 0);

        Search = CreateWindowW(
            L"BUTTON", L"搜索",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            850, 80, 150, 50,
            hwnd, (HMENU)7002, NULL, NULL);
        SendMessage(Search, WM_SETFONT, (WPARAM)Tcontent, MAKELPARAM(FALSE, 0));

        DeleteItem = CreateWindowW(
            L"BUTTON", L"删除",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            850, 150, 150, 50,
            hwnd, (HMENU)7003, NULL, NULL);
        SendMessage(DeleteItem, WM_SETFONT, (WPARAM)Tcontent, MAKELPARAM(FALSE, 0));

        RenderData(hListView, NULL, NULL);

    }break;
    case WM_COMMAND:
    {
        switch (LOWORD(wParam)) {
        case 7002: {
            WCHAR inputs[25] = { 0 };
            int filter_Type = SendMessage(filterType, CB_GETCURSEL, 0, 0);
            GetWindowText(inputPlace, inputs, 25);
            if (_tcslen(inputs) > 0) {
                ListView_DeleteAllItems(hListView);
                RenderData(hListView, TCHARToChar(inputs), filter_Type);
            }
            else {
                ListView_DeleteAllItems(hListView);
                RenderData(hListView, NULL, NULL);
            }
        }break;
        case 7003: {
            WCHAR inputs[25] = { 0 };
            int filter_Type = SendMessage(filterType, CB_GETCURSEL, 0, 0);
            GetWindowText(inputPlace, inputs, 25);
            if (_tcslen(inputs) > 0) {
                if (filter_Type == 0) {
                    DeleteNode(find_name(TCHARToChar(inputs)));
                }
                else {
                    DeleteNode(find_id(TCHARToChar(inputs)));
                }
                ListView_DeleteAllItems(hListView);
                RenderData(hListView, NULL, NULL);
            }
            else {
                ListView_DeleteAllItems(hListView);
                RenderData(hListView, NULL, NULL);
            }
        }
        }
    }break;
    case WM_DESTROY: {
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

//普通字符转宽字符串
WCHAR* charToWCHAR(const char* str) {
    WCHAR *temp;
    temp = (WCHAR*)malloc(sizeof(WCHAR) * strlen(str));
    mbstowcs(temp, str, 25);
    return temp;
}


//渲染列表
void RenderData(HWND hListView,const char* filter,int type) {
    // 调用 CommonData 中的函数读取学生数据
    STU* temp = headptr;
    int i = 0;
    // 将学生数据插入列表视图
    while (temp != NULL) {
        if (type == 0) {//依照姓名筛选
            if (filter == NULL || !strcmp(temp->Name, filter)) {
                LVITEM item = { 0 };
                item.mask = LVIF_TEXT;
                item.iItem = i;
                WCHAR tempi[25] = { 0 };
                MultiByteToWideChar(CP_ACP, 0, temp->Name, -1, tempi, strlen(temp->Name));
                item.pszText = tempi;
                ListView_InsertItem(hListView, &item);
                ListView_SetItemText(hListView, i, 1, charToWCHAR(temp->Id));

                WCHAR num_str[26] = { 0 };
                swprintf(num_str, sizeof(num_str) / sizeof(WCHAR), L"%d", temp->numBorrowed);
                ListView_SetItemText(hListView, i, 2, num_str);
                WCHAR* type_str = NULL;
                switch (temp->s_type) {
                case BORROW: type_str = (WCHAR*)L"借阅"; break;
                case ORDER: type_str = (WCHAR*)L"预约"; break;
                case CONTINUEBORROW: type_str = (WCHAR*)L"续借"; break;
                default: type_str = (WCHAR*)L"未知";
                }

                ListView_SetItemText(hListView, i, 3, type_str);
                i++;
            }
        }
        else {//依照ID筛选
            if (filter == NULL || !strcmp(temp->Id, filter)) {
                LVITEM item = { 0 };
                item.mask = LVIF_TEXT;
                item.iItem = i;
                WCHAR tempi[25] = { 0 };
                MultiByteToWideChar(CP_ACP, 0, temp->Name, -1, tempi, strlen(temp->Name));
                item.pszText = tempi;
                ListView_InsertItem(hListView, &item);

                ListView_SetItemText(hListView, i, 1, charToWCHAR(temp->Id));

                WCHAR num_str[20];
                swprintf(num_str, sizeof(num_str) / sizeof(WCHAR), L"%d", temp->numBorrowed);
                ListView_SetItemText(hListView, i, 2, num_str);

                WCHAR* type_str = NULL;
                switch (temp->s_type) {
                case BORROW: type_str = (WCHAR*)L"借阅"; break;
                case ORDER: type_str = (WCHAR*)L"预约"; break;
                case CONTINUEBORROW: type_str = (WCHAR*)L"续借"; break;
                default: type_str = (WCHAR*)L"未知";
                }

                ListView_SetItemText(hListView, i, 3, type_str);
                i++;
            }
        }
            temp = temp->next;
    }
}
