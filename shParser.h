#pragma once
#include "shsLetConstVarTable.h"
#include "shToken.h"
#include "Tree.h"
//#include "shStack.h"

class shParser
{
public:
	int dept;

	WCHAR* WCharContentVarName;
	int randWchar;
	CWnd* pParent;

	CString screen;
	
	shsLetConstVarTable* stackHead;
	shsLetConstVarTable* stackTail;
	
	shToken* tok;
	Tree<LetConstVarCont> structInfo;

	WCHAR* wholeCont;

	Memory memory[80000];

	CString data;
	BOOL isClassDeclParen;
	//BOOL isPrevClassDecl;	
	BOOL isStructuring = FALSE;
	int grandParentPtr;

	Node<LetConstVarCont>* endNode;

	Node<LetConstVarCont>* lcReferTable;
	CString firstStructing;
	CString firstStructingVar;

	BOOL firstStructingIsAddrMode;
	CString firstStructingStruct;

	CString primaryVarName;

	Node<LetConstVarCont>* tempNode;

	CString paraVar;
	int paraNumLimit;

	shStack ppStack;
	CString ppStackPop;

	shLabelTable ltable;
	shProcTable ptable;
	shEndTable etable;	

	OpProp tempOp;
	
	WCHAR targetProc[100];	

	WCHAR tempLabel[100];
	WCHAR targetLabel[100];
	WCHAR curFunc[100];
	WCHAR curProcEnd[100];
	WCHAR curCall[100];
	WCHAR curOp[100];	

	int total;
	int line;

	BOOL bGetAddressStrMode;
	int speed;
	BOOL bScanf;
	BOOL isStep;
	BOOL isDimCountVar;
	//BOOL isPop;

	BOOL isDebugMode;
	CString debugText;
	CString debugVar;

	int numLocalFunc;
	
	shsVarTable varTable;

	CString returnTableName;

	void deleteLocalVars(int dept);
	
	shsLetConstVarTable* findStackTableGlobal();

	double parsePartStr(WCHAR* s);
	double getSizeOf();
	void RunPreGlobal();
	shsLetConstVarTable* findReturnPointStackTable();
	int replaceFirstOf(CString& str, const LPCWSTR pszOld, const LPCWSTR pszNew);
	int _mysprintf(WCHAR* s, const WCHAR* format, ...);

	shsLetConstVarTable* findLetConstVarStackTable(WCHAR* name);
	
	void _scanf();
	
	double _tri_func(WCHAR* s);

	double putDimCountItem();
	double putDimCount();

	void match(int t);
	
	void tableEmpty();	

	int getLabelNumber(WCHAR* la);
	CString extractProcName(WCHAR* proc);
	CString extractProcEndName(WCHAR* proc);

	LetConstVarCont* findLetConstVarStack(BOOL bGroup, WCHAR* name);
	void putLCVarStack(LetConstVarCont* vc);
	shsLetConstVarTable* insertLCVarStackTable();
	void deleteRecentLCVarStackTable();

	//double equalityExpr();
	double andExpr();
	double exclusiveOrExpr();
	double inclusiveOrExpr();
	double logicalAndExpr();
	double logicalOrExpr();

	double parse();
	double relop();
	double expr();
	double term();
	double power();
	double accessMember();
	double factor();
		
	double _input();
	double VarFactor();
	double NumberFactor();
	double VariableFactor(Node<LetConstVarCont>* startNode, BOOL isAddrModeVar, BOOL isPointerModeVar);
	double GotoFactor();
	double IfFactor();
	double ReturnFactor();
	//double InputFactor();
	double LetConstFactor(BOOL isClassDecl);

	double _printText();
	//////////////////////////////////////////////////////

	shParser();
	//void DeLoadProgram();
	void LoadProgram();
	int detectLabelOr(long pc, CString lineStr);

	int findFuncProc(WCHAR* name);

	void Run(WCHAR* fn, int* PC, int* prevPC);
	int findLabel(WCHAR* label);
	int findEnd(WCHAR* end);
	double parsePart(int p);
	void DoDebugMode(long pc, Memory* m);
	//BOOL doTempOp(int to);

public:
	void pushParameter();
	void pushParameterFunc();
};

