#pragma once
enum B_type {
	BORROW,
	ORDER,
	CONTINUEBORROW
};
typedef struct Students {
	char* Name;
	char* Id;
	int numBorrowed;
	B_type s_type;
	struct Students* next;
}STU;



void NodeInit(char* name, char* id, int num,int type);
void AddNewNode_after(char* name, char* id, int num, int type);
void DeleteNode(int i);
int NodeLength();
int find_name(char* name);
int find_id(char* id);
int find_num(int num);
void ChangeNode(char* name, char* id, int num, int type, int i);
void getStuData(HWND hwnd);
void saveData();
//–¥»Î
int WriteIn(STU* stu);
STU setSTU(char* name, char* id, int num, int type);

typedef struct Administrator {
	char* userID;
	char* userPASS;
}AD;

void FreeNodes();



