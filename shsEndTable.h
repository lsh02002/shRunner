#pragma once

typedef struct _endData
{
	WCHAR name[100];
	long pc;

	_endData* next;
}EndData;

class shEndTable
{
public:
	EndData* head;
	EndData* tail;

	shEndTable()
	{
		head = new EndData;
		tail = new EndData;
		head->next = tail;
		tail->next = tail;
	}

	int findProcEndFromTable(WCHAR* name)
	{
		EndData* s = head;
		CString na = name;

		//na.Trim();

		while (s != tail)
		{
			if (wcsstr(s->name, na))
				return s->pc;

			s = s->next;
		}

		return -100;
	}

	void insertProcEndNumber(WCHAR* name, long pc)
	{
		EndData* s = new EndData;
		StrCpyW(s->name, name);
		s->pc = pc;

		EndData* p = head;

		s->next = p->next;
		p->next = s;
	}

	void empty()
	{
		EndData* s;
		EndData* t = head->next;
		
		while (t != tail)
		{
			s = t;
			t = t->next;

			delete s;
		}

		head->next = tail;
	}
};

