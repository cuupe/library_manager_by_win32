#define _CRT_SECURE_NO_WARNINGS
#include "Userup.h"
#include "CommonData.h"
#include <io.h>
#include <fcntl.h>
AD* adm = NULL;
//统计用户数
int adm_count = 0;
int whichUser = -1;

char* TCHARToChar(const TCHAR* tcharStr) {
	int len = WideCharToMultiByte(CP_ACP, 0, tcharStr, -1, NULL, 0, NULL, NULL);
	char* charStr = (char*)malloc(len * sizeof(char));
	if (charStr) {
		WideCharToMultiByte(CP_ACP, 0, tcharStr, -1, charStr, len, NULL, NULL);
	}
	return charStr;
}
//读取成功的行数（已有的用户数）
int numOfAdms(FILE* fp) {
	int rowLength = 0;
	char line[1024];
	while (fgets(line, sizeof(line), fp) != NULL) {
		rowLength++;
	}
	rewind(fp);
	return rowLength;
}

//检查是否存在用户
int checkIfExist(HWND hwnd,const char* const uid) {
	for (int i = 0; i < adm_count; i++) {
		if (!strcmp(adm[i].userID, uid)) {
			MessageBoxW(hwnd, L"发生错误：已有该用户", L"错误！", MB_OK);
			return 0;
		}
	}
	return 1;
}
//读取用户信息
void GetUsers(HWND hwnd) {
	FILE* fp = NULL;
	errno_t err = _wfopen_s(&fp, L"UserData.txt", L"r");
	if (err) {
		MessageBoxW(hwnd, L"发生错误：无法读取本地用户信息\n文件为目录下的UserData.txt", L"错误！", MB_OK);
	}
	else {
		adm = (AD*)malloc(sizeof(AD) * numOfAdms(fp) * 2);
		char uid[26];
		char psd[26];

		while (fscanf(fp, "%s %s", uid, psd) != EOF) {
			// 为每个结构体成员分配内存
			adm[adm_count].userID = (char*)malloc(strlen(uid) + 1);
			adm[adm_count].userPASS = (char*)malloc(strlen(psd) + 1);
			// 输出读取到的数据
			if (uid != NULL && psd != NULL) {
				strcpy(adm[adm_count].userID, uid);
				strcpy(adm[adm_count++].userPASS , psd);
			}
			else {
				MessageBoxW(hwnd, L"发生错误：无法读取本地用户信息\n发生错误！", L"错误！", MB_OK);
				break;
			}
		}
	}
	if (fp) {
		fclose(fp);
	}
}
//注册功能
void Register(HWND hwnd,const char* const uid,const char* const psd) {
	FILE* fp = NULL;
	errno_t err = fopen_s(&fp, "UserData.txt", "a+");
	if (err) {
		MessageBoxW(hwnd, L"发生错误：无法读取本地用户信息\n文件为目录下的UserData.txt\n请重试", L"错误！", MB_OK);
	}
	else {
		if (uid != NULL && psd != NULL) {
			if (checkIfExist(hwnd, uid)) {
				if (adm != NULL) {
					adm[adm_count].userID = (char*)malloc(strlen(uid) + 1);
					adm[adm_count].userPASS = (char*)malloc(strlen(psd) + 1);
					strcpy(adm[adm_count].userID, uid);
					strcpy(adm[adm_count++].userPASS, psd);
				}
				else {
					adm = (AD*)malloc(sizeof(AD) * 10);
					adm[adm_count].userID = (char*)malloc(strlen(uid) + 1);
					adm[adm_count].userPASS = (char*)malloc(strlen(psd) + 1);
					strcpy(adm[adm_count].userID, uid);
					strcpy(adm[adm_count++].userPASS, psd);
				}
				char* final = (char*)malloc(sizeof(char)*52);
				sprintf(final, "%s\t%s\n", uid, psd);
				if (final != NULL && fputs(final, fp) != EOF) {
					MessageBoxW(hwnd, L"注册成功！", L"恭喜", MB_OK);
					free(final);
					fclose(fp);
				}
				else {
					MessageBoxW(hwnd, L"发生错误：注册失败！", L"错误！", MB_OK);
				}

			}
		}
		else {
			MessageBoxW(hwnd, L"发生错误：注册失败！", L"错误！", MB_OK);
		}
	}
	if (fp) {
		fclose(fp);
	}
}

int Login(HWND hwnd,const char* const uid,const char* const psd) {
	for (int i = 0; i < adm_count; i++) {
		if (!strcmp(adm[i].userID, uid)) {
			if (!strcmp(adm[i].userPASS, psd)) {
				whichUser = i;
				return 1;
			}
		}
	}
	MessageBoxW(hwnd, L"无此用户数据或信息错误！", L"登陆失败", MB_OK);
	return 0;
}

void FreeAD() {
	free(adm);
}