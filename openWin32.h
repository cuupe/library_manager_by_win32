#pragma once
#include "resource.h"
#include "framework.h"
#include "Userup.h"
#define MAX_LOADSTRING 100

ATOM MyRegisterClass(HINSTANCE hInstance);

BOOL InitInstance(HINSTANCE hInstance, int nCmdShow);

void CenterWindow(HWND hWnd);

VOID Init(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

//窗口
INT_PTR CALLBACK toLogin(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);
INT_PTR CALLBACK toRegister(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);

