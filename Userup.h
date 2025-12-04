#pragma once
#include "framework.h"
//宽字符串转char*
char* TCHARToChar(const TCHAR* tcharStr);
int numOfAdms(FILE* fp);
int checkIfExist(HWND hwnd, const char* const uid);
void GetUsers(HWND hwnd);

//注册功能
void Register(HWND hwnd, const char* const uid, const char* const psd);
//登录功能
int Login(HWND hwnd,const char* const uid,const char* const psd);
//释放内存中的用户信息
void FreeAD();