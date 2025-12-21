#include "pch.h"
#include "shSinsFunc.h"

int shSinsFunc::lookupFunc(WCHAR* s)
{
	int i = 0;

	while (1)
	{
		if (wcscmp(triName[i], s) == 0)
			return i;

		if (wcscmp(triName[i], L"\0") == 0)
			break;

		i++;
	}

	return -5;
}