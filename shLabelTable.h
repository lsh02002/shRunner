#pragma once

typedef struct _labeltable
{
	long pc;
}LabelTable;

class shLabelTable
{
public:
	LabelTable la[2000];	
	
	int findPcFromTable(long label)
	{
		return la[label].pc;
	}

	void insertLabelNumer(long label, long pc)
	{
		la[label].pc = pc;
	}

	void empty()
	{
		for (long i = 0; i < 2000; i++)
		{
			la[i].pc = -1;
		}
	}
};

