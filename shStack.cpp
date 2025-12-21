#include "pch.h"
#include "shStack.h"
#include "shParser.h"

void shStack::init_stack()
{
	top = -1;
}

double shStack::push(double t)
{
	if (top >= MAX - 1)
	{
		CString error;
		error.Format(L"수식 스택이 오버플로우 되었습니다!!!");
		AfxMessageBox(error);

		exit(0);
	}

	stack[++top] = t;
	isStr[top] = FALSE;
	isChar[top] = FALSE;

	return t;
}

double shStack::pop()
{
	if (top < 0)
	{

		CString error;
		error.Format(L"수식 스택이 언더플로우 되었습니다!!!");
		AfxMessageBox(error);

		exit(0);
	}

	return stack[top--];
}

int shStack::get_stack_top()
{
	return (top < 0) ? -1 : stack[top];
}

int shStack::is_stack_empty()
{
	return (top < 0);
}

int shStack::is_operator(int k)
{
	return (k == '+' || k == '-' || k == '*' || k == '/');
}

double shStack::calc(double so, WCHAR ch)
{
	double s = so;

	push(s);

	if (ch=='+')
	{
		push(pop() + pop());		
	}

	else if (ch == '*')
	{
		push(pop() * pop());		
	}

	else if (ch == '-')
	{
		double a = pop();
		push(pop() - a);		
	}

	else if (ch == '/')
	{
		double a = pop();
		push(pop() / a);
	}

	return s;
}

CString shStack::pushStr(CString s)
{
	if (top >= MAX - 1)
	{
		CString error;
		error.Format(L"수식 스택이 오버플로우 되었습니다!!!");
		AfxMessageBox(error);

		exit(0);
	}

	strStack[++top] = s.GetString();
	isStr[top] = TRUE;
	isChar[top]=FALSE;
	
	return s;
}

CString shStack::popStr()
{
	if (top < 0)
	{

		CString error;
		error.Format(L"수식 스택이 언더플로우 되었습니다!!!");
		AfxMessageBox(error);

		exit(0);
	}
	
	return strStack[top--];
}

CString shStack::pushChar(CString s)
{
	if (top >= MAX - 1)
	{
		CString error;
		error.Format(L"수식 스택이 오버플로우 되었습니다!!!");
		AfxMessageBox(error);

		exit(0);
	}

	charStack[++top] = s.GetString();
	isStr[top] = FALSE;
	isChar[top] = TRUE;
	
	return charStack[top];
}

CString shStack::popChar()
{
	if (top < 0)
	{

		CString error;
		error.Format(L"수식 스택이 언더플로우 되었습니다!!!");
		AfxMessageBox(error);

		exit(0);
	}

	return charStack[top--];
}

