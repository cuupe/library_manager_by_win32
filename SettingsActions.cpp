#define _CRT_SECURE_NO_WARNINGS
#include "SettingData.h"
#include "Userup.h"
#include "CommonData.h"

extern AD* adm;
extern int adm_count;
extern int whichUser;

// 保存更新后的用户数据到文件
BOOL saveUserListToFile() {
    FILE* file = _wfopen(L"UserData.txt", L"w");
    if (file == NULL) {
        fwprintf(stderr, _T("无法打开文件保存数据: %s\n"), L"UserData_error_log.txt");
        return FALSE;
    }

    for (int i = 0; i < adm_count; i++) {
        fprintf(file, "%s\t%s\n", adm[i].userID, adm[i].userPASS);
    }
    fclose(file);
    return TRUE;
}

// 更新节点的UID
int updateNodeUID(HWND hwnd, const char* newUID) {
    if (strlen(newUID) >= 25) {
        MessageBoxW(hwnd, L"密码过长！", L"错误！", MB_OK);
        return 0; // 更新失败
    }
    else {
        if (checkIfExist(hwnd, newUID)) {
            strcpy(adm[whichUser].userID, newUID);
            MessageBoxW(hwnd, L"修改成功！", L"恭喜", MB_OK);
        }
    }
}

// 更新节点的密码
int updateNodePassword(HWND hwnd, const char* newPassword) {

    // 检查新密码长度是否合法
    if (strlen(newPassword) >= 25) {
        MessageBoxW(hwnd, L"密码过长！", L"错误！", MB_OK);
        return 0; // 更新失败
    }

    // 更新密码
    else {
        strcpy(adm[whichUser].userPASS, newPassword);
        MessageBoxW(hwnd, L"修改成功！", L"恭喜", MB_OK);
    }

    return 1; // 更新成功
}

int deleteNodeByUID(HWND hwnd) {
    FILE* file = _wfopen(L"UserData.txt", L"w");
    if (file == NULL) {
        MessageBoxW(hwnd, L"打开文件失败，注销失败", L"错误！", MB_OK);
        return 0;
    }
    else {
        for (int i = 0; i < adm_count; i++) {
            if (i != whichUser) {
                fprintf(file, "%s\t%s\n", adm[i].userID, adm[i].userPASS);
            }
            
        }
    }
    fclose(file);
    return 1;
}