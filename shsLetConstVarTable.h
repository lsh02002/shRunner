#pragma once

#include "shToken.h"
#include "shHashTable.h"

class shsLetConstVarTable
{
public:

	shHashTable hashTable;
	//LetConstVarCont* head;
	//LetConstVarCont* tail;	

	shToken stok;
	double result;
/*
	int szStructBuffsize;
	BYTE* szStructBuff;
	int szStructBuffPos;
*/
	int PC;
	int prevPC;
	
	WCHAR currFuncName[255];

	shsLetConstVarTable* next;

public:
	void deleteVars();
	~shsLetConstVarTable();
	shsLetConstVarTable();
	void insertVar(LetConstVarCont* va, int dept);
	LetConstVarCont* findVar(WCHAR* data);
};
