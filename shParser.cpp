#include "pch.h"
#include "shParser.h"
#include "shRunnerDlg.h"
#include "CInputDlg.h"
#include "resource.h"

double shParser::parse()
{
	double re = logicalOrExpr();
	return re;
}

double shParser::relop()
{
	double re = 0.0;
	double s = expr();
	
	if (tok->lookahead != Relop)
		return s;

	relOpType  relop2 = tok->lookUpRelOp(tok->curToken);

	match(Relop);

	double p = expr();

	if (relop2 == LT)
		re = s < p;
	else if (relop2 == GT)
		re = s > p;
	else if (relop2 == LE)
		re = s <= p;
	else if (relop2 == GE)
		re = s >= p;
	else if (relop2 == EQ)
		re = s == p;
	else if (relop2 == NE)
		re = s != p;

	return re;
}

double shParser::expr()
{
	double re = 0.0;
	int t;

	re += term();

	while (1)
	{
		switch (tok->lookahead)
		{
		case '+':

			t = tok->lookahead;
			match(tok->lookahead); re += term();
			continue;

		case '-':
			t = tok->lookahead;
			match(tok->lookahead); re -= term();
			continue;

		default:
			return re;
		}
	}
	return re;
}

double shParser::term()
{	
	double di = 0.0;
	int t;

	double re = power();

	while (1)
	{
		switch (tok->lookahead)
		{
		case '%':
			t = tok->lookahead;
			match(tok->lookahead); re = fmod(re, power());

			continue;

		case '*':
			t = tok->lookahead;
			match(tok->lookahead); re *= power();
		
			continue;

		case '/':
			t = tok->lookahead;
			match(tok->lookahead);

			di = power();

			if (di == 0.0)
			{
				CString error;
				error.Format(L"라인 %d : 에서 0 으로 나눗셈을 하면 안됩니다!!!", line);
				AfxMessageBox(error);

				exit(0);
			}
			
			re /= di;

			continue;

		default:
			return re;
		}
	}

	return re;
}

double shParser::power()
{
	double s = accessMember();
	double p;

	while (1)
	{
		switch (tok->lookahead)
		{
		case '^':			
			match(tok->lookahead);  p = accessMember();
			//s = pow(s, p);

			continue;

		default:
			return s;
		}
	}

	return s;
}

double shParser::factor()
{	
	double re = 0.0;

	switch (tok->lookahead)
	{
		////////////////////////////////////////////////////

	case WCHAR_string:
	{
		shsLetConstVarTable* tempLctable = findStackTableGlobal();

		if (tempLctable)
		{			
			LetConstVarCont* templc = new LetConstVarCont;
			wsprintfW(templc->name, L"tempstr%d", randWchar++);
			
			templc->vsize = 4;
			templc->szBuffsize = templc->ptr + wcslen(tok->curToken) * templc->vsize;

			if (!tempLctable->findVar(templc->name))
				tempLctable->insertVar(templc, 0);			

			WCharContentVarName = templc->name;
			

			//templc->ptr = templc->szBuffPos;

			wmemcpy((WCHAR*)templc->szBuff, tok->curToken, wcslen(tok->curToken));

			if (templc->szBuffsize < templc->szBuffPos)
			{
				CString error;
				error.Format(L"변수 할당 메모리가 %d BYTE 로 최대 치 %d BYTE 를 초과 하였습니다!!!", templc->szBuffPos, templc->szBuffsize);
				AfxMessageBox(error);

				exit(0);
			}			
		}

		match(WCHAR_string);
	}

	break;

	case Char_literal:
		re = (double)(char)tok->curToken[0];
		match(Char_literal);

		break;

	case Unicode_Mark:
		match(Unicode_Mark);
		re = parse();

		break;

	case '&':
		match('&');
		re = VariableFactor(tempNode, TRUE, FALSE);
		break;

	case '*':
		match('*');		
		re = VariableFactor(tempNode, FALSE, TRUE);
		break;

	case Pop:
		if (ppStack.is_stack_empty())
			return re;

		//ppStackPop.Empty();
		
		if (ppStack.isStr[ppStack.top])
		{
			ppStackPop = ppStack.popStr();
		}		

		else
		{
			re = ppStack.pop();
		}
		
		match(Pop);
		match('(');
		match(')');
		//isPop = TRUE;

		return re;

	case EndAll:
		match(EndAll);
		tempOp = Program_End;
		break;

	case Variable:
		re = VariableFactor(tempNode, FALSE, FALSE);
		break;

	case Let:
	case Const:

		LetConstFactor(isClassDeclParen);
		break;

	case Local_Start:		
		match(Local_Start);
		insertLCVarStackTable();

		dept++;

		StrCpyW(stackHead->next->currFuncName, L"local");
		break;
	
	case Local_End:
		match(Local_End);		
		
		//deleteLocalVars(dept);
		dept--;

		deleteRecentLCVarStackTable();
		break;

	case Para_Start:
	{
		//ppStack.init_stack();

		pushParameterFunc();
		
		if (tok->lookahead == Para_End)
			match(tok->lookahead);

		match(Call);

		if (tok->lookahead == Print)
		{
			match(Print);

			re = _printText();			
			return re;
		}

		if (tok->lookahead == Scanf)
		{
			match(Scanf);

			_scanf();
			return re;
		}

		if (tok->lookahead == Input)
		{
			match(Input);

			re = _input();
			return re;
		}

		if (tok->lookahead == Tri_func)
		{
			double re = 0.0;
			CString s = tok->curToken;

			match(Tri_func);
			re = _tri_func((LPWSTR)s.GetString());

			return re;
		}

		if (tok->lookahead == Sizeof_literal)
		{
			match(Sizeof_literal);
			re = getSizeOf();

			return re;
		}
		
		StrCpyW(targetProc, tok->curToken);
		match(Variable);
		
		//shToken* prevToken = tok;
		insertLCVarStackTable();

		StrCpyW(stackHead->next->currFuncName, targetProc);

		Run(targetProc, &stackHead->next->PC, &stackHead->next->prevPC);
		re = stackHead->next->result;
		
		deleteRecentLCVarStackTable();
		//tok = prevToken;

		return re;
	}

	case Call:
	{
		/*
		ppStack.init_stack();

		if (!ppStack.is_stack_empty())
		{
			CString error;
			error.Format(L"비 정상적인 스택에러!!!");
			AfxMessageBox(error);


			exit(0);
		}
		*/
		match(Call);

		StrCpyW(targetProc, tok->curToken);
				
		match(Variable);
		
		//shToken* prevToken = tok;
		insertLCVarStackTable();

		StrCpyW(stackHead->next->currFuncName, targetProc);

		Run(targetProc, &stackHead->next->PC, &stackHead->next->prevPC);
		re = stackHead->next->result;
		
		deleteRecentLCVarStackTable();		
		//tok = prevToken;
		return re;
	}

	case Return:
		re = ReturnFactor();
	break;

	case Break:
		match(Break);

		break;

	case If:
		IfFactor();
		break;

	case Goto:
		GotoFactor();
		break;

	case New:
		match(New);
		break;	

	case Var:
		VarFactor();
		break;

	case Number:
		re = NumberFactor();
		break;

	case '(':		
		match('('); re = parse(); match(')');		
		break;

	default:
		break;
	}

	return re;
}

double shParser::_input()
{

	if (ppStack.isStr[ppStack.top])
	{
		ppStackPop = ppStack.popStr();
	}

	else
	{
		double re = 0.0;
		re = ppStack.pop();
		ppStackPop.Format(L"%f", re);
	}

	WCHAR temp[100];
	double resul = 0.0;

	CInputDlg dlg;
	dlg.m_strQuery = ppStackPop;

	dlg.m_strQuery.Replace(L"\"", L"");

	if (dlg.DoModal() == IDOK)
	{
		StrCpyW(temp, dlg.m_strNumber.GetString());
		resul = wcstod(temp, NULL);
	}

	return resul;
}

double shParser::VarFactor()
{
	if (tok->lookahead == Var)
{
		match(Var);
		WCHAR vname[100];

		StrCpyW(vname, tok->curToken);
		match(Variable);

		VarCont* va = varTable.findVar(vname);
		LetConstVarCont* lc = findLetConstVarStack(FALSE, vname);
		
		////////////////////////////////////////////////////////
		
		if (va || lc)
		{
			CString error;
			error.Format(L"라인 %d : 에서 %s 는 중복된 변수입니다!!!", line, vname);
			AfxMessageBox(error);

			exit(0);
		}
		
		va = new VarCont;

		StrCpyW(va->name, vname);
		varTable.insertVar(va);

		if (tok->lookahead == '=')
		{			
			match(tok->lookahead);
			va->number = parse();
		}
	}
	return 0.0;
}

double shParser::NumberFactor()
{
	double re = 0.0;

	if (tok->lookahead == Number)
	{
		WCHAR* EndPtr = NULL;
		re = wcstod(tok->curToken, &EndPtr);
		match(Number);
	}

	return re;
}

double shParser::VariableFactor(Node<LetConstVarCont>* startNode, BOOL isAddrModeVar, BOOL isPointerModeVar)
{
	double re = 0.0;
	int count = 0;

	if (tok->lookahead == Variable)
	{
		WCHAR vname[100];
		StrCpyW(vname, tok->curToken);

		match(Variable);		

		if (tok->lookahead == ':')
		{
			tempOp = Label;

			StrCpyW(targetLabel, vname);
			match(':');

			return 0.0;
		}

		else if (tok->lookahead == Proc)
		{
			//StrCpyW(curFunc, vname);
			match(Proc);
			tempOp = Func_Start;

			return 0.0;
		}

		else if (tok->lookahead == EndP)
		{
			//StrCpyW(curFunc, vname);
			match(EndP);

			tempOp = Func_End;

			return 0.0;
		}

		else if (tok->lookahead == Struct)
		{
			//StrCpyW(curFunc, vname);
			match(Struct);

			startNode = structInfo.GetPN();

			/*
			if (exis)
			{
				CString error;
				error.Format(L"라인 %d : 에서 %s 는 중복된 구조체 변수입니다!!!", line, exis->name);
				AfxMessageBox(error);

				exit(0);
			}
			*/

			LetConstVarCont* lc2 = new LetConstVarCont;
			StrCpyW(lc2->name, vname);
			StrCpyW(lc2->type, L"struct");

			//primaryVarName = vname;

			endNode = structInfo.ParentInsertChild(*lc2);
					
			Node<LetConstVarCont>* sPn = structInfo.findStructInfo(startNode, lc2->name);
			structInfo.SetPN(sPn);
			
			isClassDeclParen = TRUE;
			tempOp = Struct_Start;

			return 0.0;
		}

		else if (tok->lookahead == StructEnd)
		{
			//StrCpyW(curFunc, vname);
			match(StructEnd);

			///////////////////////////////////////////////////////////			
			structInfo.SetPN(endNode);
			tempOp = Struct_End;

			return 0.0;
		}

		VarCont* va = varTable.findVar(vname);

		//shsLetConstVarTable* lctable = findLetConstVarStackTable(vname);
		LetConstVarCont* lc2 = findLetConstVarStack(FALSE, vname);		

		if (lc2 && tok->lookahead == '[')
		{
			count = (int)putDimCount();
			
			if (lc2->dimLimit < count || count < 0)
			{
				CString error;
				error.Format(L"라인 %d : 배열 변수인 %s 의 배열 범위가 %d로 범위 %d를 초과하였습니다!!!", line, vname, count, lc2->dimLimit);
				AfxMessageBox(error);

				exit(0);
			}
		}

		if (lc2)
		{
			lcReferTable = structInfo.findStructInfo(NULL, lc2->type);

			if (lcReferTable)
				grandParentPtr = count * structInfo.getStructSize(lc2);

			firstStructing = lc2->name;
			//CString temp;

			//temp.Format(L"@%d", count);
			//firstStructing.Insert(firstStructing.GetLength() - 2, temp);

			firstStructingVar = lc2->name;
			
			firstStructingIsAddrMode = isAddrModeVar;
			firstStructingStruct = lc2->type;
		}

		else
		{
/*			if (structInfo.findStructInfo(NULL, vname))
			{				
				lcReferTable = structInfo.findStructInfo(NULL, vname);				
				firstStructing = lcReferTable->GetData().name;

				CString temp;

				temp.Format(L"@%d", count);
				firstStructing.Insert(firstStructing.GetLength() - 2, temp);
				
				int lcReferVarPos = structInfo.getVarPosStruct(firstStructingStruct, vname);
				grandParentPtr += lcReferVarPos + count * lcReferTable->GetData().vsize;
				//grandParentPtr += lcReferTable->GetData().ptr + count * lcReferTable->GetData().vsize;
			}
*/
			if (structInfo.findStructInfo(lcReferTable, vname))
			{
				lcReferTable = structInfo.findStructInfo(lcReferTable, vname);
				firstStructing = lcReferTable->GetData().name;

				//CString temp;

				//temp.Format(L"@%d", count);
				//firstStructing.Insert(firstStructing.GetLength() - 2, temp);

				int lcReferVarPos = structInfo.getVarPosStruct(firstStructingStruct, vname);
				grandParentPtr += lcReferVarPos + count * lcReferTable->GetData().vsize;				
				
				//grandParentPtr += lcReferTable->GetData().ptr + count * lcReferTable->GetData().vsize;
			}
						
			else if (lcReferTable && structInfo.findStructInfo(NULL, lcReferTable->GetData().type))
			{		
				lcReferTable = structInfo.findStructInfo(NULL, lcReferTable->GetData().type);
				CString tempName = lcReferTable->GetData().name;
				//firstStructing += lcReferTable->GetData().type;
				lcReferTable = structInfo.findStructInfo(lcReferTable, vname);
				firstStructing = lcReferTable->GetData().name;
				
				//CString temp;

				//temp.Format(L"@%d", count);
				//firstStructing.Insert(firstStructing.GetLength() - 2, temp);

				int lcReferVarPos = structInfo.getVarPosStruct(tempName, vname);
				grandParentPtr += lcReferVarPos + count * lcReferTable->GetData().vsize;
				//grandParentPtr += lcReferTable->GetData().ptr + count * lcReferTable->GetData().vsize;
			}

			else
			{
				CString error;
				error.Format(L"라인 %d : 에서 %s 는 선언되지 않은 변수입니다!!!", line, vname);

				AfxMessageBox(error);

				exit(0);
			}
		}

		if (!va && !lc2 && !lcReferTable)
		{
			CString error;
			error.Format(L"라인 %d : 에서 %s 는 선언되지 않은 변수입니다!!!", line, vname);

			AfxMessageBox(error);

			exit(0);
		}
				
		if (tok->lookahead == '=')
		{
			if (!lc2 && lcReferTable)
			{
				//lctable = findLetConstVarStackTable((LPWSTR)firstStructingVar.GetString());
				//shsLetConstVarTable* lctable = findLetConstVarStackTable((LPWSTR)firstStructingVar.GetString());
				lc2 = findLetConstVarStack(FALSE, (LPWSTR)firstStructingVar.GetString());
				
				//int lcReferVarPos = structInfo.getVarPosStruct(firstStructingStruct, vname);
				//grandParentPtr += lcReferVarPos + count * lcReferTable->GetData().vsize;

				lc2->ptr = grandParentPtr;
				lc2->vsize = lcReferTable->GetData().vsize;
				
				//lctable->insertVar(lc2);
				//firstStructingVar.Empty();
			}

			match(tok->lookahead);

			if (tok->lookahead != WCHAR_string)
				WCharContentVarName = NULL;

			re = parse();

			if (lc2)
			{
				lc2->bStringVar = FALSE;

				//int prevPtr = lc2->ptr;

				////////////////////////////////////////////////////////////////////////

				WCHAR pointerTemp = NULL;
				WCHAR temp = NULL;

				pointerTemp = firstStructing.GetAt(firstStructing.GetLength() - 2);
				temp = firstStructing.GetAt(firstStructing.GetLength() - 1);
				
				if (!isPointerModeVar && pointerTemp == 'p')
				{
					//int result = (int)re;
					//memcpy(lctable->szBuff + lc2->ptr + count * lc2->vsize, &result, lc2->vsize);
					if (lc2 && WCharContentVarName != NULL)
						lc2->childName = WCharContentVarName;

					lc2->ptr = (int)re;

					return 0.0;
				}

				if (isPointerModeVar && pointerTemp == 'p')
				{
					int result;
					////////////////////////////////////////////////////////////////////////////
					memcpy(&result, lc2->szBuff + lc2->ptr + count * lc2->vsize, lc2->vsize);

					//shsLetConstVarTable* childLcTable = findLetConstVarStackTable((LPWSTR)lc2->childName.GetString());
					LetConstVarCont* childLc2 = findLetConstVarStack(FALSE, (LPWSTR)lc2->childName.GetString());

					if (childLc2)
					{
						//lctable = childLcTable;
						lc2 = childLc2;

						//count = lc2->dimPos;
						lc2->ptr = result;

						temp = (lc2->name + wcslen(lc2->name) - 1)[0];
					}
				}

				if (temp=='x')
				{
					int result2 = (int)re;
					memcpy(lc2->szBuff + lc2->ptr + count * lc2->vsize, &result2, lc2->vsize);
				}

				else if (temp == 'i')
				{					
					int result2 = (int)re;
					memcpy(lc2->szBuff + lc2->ptr + count * lc2->vsize, &result2, lc2->vsize);						
				}

				else if (temp == 'c')
				{
					char result2 = (char)re;
					memcpy(lc2->szBuff + lc2->ptr + count * lc2->vsize, &result2, lc2->vsize);
				}

				else if (temp == 'W')
				{
					WCHAR result2 = (WCHAR)re;
					memcpy(lc2->szBuff + lc2->ptr + count * lc2->vsize, &result2, lc2->vsize);
				}

				else if (temp == 'd')
				{
					memcpy(lc2->szBuff + lc2->ptr + count * lc2->vsize, &re, lc2->vsize);
				}

				else if (temp == 'l')
				{
					long result2 = (long)re;
					memcpy(lc2->szBuff + lc2->ptr + count * lc2->vsize, &result2, lc2->vsize);
				}
				//////////////////////////////////////////////////////////////////////////////
				//lc2->ptr = prevPtr;
			}
	
			if (va)
			{
				re = va->number = parse();
			}			
		}

		else
		{
			if (!lc2 && lcReferTable)
			{
				lc2 = findLetConstVarStack(FALSE, (LPWSTR)firstStructingVar.GetString());
				
				//int lcReferVarPos = structInfo.getVarPosStruct(firstStructingStruct, vname);
				//grandParentPtr += lcReferVarPos + count * lcReferTable->GetData().vsize;			

				lc2->ptr = grandParentPtr;
				lc2->vsize = lcReferTable->GetData().vsize;				

				if (lc2)
					isAddrModeVar = firstStructingIsAddrMode;
			}			

			if (va)
			{
				re = va->number;
			}

			else if (lc2)
			{
				WCHAR pointerTemp = NULL;
				WCHAR temp = NULL;

				pointerTemp = firstStructing.GetAt(firstStructing.GetLength() - 2);
				temp = firstStructing.GetAt(firstStructing.GetLength() - 1);

				if (!isAddrModeVar && !isPointerModeVar && temp=='i' && tok->lookahead == PlusPlus)
				{
					match(PlusPlus);

					int result;
					memcpy(&result, lc2->szBuff + lc2->ptr + count * lc2->vsize, lc2->vsize);
					result++;
					memcpy(lc2->szBuff + lc2->ptr + count * lc2->vsize, &result, lc2->vsize);
					re = (double)result;				
				}

				else if (!isAddrModeVar && !isPointerModeVar && temp == 'i' && tok->lookahead == MinusMinus)
				{
					match(MinusMinus);

					int result;
					memcpy(&result, lc2->szBuff + lc2->ptr + count * lc2->vsize, lc2->vsize);
					result--;
					memcpy(lc2->szBuff + lc2->ptr + count * lc2->vsize, &result, lc2->vsize);
					re = (double)result;
					
				}

				else if (tok->lookahead == PlusPlus || tok->lookahead == MinusMinus)
				{
					CString error;
					error.Format(L"라인 %d : 에서 %s 의 ++ 또는 -- 선언이 잘못 되었습니다!!!", line, vname);

					AfxMessageBox(error);
				}

				if (isAddrModeVar && pointerTemp != 'p')
				{
					int result = lc2->ptr;
					re = (double)result + count * lc2->vsize;
					lc2->dimPos = count;

					paraVar = lc2->name;
					//para.num = count;
					//firstStructingIsAddrMode = FALSE;
				}

				else if (isPointerModeVar && pointerTemp == 'p')
				{
					int result;
					///////////////////////////////////////////////////////////////////////////////
					//memcpy(&result, lctable->szBuff + lc2->ptr + count * lc2->vsize, lc2->vsize);						
					memcpy(&result, lc2->szBuff + lc2->ptr, lc2->vsize);
					//shsLetConstVarTable* childLcTable = findLetConstVarStackTable((LPWSTR)lc2->childName.GetString());
					LetConstVarCont* childLc2 = findLetConstVarStack(FALSE, (LPWSTR)lc2->childName.GetString());

					if (childLc2)
					{
						int second;
						memcpy(&second, childLc2->szBuff + result + count * childLc2->vsize, childLc2->vsize);
						re = (double)second;
					}
				}

				else if (!isAddrModeVar && !isPointerModeVar && pointerTemp == 'p')
				{
					/*int result;
					memcpy(&result, lctable->szBuff + lc2->ptr, lc2->vsize);

					shsLetConstVarTable* childLcTable = findLetConstVarStackTable((LPWSTR)lc2->childName.GetString());
					LetConstVarCont* childLc2 = childLcTable->findVar((LPWSTR)lc2->childName.GetString());

					if (childLc2 && childLc2->dimLimit > 0)
						re = result + count * childLc2->vsize;
					*/

					re = (double)lc2->ptr;
				}

				else if (temp == 'i')
				{
					int result;
					memcpy(&result, lc2->szBuff + lc2->ptr + count * lc2->vsize, lc2->vsize);
					re = (double)result;
				}

				else if (temp == 'c')
				{
					char result;
					memcpy(&result, lc2->szBuff + lc2->ptr + count * lc2->vsize, lc2->vsize);
					re = (double)result;
				}

				else if (temp == 'W')
				{
					WCHAR result;
					memcpy(&result, lc2->szBuff + lc2->ptr + count * lc2->vsize, lc2->vsize);
					re = (double)result;
				}

				else if (temp == 'd')
				{
					memcpy(&re, lc2->szBuff + lc2->ptr + count * lc2->vsize, lc2->vsize);
				}

				else if (temp == 'l')
				{
					long result;
					memcpy(&result, lc2->szBuff + lc2->ptr + count * lc2->vsize, lc2->vsize);
					re = (double)result;
				}
				return re;
			}
		}
	}	

	return re;
}

double shParser::GotoFactor()
{
	if (tok->lookahead == Goto)
	{
		match(Goto);
		
		StrCpyW(targetLabel, tok->curToken);
		match(Variable);

		tempOp = Goto_Label;
	}

	return 0.0;
}

double shParser::IfFactor()
{
	if (tok->lookahead == If)
	{
		match(If);

		double p = parse();

		if (p != 0.0)
		{
			match(Goto);
			
			StrCpyW(targetLabel, tok->curToken);
			match(Variable);

			tempOp = Goto_Label;
		}

		else if (p == 0.0)
		{
			match(Goto);

			tempOp = Nill;
			match(Variable);
		}
	}

	return 0.0;
}

double shParser::LetConstFactor(BOOL isClassDecl)
{
	double re;
	memset(&re, 0xFF, 2);
	
	if (tok->lookahead == Let || tok->lookahead == Const)
	{
		int c = tok->lookahead;
		//StrCpyW(tok->currType, tok->curToken);

		if (tok->lookahead == Let)
			match(Let);

		else if (tok->lookahead == Const)
			match(Const);

		WCHAR vname[100];

		StrCpyW(vname, tok->curToken);

		match(Variable);

		VarCont* va = varTable.findVar(vname);

		//shsLetConstVarTable* lctable = stackHead->next;
		LetConstVarCont* lc = findLetConstVarStack(FALSE, vname);

		LetConstVarCont* cv = NULL;//findClassDeclStack(vname);

		////////////////////////////////////////////////////////
		if (va || lc || cv)
		{
			CString error;
			error.Format(L"라인 %d : 에서 %s 는 중복된 var 변수입니다!!!", line, vname);
			AfxMessageBox(error);

			exit(0);
		}

		LetConstVarCont* lc2 = new LetConstVarCont;
		int count = 0;

		CString pvar = vname;

		if (pvar.Find('@') != -1)
		{
			pvar.Delete(0, pvar.Find('@') + 1);
			StrCpyW(lc2->type, pvar.GetString());
		}

		if (isClassDecl) {

			StrCpyW(lc2->name, vname);

			if (c == Const)
				lc2->bConstVar = TRUE;
			else if (c == Let)
				lc2->bConstVar = FALSE;

			WCHAR* temp = lc2->name + wcslen(lc2->name) - 1;

			if (StrCmpW(temp, L"i") == 0)
				lc2->vsize = 4;

			else if (StrCmpW(temp, L"c") == 0)
				lc2->vsize = 2;

			else if (StrCmpW(temp, L"W") == 0)
				lc2->vsize = 4;

			else if (StrCmpW(temp, L"d") == 0)
				lc2->vsize = 8;

			else if (StrCmpW(temp, L"l") == 0)
				lc2->vsize = 4;

			else if (StrCmpW(temp, L"x") == 0)
				lc2->vsize = structInfo.getStructSize(lc2);
			
			if (tok->lookahead == '[')
				count = (int)putDimCount();

			lc2->dimLimit = count;

			structInfo.ParentInsertChild(*lc2);

			return 0.0;
		}

		else if (!isClassDecl)
		{
			StrCpyW(lc2->name, vname);
			//StrCpyW(lc2->type, L"");

			if (c == Const)
				lc2->bConstVar = TRUE;
			else if (c == Let)
				lc2->bConstVar = FALSE;

			WCHAR* temp = lc2->name + wcslen(lc2->name) - 1;

			if (StrCmpW(temp, L"i") == 0)
				lc2->vsize = 4;

			else if (StrCmpW(temp, L"c") == 0)
				lc2->vsize = 2;

			else if (StrCmpW(temp, L"W") == 0)
				lc2->vsize = 4;

			else if (StrCmpW(temp, L"d") == 0)
				lc2->vsize = 8;

			else if (StrCmpW(temp, L"l") == 0)
				lc2->vsize = 4;

			else if (StrCmpW(temp, L"x") == 0)
				lc2->vsize = structInfo.getStructSize(lc2);
			
			if (tok->lookahead == '[')
				count = (int)putDimCount();

			lc2->dimLimit = count;

			//lc2->ptr = lc2->szBuffPos;	

			//lc2->szBuffPos = lc2->ptr + (count + 1) * lc2->vsize;						
			lc2->szBuffPos = (count + 1) * lc2->vsize;
			lc2->szBuffsize = (count + 1) * lc2->vsize;

			/*
						if (lc2->szBuffsize < lc2->szBuffPos)
						{
							CString error;
							error.Format(L"변수 할당 메모리가 %d BYTE 로 최대 치 %d BYTE 를 초과 하였습니다!!!", lc2->szBuffPos, lc2->szBuffsize);
							AfxMessageBox(error);

							exit(0);
						}
			*/

			putLCVarStack(lc2);
		}

		if (tok->lookahead == '=')
		{
			match(tok->lookahead);

			lc2->bStringVar = FALSE;

			if (tok->lookahead != WCHAR_string)
				WCharContentVarName = NULL;

			re = parse();

			if (lc2)
			{
				WCHAR* pointerTemp = lc2->name + wcslen(lc2->name) - 2;
				WCHAR* temp = lc2->name + wcslen(lc2->name) - 1;

				if (count == 0)
				{
					if (pointerTemp[0] == 'p')
					{
						if (!paraVar.IsEmpty())
						{
							lc2->childName = paraVar;
							//parameterVar.Empty();

							int second = (int)re;
							memcpy(lc2->szBuff + lc2->ptr + count * lc2->vsize, &second, lc2->vsize);

							//shsLetConstVarTable* popLcTable = findLetConstVarStackTable((LPWSTR)paraVar.GetString());
							LetConstVarCont* popLc2 = findLetConstVarStack(FALSE, (LPWSTR)paraVar.GetString());

							//if (popLcTable)
							lc2->dimLimit = popLc2->dimLimit;
						}
					}

					if (StrCmpW(temp, L"i") == 0)
					{
						int result = (int)re;
						memcpy(lc2->szBuff + lc2->ptr + count * lc2->vsize, &result, lc2->vsize);
					}

					else if (StrCmpW(temp, L"c") == 0)
					{
						char result = (char)re;
						memcpy(lc2->szBuff + lc2->ptr + count * lc2->vsize, &result, lc2->vsize);
					}

					else if (StrCmpW(temp, L"W") == 0)
					{
						if (pointerTemp[0] == 'p')
						{
							if (lc2 && WCharContentVarName != NULL)
								lc2->childName = WCharContentVarName;

							lc2->ptr = (int)re;
						}

						else
						{
							WCHAR result = (WCHAR)re;
							memcpy(lc2->szBuff + lc2->ptr + count * lc2->vsize, &result, lc2->vsize);
						}
					}

					else if (StrCmpW(temp, L"d") == 0)
					{
						double result = (double)re;
						memcpy(lc2->szBuff + lc2->ptr + count * lc2->vsize, &result, lc2->vsize);
					}

					else if (StrCmpW(temp, L"l") == 0)
					{
						long result = (long)re;
						memcpy(lc2->szBuff + lc2->ptr + count * lc2->vsize, &result, lc2->vsize);
					}
				}

				else if (count == -100)
				{
					//shsLetConstVarTable* lsTable = findLetConstVarStackTable((LPWSTR)ppStackPop.GetString());
					LetConstVarCont* ls5 = findLetConstVarStack(FALSE, (LPWSTR)ppStackPop.GetString());


					if (ls5)
					{
						lc2->dimLimit = ls5->dimLimit;
						//stackHead->next->szBuffPos += ((ls5->dimLimit + 1) * ls5->vsize);
						lc2->szBuffPos += ((ls5->dimLimit + 1) * ls5->vsize);
						memcpy(lc2->szBuff + lc2->ptr, ls5->szBuff + ls5->ptr, ls5->vsize * ls5->dimLimit);
					}
				}

				else
				{
					CString error;
					error.Format(L"라인 %d : 에서 배열 변수 %s 에는 단일 초기값을 입력할 수 없습니다!!!", line, vname);
					AfxMessageBox(error);

					exit(0);
				}
			}
		}

		else
		{
			lc2->bStringVar = FALSE;

			WCHAR* pointerTemp = lc2->name + wcslen(lc2->name) - 2;
			WCHAR* temp = lc2->name + wcslen(lc2->name) - 1;

			if (pointerTemp[0] == 'p')
			{
				int result = (int)re;
				memcpy(lc2->szBuff + lc2->ptr + count * lc2->vsize, &result, lc2->vsize);
			}

			else if (StrCmpW(temp, L"i") == 0)
			{
				int result = (int)re;
				memcpy(lc2->szBuff + lc2->ptr + count * lc2->vsize, &result, lc2->vsize);
			}

			else if (StrCmpW(temp, L"c") == 0)
			{
				char result = (char)re;
				memcpy(lc2->szBuff + lc2->ptr + count * lc2->vsize, &result, lc2->vsize);
			}

			else if (StrCmpW(temp, L"W") == 0)
			{
				WCHAR result = (WCHAR)re;
				memcpy(lc2->szBuff + lc2->ptr + count * lc2->vsize, &result, lc2->vsize);
			}

			else if (StrCmpW(temp, L"d") == 0)
			{
				double result = (double)re;
				memcpy(lc2->szBuff + lc2->ptr + count * lc2->vsize, &result, lc2->vsize);
			}

			else if (StrCmpW(temp, L"l") == 0)
			{
				long result = (long)re;
				memcpy(lc2->szBuff + lc2->ptr + count * lc2->vsize, &result, lc2->vsize);
			}
		}
	}

	return re;
}

double shParser::ReturnFactor()
{
	double re = 0.0;

	if (tok->lookahead == Return)
	{		
		match(Return);
				
		re = parse();

		shsLetConstVarTable* lctable = findReturnPointStackTable();
		if (lctable)
		{
			returnTableName = lctable->currFuncName;
			lctable->result = re;
		}

		tempOp = Func_Return;
	}	

	return re;
}

double shParser::_tri_func(WCHAR* s)
{
	double re = 0.0;

	if (!ppStack.isStr[ppStack.top])
	{
		re = ppStack.pop();
		ppStackPop.Format(L"%f", re);
	}

	else
	{
		ppStackPop = ppStack.popStr();
	}

	double resul = 0.0;
	int i = tok->sfunc.lookupFunc(s);

	resul = tok->sfunc.triFunc[i](re);
	return resul;
}

double shParser::_printText()
{	
	double re = 0.0;
	CString result;
	
	int i = 0;
	
	//ppStackPop.Empty();
	
	while(1)
	{
/*
		if (ppStack.isAddress[ppStack.top])
		{
			ppStackPop = ppStack.popAddressStr();			
		}
*/
		if (ppStack.is_stack_empty())
			break;

		if(ppStack.isStr[ppStack.top])
		{			
			ppStackPop = ppStack.popStr();
			
			if (i == 0)
				result = ppStackPop;

			else if (i != 0)
			{				
				replaceFirstOf(result, L"%s", ppStackPop.GetString());
			}
		}

		else if(ppStack.isChar[ppStack.top])
		{			
			ppStackPop = ppStack.popChar();

			if (i != 0)
				replaceFirstOf(result, L"%c", ppStackPop.GetString());
		}

		else
		{
			re = ppStack.pop();

			ppStackPop.Format(L"%f", re);

			if (i != 0)
				replaceFirstOf(result, L"%d", ppStackPop.GetString());
		}

		i++;
	}

	screen += result;
	pParent->Invalidate(FALSE);

	return result.GetLength();
}

////////////////////////////////////////////////////////
////////////////////////////////////////////////////////

shParser::shParser()
{
	dept = 0;

	wholeCont = new WCHAR[5000000];
	randWchar = 0;

	stackHead = new shsLetConstVarTable;
	stackTail = new shsLetConstVarTable;
	stackHead->next = stackTail;
	stackTail->next = stackTail;

	total = 0;
	line = 0;
	bScanf = FALSE;	
	isDimCountVar = FALSE;
	//isPop = FALSE;
	isClassDeclParen = FALSE;

	tempNode = NULL;

	numLocalFunc = 0;

	paraVar.Empty();
	//para.num = 0;
	
	ppStack.init_stack();
}

void shParser::LoadProgram()
{	
	//CString p = wholeCont;	
	WCHAR* s = wholeCont;

	WCHAR temp[255];
	StrCpyW(temp, L"");

	long pc = 0;
	long i = 0;

	while (1)
	{
		if (*s == '\n' || *s == '\0')
		{
			CString ab;
			ab = temp;
			
			detectLabelOr(pc, ab);
			StrCpyW(temp, L"");

			if (ab.Find(L"ENDALL")!=-1)
				break;

			i = 0;
			pc++;
		}

		temp[i++] = *s++;
		temp[i] = NULL;
	}

	total = pc + 1;
}

int shParser::detectLabelOr(long _pc, CString lineStr)
{
	CString temp = lineStr;

	if (temp.Find('_') != -1 && temp.Find(':') != -1)
	{
		long r = getLabelNumber((LPWSTR)(LPCWSTR)temp);
		ltable.insertLabelNumer(r, _pc);
		memory[_pc].code = temp;
	}

	else if (temp.Find(L"PROC") != -1)
	{
		CString name;
		name = extractProcName((LPWSTR)(LPCWSTR)temp);
		ptable.insertProcNumer((LPWSTR)(LPCWSTR)name, _pc);
		memory[_pc].code = temp;
	}

	else if (temp.Find(L"ENDP") != -1)
	{
		CString name;
		name = extractProcEndName((LPWSTR)(LPCWSTR)temp);
		etable.insertProcEndNumber((LPWSTR)(LPCWSTR)name, _pc);
		memory[_pc].code = temp;
	}

	else
		memory[_pc].code = temp;
	
	return 1;
}

double shParser::parsePart(int p)
{	
	tok->sour = memory[p].code;
	tok->curPos = 0;
	tok->lookahead = tok->getToken();
	parse();

	return 0.0;
}

int shParser::findFuncProc(WCHAR* name)
{
	CString n = name;
	n.Trim();

	return ptable.findProcFromTable((LPWSTR)n.GetString());
}

void shParser::RunPreGlobal()
{
	LetConstVarCont lc2;
	StrCpyW(lc2.name, L"global");
	
	structInfo.SetRoot(lc2);
	
	isClassDeclParen = TRUE;

	int gPC = 0;
	line = gPC + 1;

	while (1)
	{
		if (wcscmp(stackHead->next->currFuncName, L"global") == 0 && memory[gPC].code.Find(L"PROC") != -1)
			break;		
				
		parsePart(gPC);
		
		line = gPC + 1;
		
		if (isStep)
		{
			CString step = memory[gPC].code;
			AfxMessageBox(step);
		}

		if (isDebugMode)
			DoDebugMode(gPC, memory);	

		gPC = gPC + 1;
	}	
	
	//tempNode = NULL;
	isClassDeclParen = FALSE;
	
	shToken* prevToken = tok;

	insertLCVarStackTable();
	dept++;
	StrCpyW(stackHead->next->currFuncName, L"main");
	Run(L"main", &stackHead->next->PC, &stackHead->next->prevPC);
	deleteLocalVars(dept);
	dept--;
	deleteRecentLCVarStackTable();

	tok = prevToken;
}

void shParser::Run(WCHAR* fn, int* PC, int* prevPC)
{	
	debugText = L"";
	
	int x = 0;
	int y = 0;

	*PC = findFuncProc(fn);
	line = *PC + 1;

	while (1)
	{
		if (*PC >total)
			break;

		parsePart(*PC);

		line = *PC + 1;

		if (isStep)
		{
			CString step = memory[*PC].code;
			AfxMessageBox(step);
		}

		if (isDebugMode)
			DoDebugMode(*PC, memory);

		if (wcsstr(memory[*PC + 1].code, L"ENDALL"))
			break;

		else if (tempOp == Func_Start)
		{
			*PC = *PC + 1;

			tempOp = Nill;
		}
		
		else if (tempOp == Func_End)
		{
			tempOp = Nill;
			break;
		}

		else if (tempOp == Func_Return)
		{
			//shsLetConstVarTable* lctable = findReturnPointStackTable();
			
			if (!returnTableName.IsEmpty())
			{
				*PC = findEnd((LPWSTR)returnTableName.GetString());
				returnTableName.Empty();
			}
			
			tempOp = Nill;
		}

		else if (tempOp == Goto_Label)
		{
			*PC = findLabel(targetLabel);

			if (*PC < -1)
			{
				CString error;
				error.Format(L"라인 %d : 에서 레이블 %s 을 찾을 수 없습니다!!!", line, targetLabel);
				AfxMessageBox(error);

				exit(0);
			}

			StrCpyW(targetLabel, L"");
			tempOp = Nill;
		}

		else
			*PC = *PC + 1;
	}
}

int shParser::findLabel(WCHAR* label)
{
	if (label[0] != '_')
	{
		CString error;
		error.Format(L"%s는 잘못된 레이블입니다!!!", label);
		AfxMessageBox(error);

		exit(0);
	}

	int r = getLabelNumber(label);
	int d = ltable.findPcFromTable(r);

	return d;
}

int shParser::findEnd(WCHAR* end)
{
	CString e = end;

	return etable.findProcEndFromTable((LPWSTR)(LPCWSTR)e);
}

void shParser::DoDebugMode(long pc, Memory* m)
{
	CshRunnerDlg* pdlg = (CshRunnerDlg*)AfxGetMainWnd();
		
	data = m[pc].code;
	data += L"\r\n";

	debugText += data;

	pdlg->m_ctrDebug.SetWindowTextW(debugText);
	pdlg->m_ctrDebug.UpdateWindow();

	VarCont* vc = varTable.head->next;
	//debugVar = L"";
	CString vdata;

	//vdata += "Var 형식의 변수들\r\n";
	while (vc != varTable.tail)
	{
		if (!vc->isStringVar)
			vdata.Format(L"%s = %lf", vc->name, vc->number);
		else
			vdata.Format(L"%s = %s", vc->name, vc->string);

		vdata += L"\r\n";

		debugVar += vdata;
		vc = vc->next;
	}

	debugVar += L"-----------------------------\r\n";

	Hash* lc = &stackHead->next->hashTable.table[0];	

	//vdata += "Let 또는 Const 형식의 변수들\r\n";
	int i = 0;
	while (i<=8191)
	{
		lc == &stackHead->next->hashTable.table[i];

		if (!lc)
			continue;

		double re = 0.0;
		if (!lc->data->bStringVar)
		{
			WCHAR* temp = lc->data->name + wcslen(lc->data->name) - 1;
			
			if (lc->data->dimPos > 0)
			{
				//re = parse();
				
				if (StrCmpW(temp, L"i") == 0)
				{
					int result;
					memcpy(&result,lc->data->szBuff + lc->data->ptr + lc->data->dimPos * lc->data->vsize, lc->data->vsize);
					vdata.Format(L"%s[%d] = %d", lc->data->name, lc->data->dimPos, result);
				}

				else if (StrCmpW(temp, L"c") == 0)
				{
					char result;
					memcpy(&result, lc->data->szBuff + lc->data->ptr + lc->data->dimPos * lc->data->vsize, lc->data->vsize);
					vdata.Format(L"%s[%d] = %c", lc->data->name, lc->data->dimPos, result);
				}

				else if (StrCmpW(temp, L"W") == 0)
				{
					WCHAR result;
					memcpy(&result, lc->data->szBuff + lc->data->ptr + lc->data->dimPos * lc->data->vsize, lc->data->vsize);
					vdata.Format(L"%s[%d] = %c", lc->data->name, lc->data->dimPos, result);
				}

				else if (StrCmpW(temp, L"d") == 0)
				{
					double result;
					memcpy(&result, lc->data->szBuff + lc->data->ptr + lc->data->dimPos * lc->data->vsize, lc->data->vsize);
					vdata.Format(L"%s[%d] = %f", lc->data->name, lc->data->dimPos, result);
				}

				else if (StrCmpW(temp, L"l") == 0)
				{
					long result;
					memcpy(&result, lc->data->szBuff + lc->data->ptr + lc->data->dimPos * lc->data->vsize, lc->data->vsize);
					vdata.Format(L"%s[%d] = %ld", lc->data->name, lc->data->dimPos, result);

				}				
			}

			else if (lc->data->dimPos == 0)
			{
				if (StrCmpW(temp, L"i") == 0)
				{
					int result;
					memcpy(&result, lc->data->szBuff + lc->data->ptr + lc->data->dimPos * lc->data->vsize, lc->data->vsize);
					vdata.Format(L"%s = %d", lc->data->name, result);
				}

				else if (StrCmpW(temp, L"c") == 0)
				{
					char result;
					memcpy(&result, lc->data->szBuff + lc->data->ptr + lc->data->dimPos * lc->data->vsize, lc->data->vsize);
					vdata.Format(L"%s = %c", lc->data->name, result);
				}

				else if (StrCmpW(temp, L"W") == 0)
				{
					WCHAR result;
					memcpy(&result, lc->data->szBuff + lc->data->ptr + lc->data->dimPos * lc->data->vsize, lc->data->vsize);
					vdata.Format(L"%s = %c", lc->data->name, result);
				}

				else if (StrCmpW(temp, L"d") == 0)
				{
					double result;
					memcpy(&result, lc->data->szBuff + lc->data->ptr + lc->data->dimPos * lc->data->vsize, lc->data->vsize);
					vdata.Format(L"%s = %f", lc->data->name, result);
				}

				else if (StrCmpW(temp, L"l") == 0)
				{
					long result;
					memcpy(&result, lc->data->szBuff + lc->data->ptr + lc->data->dimPos * lc->data->vsize, lc->data->vsize);
					vdata.Format(L"%s = %ld", lc->data->name, result);

				}
			}
		}

		else
		{
			//vdata.Format(L"%s =%s", lc->name, lc->string);
		}

		vdata += L"\r\n";

		debugVar += vdata;
		i++;
	}

	pdlg->m_ctrVar.SetWindowTextW(debugVar);
	pdlg->m_ctrVar.UpdateWindow();
}

LetConstVarCont* shParser::findLetConstVarStack(BOOL bGroup, WCHAR* name)
{
	if (stackHead->next == stackTail)
		return NULL;

	if (bGroup)
		return stackHead->next->findVar(name);

	shsLetConstVarTable* t = stackHead->next;

	while (t != stackTail)
	{
		LetConstVarCont* s = t->findVar(name);

		if (s)
			return s;

		t = t->next;
	}
	
	return NULL;
}

void shParser::putLCVarStack(LetConstVarCont* vc)
{
	if (findLetConstVarStack(TRUE, vc->name))
	{
		CString error;
		error.Format(L"%d : %s 변수가 중복되어 있습니다!!!", line, vc->name);
		AfxMessageBox(error);
		exit(0);
	}

	stackHead->next->insertVar(vc, dept);
}

shsLetConstVarTable* shParser::insertLCVarStackTable()
{
	shsLetConstVarTable* s;
	s = new shsLetConstVarTable;
	
	s->next = stackHead->next;
	stackHead->next = s;
	
	if (stackHead->next)
		tok = &stackHead->next->stok;

	return s;
}

void shParser::deleteRecentLCVarStackTable()
{
	shsLetConstVarTable* s;
	shsLetConstVarTable* p;

	p = stackHead;
	s = p->next;

	if (s != stackTail)
	{
		p->next = s->next;
		
		s->deleteVars();
		delete s;
	}

	if (stackHead->next)
		tok = &stackHead->next->stok;
}

void shParser::tableEmpty()
{
	ltable.empty();
	ptable.empty();
	etable.empty();

	shsLetConstVarTable* s = NULL;
	shsLetConstVarTable* t = stackHead->next;

	while (t != stackTail)
	{
		s = t;
		t = t->next;

		delete s;
	}

	stackHead->next = stackTail;

}

int shParser::getLabelNumber(WCHAR* la)
{
	CString lb = la;
	int i = lb.Find(L"_");

	if (i != 0 && i != 1)
		return -1;

	else
		i++;

	WCHAR temp[100];
	StrCpyW(temp, L"");

	int t = 0;
	while (iswdigit(lb.GetAt(i)))	
	{
		temp[t++] = lb.GetAt(i++);
	}

	return (int)wcstod(temp, NULL);
}

CString shParser::extractProcName(WCHAR* proc)
{
	CString lb = proc;
	int i = lb.Find(L"PROC");

	CString re;
	re = lb.Left(i - 1);
	re.Trim();

	return re;
}

CString shParser::extractProcEndName(WCHAR* proc)
{
	CString lb = proc;
	int i = lb.Find(L"END");

	CString re;
	re = lb.Left(i - 1);
	re.Trim();

	return re;
}

void shParser::match(int t)
{
	if (tok->lookahead == t)
		tok->lookahead = tok->getToken();

	else
	{
		CString error;
		error.Format(L"라인 %d : 에서 토큰 %s 문법 에러입니다!!!", stackHead->next->PC, tok->curToken);
		AfxMessageBox(error);

		exit(0);
	}
}

void shParser::pushParameterFunc()
{
	if (tok->lookahead==Para_Start)
	{
		match(tok->lookahead);

		pushParameter();
		
		while (1)
		{
			if (StrCmpW(tok->curToken, L",") == 0)
			{
				match(tok->lookahead);
				pushParameter();
			}

			else if (tok->lookahead == Para_End)
				break;
		}
	}	
}

void shParser::pushParameter()
{
	if (tok->lookahead == WCHAR_string)
	{	
		double re = parse();		

		shsLetConstVarTable* lctable = findStackTableGlobal();
		LetConstVarCont* lc2 = findLetConstVarStack(FALSE, WCharContentVarName);
		
		lc2->ptr = (int)re;

		WCHAR* temp = (WCHAR*)lc2->szBuff + lc2->ptr;
		ppStack.pushStr(temp);		
	}

	else if (tok->lookahead == Char_literal)
	{
		ppStack.pushChar(tok->curToken);
		match(Char_literal);
	}

	else if (tok->lookahead == Variable)
	{		
		tok->putBack();
		int prevCurPos = tok->curPos;
		tok->lookahead = tok->getToken();
		
		double re = accessMember();
		
		WCHAR pointerTemp = firstStructing.GetAt(firstStructing.GetLength() - 2);
		WCHAR temp = firstStructing.GetAt(firstStructing.GetLength() - 1);		
				
		if (pointerTemp == 'p' && temp=='W')
		{
			//shsLetConstVarTable* lctable = findLetConstVarStackTable((LPWSTR)firstStructing.GetString());			
			LetConstVarCont* lc2 = findLetConstVarStack(FALSE, (LPWSTR)firstStructingVar.GetString());			

			if (lc2)
			{
				shsLetConstVarTable* tempLcTable = findStackTableGlobal();
				LetConstVarCont* tempLc2 = tempLcTable->findVar((LPWSTR)lc2->childName.GetString());

				WCHAR* tempStr = (WCHAR*)tempLc2->szBuff + tempLc2->ptr;
				ppStack.pushStr(tempStr);
			}
		}

		else
		{
			tok->curPos = prevCurPos;
			tok->lookahead = tok->getToken();

			re = parse();
			ppStack.push(re);
		}
	}

	else
	{
		double re = parse();
		ppStack.push(re);
	}
}

double shParser::putDimCount()
{
	double re = 0.0;

	if (tok->lookahead == '[')
	{
		while (1)
		{
			if (tok->lookahead=='[')
			{
				match(tok->lookahead);

				if (tok->lookahead == ']')
				{
					match(tok->lookahead);

					return -100;
				}
				
				else
					re = putDimCountItem();

				if (tok->lookahead == ']')
					match(tok->lookahead);

				continue;
			}

			else 
				break;
		}		
	}

	return re;
}

double shParser::putDimCountItem()
{
	double re = parse();
	
	return re;
}

shsLetConstVarTable* shParser::findLetConstVarStackTable(WCHAR* name)
{
	if (stackHead->next == stackTail)
		return NULL;

	shsLetConstVarTable* t = stackHead->next;

	while (t != stackTail)
	{
/*		if (wcscmp(t->currFuncName, L"local") != 0)
		{
			if (t->findVar(name))
				return t;

			break;
		}
*/
		LetConstVarCont* s = t->findVar(name);
////////////////////////////////////////////////////////////////////////////////////////////////////////
		if(s)
			return t;
		
		t = t->next;
	}

	while (t != stackTail)
	{
		if (wcscmp(t->currFuncName, L"global") == 0)
		{
			if (t->findVar(name))
				return t;

			break;
		}
		////////////////////////////////////////////////////////////////////////////////////////////////////////
		t = t->next;
	}

	return NULL;
}

void shParser::_scanf()
{
	double re = 0.0;

	while (!ppStack.is_stack_empty())
	{
		if (ppStack.isStr[ppStack.top])
		{
			ppStackPop = ppStack.popStr();
			//data = ppStackPop;
		}
		//screen += data;
		
		pParent->Invalidate(FALSE);
	}
}


int shParser::_mysprintf(WCHAR* s, const WCHAR* format, ...)
{
	va_list arg;
	int done;

	va_start(arg, format);

	done = vswprintf_s(s, 255, format, arg);

	va_end(arg);

	return done;
}

int shParser::replaceFirstOf(CString& str, const LPCWSTR pszOld, const LPCWSTR pszNew)
{
	int found = str.Find(pszOld);
	if (found >= 0)
	{
		str.Delete(found, 2);
		str.Insert(found, pszNew);
	}
	
	return found;
}

shsLetConstVarTable* shParser::findReturnPointStackTable()
{
	shsLetConstVarTable* lctable = stackHead->next;
	
	while (lctable!=stackTail)
	{
		if (wcscmp(lctable->currFuncName, L"local") != 0)
			return lctable;
		
		lctable = lctable->next;
	}

	return NULL;
}

////////////////////////////////////////////////////////////////
/*
double shParser::equalityExpr()
{
	double re = relop();

	double second;
	while (1)
	{
		if (StrCmpW(tok.curToken, L"==") == 0)
		{
			s += L"=="; match(tok.lookahead); s += relationalExpr(&second);
			re = re == second;
			continue;
		}

		else if (StrCmpW(tok.curToken, L"!=") == 0)
		{
			s += L"!="; match(tok.lookahead); s += relationalExpr(&second);
			*result = *result != second;
			continue;
		}

		else
			break;
	}

	return s;
}
*/
/////////////////////////////////////////////////////////////////////////
double shParser::andExpr()
{
	double re = relop();
	double second;

	while (1)
	{
		if (tok->lookahead == '&')
		{
			match(tok->lookahead); second = relop();

			re = (long)re & (long)second;
			continue;
		}

		else
			break;
	}

	return re;
}

double shParser::exclusiveOrExpr()
{
	double re = andExpr();
	double second;

	while (1)
	{
		if (tok->lookahead=='^')
		{
			match(tok->lookahead); second = andExpr();

			re = (long)re ^ (long)second;
			continue;
		}

		else
			break;
	}

	return re;
}

double shParser::inclusiveOrExpr()
{
	double re = exclusiveOrExpr();
	double second;

	while (1)
	{
		if (tok->lookahead=='|')
		{
			match(tok->lookahead); second = exclusiveOrExpr();
			re = (long)re | (long)second;
			continue;
		}

		else
			break;
	}

	return re;
}

double shParser::logicalAndExpr()
{
	double re = inclusiveOrExpr();
	double second;

	while (1)
	{
		if (tok->lookahead == Logical_And)
		{
			match(tok->lookahead); second = inclusiveOrExpr();
			re = (long)re && (long)second;
			continue;
		}

		else
			break;
	}

	return re;
}

double shParser::logicalOrExpr()
{
	double re = logicalAndExpr();
	double second;

	while (1)
	{
		if (tok->lookahead==Logical_Or)
		{
			match(tok->lookahead); second = logicalAndExpr();
			re = (long)re || (long)second;
			continue;
		}

		else
			break;
	}

	return re;
}

double shParser::getSizeOf()
{	
	double re = ppStack.pop();
	ppStackPop.Format(L"%f", re);

	if (ppStack.top == 0)
		return re;
}

double shParser::parsePartStr(WCHAR* s)
{
	tok->putBack();

	int prev = tok->curPos;
	CString prevStr = tok->sour;
	
	tok->curPos = 0;
	tok->sour = s;

	tok->lookahead = tok->getToken();
	double re =parse();

	tok->curPos = prev;
	tok->sour = prevStr;

	tok->lookahead = tok->getToken();
	return re;
}

double shParser::accessMember()
{
	double s = factor();

	while (1)
	{
		switch (tok->lookahead)
		{			
		case '.':			
			match('.');
			s = factor();
			
			continue;

		default:	
			return s;
		}
	}

	return s;
}

shsLetConstVarTable* shParser::findStackTableGlobal()
{
	shsLetConstVarTable* t = stackHead->next;

	while (t != stackTail)
	{
		if (StrCmpW(t->currFuncName, L"global") == 0)
			return t;
		
		t = t->next;
	}

	return NULL;
}

void shParser::deleteLocalVars(int dept)
{
	for (int i = 0; i < MAX_TABLE; i++) {
		Hash hash = stackHead->next->hashTable.table[i];
		if (hash.data != NULL && hash.data->dept == dept) {
			stackHead->next->hashTable.hashDelete(hash.key);
		}
	}	
}