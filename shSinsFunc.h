#pragma once

const double PI = 3.1415926;

class shSinsFunc
{
public:
	WCHAR triName[20][20] = { L"sin", L"cos", L"tan", L"asin", L"acos", L"atan", L"sinh", L"cosh", L"tanh", L"ceil", L"abs", L"floor", L"log", L"log10", L"sqrt", NULL };
	double (*triFunc[20])(double) = { sin, cos, tan, asin, acos, atan, sinh, cosh, tanh, ceil, fabs, floor, log, log10, sqrt, NULL };

	int lookupFunc(WCHAR* s);
};

