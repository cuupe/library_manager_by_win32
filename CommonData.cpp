#define _CRT_SECURE_NO_WARNINGS
#include <Windows.h>
#include "CommonData.h"
#include "Userup.h"
#include <stdio.h>
#include <malloc.h>
#include <string.h>
#include "framework.h"
STU* headptr = NULL;
STU* st = NULL;

#ifdef _DEBUG
#define traverseNode_DEBUG STU* first = headptr;       \
while (first != NULL) {                                \
	printf("%s\n", first->Name);                       \
	first = first->next;                               \
}                                                      \

#endif

void NodeInit(char* name, char* id, int num,int type) {
	//简单分配内存并初始化数据
	st = (STU*)malloc(sizeof(STU));
	st->Name = (char*)malloc(strlen(name) + 1);
	st->Id = (char*)malloc(strlen(id) + 1);
	strcpy(st->Name, name);
	strcpy(st->Id, id);
	st->numBorrowed = num;
	st->s_type = (B_type)type;
	st->next = NULL;
	//头指针指向第一个节点
	headptr = st;
}

void AddNewNode_after(char* name, char* id, int num,int type) {
	STU* newNode = (STU*)malloc(sizeof(STU));
	newNode->Name = (char*)malloc(strlen(name) + 1);
	newNode->Id = (char*)malloc(strlen(id) + 1);
	strcpy(newNode->Name, name);
	strcpy(newNode->Id , id);
	newNode->numBorrowed = num;
	newNode->s_type = (B_type)type;
	newNode->next = NULL;
	st->next = newNode;
	st = newNode;
}
//必须通过查找函数使用
void ChangeNode(char* name, char* id, int num, int type, int i) {
	if (i != -1) {
		STU* temp = headptr;
		while (i--) {
			temp = temp->next;
		}
		strcpy(temp->Name, name);
		strcpy(temp->Id, id);
		temp->numBorrowed = num;
		temp->s_type = (B_type)type;
	}
}

//从零为索引起始点，依次遍历到需要删除的对象，与下面的函数搭配使用
void DeleteNode(int i) {
	STU* temp = headptr;
	if (i > 0) {
		while (i-- > 1) {
			temp = temp->next;
		}
		temp->next = temp->next->next;
	}
	else {
		if (i == -1) {
			return;
		}
		else {
			headptr = temp->next;
			temp = NULL;
		}
	}
	saveData();
}

int NodeLength() {
	int i = 0;
	STU* start = headptr;
	while (start != NULL) {
		start = start->next;
		i++;
	}
	return i;
}
//通过姓名查找
int find_name(char* name) {
	STU* temp = headptr;
	int index = 0;
	while (temp != NULL) {
		if (!strcmp(temp->Name, name)) {
			return index;
		}
		temp = temp->next;
		index++;
	}
	return -1;
}
//通过学号查找
int find_id(char* id) {
	STU* temp = headptr;
	int index = 0;
	while (temp != NULL) {
		if (!strcmp(temp->Id, id)) {
			return index;
		}
		temp = temp->next;
		index++;
	}
	return -1;
}
//通过学号查找
int find_num(int num) {
	STU* temp = headptr;
	int index = 0;
	while (temp != NULL) {
		if (temp->numBorrowed == num) {
			return index;
		}
		temp = temp->next;
		index++;
	}
	return -1;
}
//进入界面时加载数据
void getStuData(HWND hwnd) {
	FILE* fp = NULL;
	errno_t err = _wfopen_s(&fp, L"Stu.dat", L"r");
	if (err) {
		MessageBoxW(hwnd, L"发生错误：无法读取本地数据\n文件为目录下的Stu.dat", L"错误！", MB_OK);
		if (fp) {
			fclose(fp);
		}
	}
	else {
		int isFirstOne = 1;
		char name[25];
		char id[25];
		int num;
		int type;
		while (fscanf(fp, "%s %s %d %d", name, id, &num, &type) != EOF) {
			if (isFirstOne) {
				NodeInit(name, id, num, type);
				isFirstOne = 0;
			}
			else {
				AddNewNode_after(name, id, num, type);
			}
		}
	}
	if (fp) {
		fclose(fp);
	}
}

void saveData() {
		FILE* fp;
		fp = fopen("Stu.dat", "w");
		if (fp == NULL) {
			perror("file open failed:");
			return;
		}
		else {
			STU* temp = headptr;
			while (temp != NULL) {
				fprintf(fp, "%s\t%s\t%d\t%d\n", temp->Name, temp->Id, temp->numBorrowed, temp->s_type);
				temp = temp->next;
			}
		}
		fclose(fp);
}

int WriteIn(STU* stu) {
	FILE* fp;
	fp = fopen("Stu.dat", "a+");
	if (fp == NULL) {
		perror("file open failed:");
		return 0;
	}
	else {
		fprintf(fp, "%s\t%s\t%d\t%d\n", stu->Name, stu->Id, stu->numBorrowed, stu->s_type);
	}
	fclose(fp);
	return 1;
}

STU setSTU(char* name, char* id, int num, int type) {
	STU temp;
	temp.Name = (char*)malloc(strlen(name) + 1);
	temp.Id = (char*)malloc(strlen(id) + 1);
	strcpy(temp.Name, name);
	strcpy(temp.Id, id);
	temp.numBorrowed = num;
	temp.s_type = (B_type)type;
	return temp;
}

//退出时释放节点
void FreeNodes() {
	STU* temp = NULL;
	while (temp != NULL) {
		temp = headptr;
		headptr = headptr->next;
		free(temp);
	}
}

