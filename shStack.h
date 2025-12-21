#pragma once
#define MAX 1000
//#include "shsLetConstVarTable.h"

class shStack
{
public:

	int top;
	double stack[MAX];
	CString strStack[MAX];
	CString charStack[MAX];

	BOOL isStr[MAX];
	BOOL isChar[MAX];

	void init_stack();
	double pop();
	double push(double t);

	CString popStr();
	CString pushStr(CString s);

	CString popChar();
	CString pushChar(CString s);

	int get_stack_top();
	int is_stack_empty();
	int is_operator(int k);
	double calc(double so, WCHAR ch);
};