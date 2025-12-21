#pragma once
#include "shsLetConstVarTable.h"

template<typename T>

class Node {

private:

	T data;

	Node* child;

	Node* sibling;

public:

	Node()
	{

	}

	Node(T data) {

		this->data = data;

		child = NULL;

		sibling = NULL;

	}

	~Node() {

		DeleteNode(child);

		DeleteNode(sibling);

	}

	void DeleteNode(Node* n) {

		if (n == NULL) return;

		delete n;

	}

	void SetData(T data) {

		this->data = data;

	}

	void SetChild(Node* child) {

		if(this)
		this->child = child;

	}

	void SetSibling(Node* sibling) {

		if(this)
		this->sibling = sibling;

	}

	T GetData() {

		if(this)
			return T(this->data);		
	}

	Node* GetChild() {

		if (!this)
			return NULL;

		return child;
	}

	Node* GetSibling() {

		if (!this)
			return NULL;
		
		return sibling;		
	}

};