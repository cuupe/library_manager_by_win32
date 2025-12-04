#pragma once
#include "framework.h"
#include <commctrl.h>
#include "Userup.h"
#include "CommonData.h"
#pragma comment(lib, "Comctl32.lib")

LRESULT CALLBACK BookBorrowInfoProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);
WCHAR* charToWCHAR(const char* str);
void RenderData(HWND hListView, const char* filter,int type);
