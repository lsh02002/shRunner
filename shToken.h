#pragma once
#include "shStack.h"
#include "shsVarTable.h"
#include "shLabelTable.h"
#include "shProcTable.h"
#include "shsEndTable.h"
#include "shSinsFunc.h"
#include <math.h>

enum relOpType { LT, GT, LE, GE, EQ, NE };
enum FuncOp { Print=2000, Input, Tri_func, Pop, Para_Start, Para_End, Scanf };
enum keyword { Var=3000, Variable, Number, Proc, EndAll, Struct, StructEnd, New, Goto, If, Break, Return, Relop, Call, Const, Let, WCHAR_string, Char_literal, EndP, Sizeof_literal };
enum OpProp { Nill = 4000, Func_Start, Func_End, Goto_Label, Return_Label, Label, Print_Func, Input_Func, Func_Return, Func_Call, Program_End, Iter_Local_Start, Iter_Local_End, Local_Start, Local_End, Logical_Or, Logical_And, Struct_Start, Struct_End, Unicode_Mark, PlusPlus, MinusMinus };

typedef struct _memory
{
	CString code;
}Memory;

class shToken
{
public:
	WCHAR relOpName[9][5] = { L"<", L">", L"<=", L">=", L"==", L"!=", NULL };
	shSinsFunc sfunc;

	CString sour;	
		
	WCHAR curToken[2000];
	int curPos;

	int lookahead;

	WCHAR _getChar();
	int getToken();
	shToken();

	void putBack();
	void putToBack();
	relOpType lookUpRelOp(WCHAR* s);
			
	void init();
		
	WCHAR isDelim(WCHAR c);


};
