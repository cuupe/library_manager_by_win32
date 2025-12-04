#include "WindowsActions.h"
#include "framework.h"
extern HWND child_Main_Page;
extern HWND child_Affair_Console;
extern HWND child_Book_Borrow_Info;
extern HWND child_Settings_;


void WinProj(int item) {
    switch (item) {
    case MainPage: {
        ShowWindow(child_Main_Page, SW_SHOW);
        ShowWindow(child_Affair_Console, SW_HIDE);
        ShowWindow(child_Book_Borrow_Info, SW_HIDE);
        ShowWindow(child_Settings_, SW_HIDE);
    }break;
    case BookBorrowInfo: {
        ShowWindow(child_Main_Page, SW_HIDE);
        ShowWindow(child_Affair_Console, SW_HIDE);
        ShowWindow(child_Book_Borrow_Info, SW_SHOW);
        ShowWindow(child_Settings_, SW_HIDE);
    }break;
    case AffairConsole: {
        ShowWindow(child_Main_Page, SW_HIDE);
        ShowWindow(child_Affair_Console, SW_SHOW);
        ShowWindow(child_Book_Borrow_Info, SW_HIDE);
        ShowWindow(child_Settings_, SW_HIDE);
    }break;
    case Settings: {
        ShowWindow(child_Main_Page, SW_HIDE);
        ShowWindow(child_Affair_Console, SW_HIDE);
        ShowWindow(child_Book_Borrow_Info, SW_HIDE);
        ShowWindow(child_Settings_, SW_SHOW);
    }
    }
}