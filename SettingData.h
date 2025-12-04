#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <tchar.h>
#include <wchar.h>
#include <string.h>
#include "Settings.h"
#include "framework.h"

int updateNodeUID(HWND hwnd, const char* newUID);
int updateNodePassword(HWND hwnd, const char* newPassword);
BOOL saveUserListToFile();
int deleteNodeByUID(HWND hwnd);