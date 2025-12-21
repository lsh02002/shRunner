#pragma once
typedef struct _callData
{
	WCHAR name[100];
	long pc;

	_callData* next;
}CallData;

class shProcTable
{
public:
	CallData* head;
	CallData* tail;
	
	shProcTable()
	{
		head = new CallData;
		tail = new CallData;
		head->next = tail;
		tail->next = tail;
	}

	int findProcFromTable(WCHAR* name)
	{
		CallData* s = head->next;
		CString na = name;
		
		na.Trim();

		while (s != tail)
		{
			if (wcsstr(s->name, na))
				return s->pc;

			s = s->next;
		}

		return -100;
	}

	void insertProcNumer(WCHAR* name, long pc)
	{
		CallData* s = new CallData;

		StrCpyW(s->name, name);
		s->pc = pc;

		CallData* p = head;

		s->next = p->next;
		p->next = s;
	}

	void empty()
	{
		CallData* s = NULL;;
		CallData* t = head->next;

		while (t != tail)
		{
			s = t;
			t = t->next;

			delete s;
		}

		head->next = tail;
		tail->next = tail;
	}
};

