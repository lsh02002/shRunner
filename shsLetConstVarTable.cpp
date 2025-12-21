#include "pch.h"
#include "shsLetConstVarTable.h"

shsLetConstVarTable::shsLetConstVarTable()
{
	//head = new LetConstVarCont;
	//tail = new LetConstVarCont;
	//head->next = tail;
	//tail->next = tail;	

	StrCpyW(currFuncName, L"");
	PC = 0;
	prevPC = 0;
	
	result = 0;	
}

shsLetConstVarTable::~shsLetConstVarTable()
{
	deleteVars();
}

void shsLetConstVarTable::insertVar(LetConstVarCont* va, int dept)
{
	hashTable.hashAdd(va->name, va);
	va->dept = dept;
	
	WCHAR* temp = va->name + wcslen(va->name) - 1;

	if (StrCmpW(temp, L"i") == 0)
		va->vsize = 4;

	else if (StrCmpW(temp, L"c") == 0)
		va->vsize = 2;

	else if (StrCmpW(temp, L"W") == 0)
		va->vsize = 4;

	else if (StrCmpW(temp, L"d") == 0)
		va->vsize = 8;

	else if (StrCmpW(temp, L"l") == 0)
		va->vsize = 4;

	va->isAddrModeVar = FALSE;
	//va->isClassDeclParen = FALSE;
	va->szBuffPos = 0;

	va->szBuff = new BYTE[va->szBuffsize];
	memset(va->szBuff, 0, sizeof(BYTE) * va->szBuffsize);
}

LetConstVarCont* shsLetConstVarTable::findVar(WCHAR* data)
{
	if (!this)
		return NULL;

	return hashTable.hashFind(data);
}

void shsLetConstVarTable::deleteVars()
{

}
