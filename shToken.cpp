#include "pch.h"
#include "shToken.h"

shToken::shToken()
{
	init();
}

void shToken::init()
{

}

WCHAR shToken::_getChar()
{
	return sour.GetAt(curPos++);
}

int shToken::getToken()
{
	WCHAR c = _getChar();

	StrCpyW(curToken, L"");
	int pos = 0;

	while (c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == '\r\n')
	{
		if (c == '\n' || c == '\r\n')
			;// line++;

		c = _getChar();
	}

	if (c == 0xfeff)
		return Unicode_Mark;

	if (c == '.')
	{
		curToken[pos++] = c;
		curToken[pos] = NULL;

		return '.';
	}

	if (StrChrW(L"+", c))
	{
		curToken[pos++] = c;
		curToken[pos] = NULL;

		c = _getChar();

		if (c == '+')
		{
			curToken[pos++] = c;
			curToken[pos] = NULL;
		}

		else
			putToBack();

		if (wcscmp(curToken, L"+") == 0)
			return '+';

		else
			return PlusPlus;
	}

	if (StrChrW(L"-", c))
	{
		curToken[pos++] = c;
		curToken[pos] = NULL;

		c = _getChar();

		if (c == '-')
		{
			curToken[pos++] = c;
			curToken[pos] = NULL;
		}

		else
			putToBack();

		if (wcscmp(curToken, L"-") == 0)
			return '-';

		else
			return MinusMinus;
	}

	if (StrChrW(L"&", c))
	{
		curToken[pos++] = c;
		curToken[pos] = NULL;

		c = _getChar();

		if (c == '&')
		{
			curToken[pos++] = c;
			curToken[pos] = NULL;
		}

		else
			putToBack();

		if (wcscmp(curToken, L"&") == 0)
			return '&';

		else
			return Logical_And;
	}

	if (StrChrW(L"|", c))
	{
		curToken[pos++] = c;
		curToken[pos] = NULL;

		c = _getChar();

		if (c == '|')
		{
			curToken[pos++] = c;
			curToken[pos] = NULL;
		}

		else
			putToBack();

		if (wcscmp(curToken, L"|") == 0)
			return '|';

		else
			return Logical_Or;
	}
	
	if (StrChrW(L"<", c))
	{
		curToken[pos++] = c;
		curToken[pos] = NULL;

		c = _getChar();

		if (c == '#')
		{
			curToken[pos++] = c;
			curToken[pos] = NULL;
		}

		else if (c == '%')
		{
			curToken[pos++] = c;
			curToken[pos] = NULL;
		}

		else
			putToBack();

		if (StrCmpW(curToken, L"<#") == 0)
			return Para_Start;

		if (StrCmpW(curToken, L"<%") == 0)
			return Local_Start;
		
		else if (StrCmpW(curToken, L"<") == 0)
		{			
			//curToken[pos++] = c;
			//curToken[pos] = NULL;
			
			c = _getChar();
			
			if (c == '=')
			{
				curToken[pos++] = c;
				curToken[pos] = NULL;
			}

			else
				putToBack();
			
			return Relop;
		}
	}

	if (c == '\'')
	{
		c = _getChar();

		curToken[pos++] = c;
		curToken[pos] = NULL;

		c = _getChar();

		if (c == '\'')
			return Char_literal;
	}

	if (StrChrW(L"#", c))
	{
		curToken[pos++] = c;
		curToken[pos] = NULL;

		c = _getChar();

		if (c == '>')
		{
			curToken[pos++] = c;
			curToken[pos] = NULL;
		}

		else
			putToBack();

		if (wcscmp(curToken, L"#") == 0)
			return '#';

		else
			return Para_End;
	}

	if (StrChrW(L"%", c))
	{
		curToken[pos++] = c;
		curToken[pos] = NULL;

		c = _getChar();

		if (c == '>')
		{
			curToken[pos++] = c;
			curToken[pos] = NULL;
		}

		else
			putToBack();

		if (wcscmp(curToken, L"%") == 0)
			return '%';

		else
			return Local_End;
	}

	if (StrChrW(L"!<>=", c))
	{
		curToken[pos++] = c;
		curToken[pos] = NULL;

		c = _getChar();

		if (c == '=')
		{
			curToken[pos++] = c;
			curToken[pos] = NULL;
		}

		else
			putToBack();

		if (wcscmp(curToken, L"=") == 0)
			return '=';

		else
			return Relop;
	}

	if (c == 'L')
	{
		curToken[pos++] = c;
		curToken[pos] = NULL;

		c = _getChar();

		if (!(curToken[0] == 'L' && c == '"'))
		{
			putToBack();
		}

		else
		{
			while (1)
			{
				if (c == '"')
				{
					curToken[pos++] = c;
					curToken[pos] = NULL;

					return WCHAR_string;
				}

				curToken[pos++] = c;
				curToken[pos] = NULL;

				c = _getChar();
			}
		}
	}

	if (iswalpha(c) || c == '_')
	{
		curToken[pos++] = c;
		curToken[pos] = NULL;

		c = _getChar();

		while (1)
		{
			if (!iswalnum(c) && c != '_' &&  c!='@')
			{
				putToBack();

				int si = sfunc.lookupFunc(curToken);
				if (si != -5)
					return Tri_func;
				
				if (wcscmp(curToken, L"var") == 0)
					return Var;

				else if (wcscmp(curToken, L"PROC") == 0)
					return Proc;

				else if (wcscmp(curToken, L"ENDALL") == 0)
					return EndAll;

				else if (wcscmp(curToken, L"ENDP") == 0)
					return EndP;

				else if (wcscmp(curToken, L"STRUCT") == 0)
					return Struct;

				else if (wcscmp(curToken, L"ENDS") == 0)
					return StructEnd;

				else if (wcscmp(curToken, L"goto") == 0)
					return Goto;

				else if (wcscmp(curToken, L"if") == 0)
					return If;

				else if (wcscmp(curToken, L"break") == 0)
					return Break;

				else if (wcscmp(curToken, L"ret") == 0)
					return Return;

				else if (wcscmp(curToken, L"call") == 0)
					return Call;

				else if (wcscmp(curToken, L"const") == 0)
					return Const;

				else if (wcscmp(curToken, L"let") == 0)
					return Let;

				else if (wcscmp(curToken, L"printf") == 0)
					return Print;

				else if (wcscmp(curToken, L"input") == 0)
					return Input;

				else if (wcscmp(curToken, L"scanf") == 0)
					return Scanf;

				else if (wcscmp(curToken, L"pop") == 0)
					return Pop;

				else if (wcscmp(curToken, L"sizeof") == 0)
					return Sizeof_literal;

				return Variable;
			}

			curToken[pos++] = c;
			curToken[pos] = NULL;

			c = _getChar();
		}
	}

	if (iswdigit(c) || c == '.')
	{
		curToken[pos++] = c;
		curToken[pos] = NULL;

		c = _getChar();

		while (1)
		{

			if (!iswdigit(c) && c != '.')
			{
				putToBack();

				return Number;
			}

			curToken[pos++] = c;
			curToken[pos] = NULL;

			c = _getChar();
		}
	}

	if (c == '"')
	{
		curToken[pos++] = c;
		curToken[pos] = NULL;

		c = _getChar();

		while (1)
		{
			if (c == '"')
			{
				curToken[pos++] = c;
				curToken[pos] = NULL;

				return WCHAR_string;
			}

			curToken[pos++] = c;
			curToken[pos] = NULL;

			c = _getChar();
		}
	}
	
	curToken[pos++] = c;
	curToken[pos] = NULL;

	return c;
}

void shToken::putToBack()
{
	curPos--;
}

relOpType shToken::lookUpRelOp(WCHAR* s)
{
	int i = 0;

	while (relOpName[i])
	{
		if (StrCmpW(relOpName[i], s) == 0)
			return (relOpType)i;
		i++;
	}

	return (relOpType)-1;
}

WCHAR shToken::isDelim(WCHAR c)
{
	return (WCHAR)StrChrW(L".+-^/%=;(*),'""!<>&` @#$\\:?[/]{|}", c);
}

void shToken::putBack()
{
	WCHAR* t = curToken;

	while (*t++)
		curPos--;
}

