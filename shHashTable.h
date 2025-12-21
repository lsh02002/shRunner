#pragma once
#include <afxwin.h>
#define MAX_TABLE	65
#define MAX_KEY		64

class LetConstVarCont
{
public:
	int dept;

	WCHAR name[100];
	WCHAR type[100];
	//	WCHAR number[100];
	//	WCHAR className[100];
	//	WCHAR string[255];
	int dimLimit;
	int vsize;
	int dimPos;

	BOOL bConstVar;
	BOOL bClassMemberVar;
	BOOL bStringVar;

	CString childName;

	BOOL isAddrModeVar;

	int ptr;

	int szBuffsize;
	BYTE* szBuff;
	int szBuffPos;

	LetConstVarCont* next;
};

typedef struct Hash {
	WCHAR key[MAX_KEY + 1];
	LetConstVarCont* data;
} Hash;

class shHashTable
{
public:
	Hash table[MAX_TABLE];

	long hashGen(WCHAR key[]) {
		long h = 600;
		while (*key != '\0')
			h = (((h << 5) + h) + *key++) % MAX_TABLE;
		return h;
	}

	void m_strcpy(WCHAR dsc[], WCHAR src[]) {
		while (*src != '\0')
			*(dsc++) = *(src++);
	}

	int hashDelete(WCHAR key[]) {		
		long h = hashGen(key);
		int cnt = MAX_TABLE;

		while (table[h].key[0] != 0 && cnt--) {
			if (!wcscmp(table[h].key, key)) {
				table[h].key[0] = 0;
				table[h].data = NULL;
				return 1;
			}
			h = (h + 1) % MAX_TABLE;
		}
		return 0;
	}

	int hashAdd(WCHAR key[], LetConstVarCont* data) {		
		long h = hashGen(key);
		int cnt = MAX_TABLE;

		while (table[h].key[0] != 0 && cnt--) {
			if (!wcscmp(table[h].key, key)) {
				table[h].data = data;
				return 1;
			}
			/*else {
				AfxMessageBox(L"[충돌 발생]");
			}
			*/
			h = (h + 1) % MAX_TABLE;
		}

		if (cnt == -1) return 0;
		m_strcpy(table[h].key, key);
		table[h].data = data;
		return 1;
	}

	LetConstVarCont* hashFind(WCHAR key[]){		
		long h = hashGen(key);
		int cnt = MAX_TABLE;

		while (table[h].key[0] != 0 && cnt--) {
			if (!wcscmp(table[h].key, key)) {
				return table[h].data;
			}
			h = (h + 1) % MAX_TABLE;
		}
		return NULL;
	}
};
