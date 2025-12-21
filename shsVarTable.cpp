#include "pch.h"
#include "shsVarTable.h"

shsVarTable::shsVarTable()
{
	head = new VarCont;
	tail = new VarCont;
	head->next = tail;
	tail->next = tail;
}

void shsVarTable::insertVar(VarCont* va)
{
	VarCont* t = va;

	t->next = head->next;
	head->next = t;
}

VarCont* shsVarTable::findVar(WCHAR* na)
{
	VarCont* s = head->next;

	while (s != tail)
	{
		if (wcscmp(s->name, na) == 0)
			return s;

		s = s->next;
	}

	return NULL;
}

void shsVarTable::emptyTable()
{
	VarCont* s;
	VarCont* t;
	t = head->next;

	while (t != tail)
	{
		s = t;
		t = t->next;
		delete s;
	}

	head->next = tail;
}

