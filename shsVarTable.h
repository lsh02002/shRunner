#pragma once

typedef struct _varCont
{
	int no;
	WCHAR name[100];
	double number;
	WCHAR className[100];

	BOOL isStringVar;

	WCHAR string[255];

	_varCont* classBody;

	_varCont* next;
}VarCont;

class shsVarTable
{
public:
	VarCont* head;
	VarCont* tail;

	shsVarTable* next;

public:
	void insertVar(VarCont* va);
	shsVarTable();
	VarCont* findVar(WCHAR* na);
	void emptyTable();
};
