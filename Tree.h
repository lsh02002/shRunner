#pragma once
#include "Node.h"

template<typename T>

class Tree {

private:
	int ptr;

	Node<T>* root;

	Node<T>* pn; //현재 작업중인 노드를 의미합니다.

public:

	//생성자, 소멸자, 접근자, 설정자 라인

		Tree() {

		root = NULL;

		pn = NULL;

	}

	Tree(T data) {

		root = new Node<T>(data);

		pn = root;

	}

	~Tree() {

		delete root;

	}

	void SetRoot(T data) {

		root = new Node<T>(data);

		pn = root;

	}

	void SetPN(Node<T>* n) {

		pn = n;

	}



	Node<T>* GetRoot() {

		return root;

	}

	Node<T>* GetPN() {

		return pn;
	}

	//갱신

		void NodeChangeData(T data) {

		pn->SetData(data);

	}

	//삽입

		Node<T>* ParentInsertChild(T data) {

		Node<T>* tmp;		

		if (pn == NULL) pn->SetChild(new Node<T>(data));

		else {

			tmp = pn->GetChild();

			if (tmp == NULL) {
				pn->SetChild(new Node<T>(data));

				return pn;

			}

			while (true) {

				if (tmp->GetSibling() == NULL) {

					tmp->SetSibling(new Node<T>(data));

					break;

				}

				tmp = tmp->GetSibling();

			}

		}

		return pn;

	}

	//삭제

		void ParentDeleteChild(T data) {

		Node<T>* tmp = NULL;

		Node<T>* pre = NULL;



		tmp = pn->GetChild();

		if (tmp == NULL) {

			cout << "data가 없습니다." << endl;

			return;

		}

		if (tmp->GetData() == data) {

			pn->SetChild(tmp->GetSibling());

			tmp->SetSibling(NULL);

			delete tmp;

			return;

		}

		while (true) {

			pre = tmp;

			tmp = tmp->GetSibling();

			if (tmp == NULL) return;

			if (tmp->GetData() == data) {

				pre->SetSibling(tmp->GetSibling());

				tmp->SetSibling(NULL);

				delete tmp;

				break;

			}

		}

		if (tmp == NULL) cout << "data가 없습니다." << endl;

	}

	//자식 출력

		void PrintChild() {
			CString data;
			CString sdata;
			CString ddata;

			Node<LetConstVarCont>* firsttmp = root->GetChild();

			if (firsttmp == NULL) data += "child가 없습니다.\r\n";

			else {
				while (true)
				{
					if (firsttmp == NULL)
						break;

					Node<LetConstVarCont>* tmp = firsttmp->GetChild();
					data += firsttmp->GetData().name;
					data += L"\r\n";
					
					while (true) {

						if (tmp == NULL) break;
						sdata.Format(L"%s %s %s", firsttmp->GetData().name, L":   ", tmp->GetData().name);
						data += sdata;
						data += L"\r\n";

						tmp = tmp->GetSibling();
					}
					
					firsttmp = firsttmp->GetSibling();
				}
			}
			//cout << endl;

		//AfxMessageBox(data);
	}

		Node<LetConstVarCont>* findStructInfo(Node<LetConstVarCont>* sPn, WCHAR* na)
		{
			if (!sPn)
			{				
				sPn = root;
			}
					
			CString pvarStruct = na;
			//CString pvar = na;
			
			if (pvarStruct.IsEmpty())
				return NULL;

			//if (pvar.Find(L"@") != -1)
			//	pvar.Delete(pvar.Find(L"@"), 200);

			if (pvarStruct.Find(L"_") != -1)
				pvarStruct.Delete(pvarStruct.Find(L"_")+1, 200);

			if (!this)
				return NULL;
			
			/////////////////////////////////////////////////
			Node<LetConstVarCont>* find = sPn->GetChild();			

			while (find != NULL)
			{
				///////////////////////////////////////////////////////////
				
				//if (wcscmp(find->GetData().name, na) == 0)
				//	return find;
			
				///////////////////////////////////////////////////////////////
				//if (wcsncmp(find->GetData().name, pvar, pvar.GetLength()) == 0)
				//	return find;

				if (wcsncmp(find->GetData().name, pvarStruct, pvarStruct.GetLength()) == 0)
					return find;
						
				find = find->GetSibling();					
			}

			return NULL;
		}

		int getStructSize(LetConstVarCont* sPn)
		{
			/////////////////////////////////////////////////
			Node<LetConstVarCont>* find = root->GetChild();
			int vsize = 0;			
			
			while (find != NULL)
			{				
				if (StrCmpW(find->GetData().name, sPn->name) == 0)
					break;

				if (StrCmpW(find->GetData().name, sPn->type)==0)
					break;				

				find = find->GetSibling();
			}		

			Node<LetConstVarCont>* f = find->GetChild();
			
			while (f != NULL)
			{
				vsize += (f->GetData().dimLimit + 1) * f->GetData().vsize;
				f = f->GetSibling();
			}		

			return vsize;
		}

		int getVarPosStruct(CString sPn, CString var)
		{
			Node<LetConstVarCont>* find = root->GetChild();
			int vsize = 0;

			while (find != NULL)
			{
				if (StrCmpW(find->GetData().name, sPn) == 0)
					break;				

				find = find->GetSibling();
			}
			
			Node<LetConstVarCont>* f = find->GetChild();

			while (f != NULL)
			{
				if (StrCmpW(f->GetData().name, var.GetString()) == 0)
					return vsize;
				
				vsize += (f->GetData().dimLimit + 1) * f->GetData().vsize;
				f = f->GetSibling();
			}

			return 0;
		}
};

