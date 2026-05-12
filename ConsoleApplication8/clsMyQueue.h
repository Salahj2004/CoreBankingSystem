#pragma once
#include <iostream>
#include "clsInputValidate.h"
#include "clsDblLinkedList.h";

using namespace std;

template <typename T> class clsMyQueue
{
protected:
	clsDblLinkedList<T> MyList;
public :
	clsMyQueue() {};
	void push(T value) {
		MyList.InsertAtEnd(value);
	}
	void Print() {
		MyList.PrintList();
	}
	int Size() {
		return MyList.Size();
	}
	T front() {
		T Item = MyList.GetItem(0);
		return Item;
	}
	T back() {
		T Item = MyList.GetItem(Size() - 1);
		return Item;
	}
	void pop() {
		MyList.DeleteFirstNode();
	}
	T GetItem(int index) {
		return MyList.GetItem(index);
	}
	void Reverse() {
		MyList.Reverse();
	}
	bool UpdateItem(int index, T value) {
		return MyList.UpdateItem(index, value);
	}
	bool InsertAfter(int index, T value) {
		return MyList.InsertAfter(index, value);
	}
	void InsertAtFront(T value) {
		MyList.InsertAtBeginning(value);
	}
	void InsertAtBack(T value) {
		MyList.InsertAtEnd(value);
	}
	void Clear() {
		MyList.Clear();
	}
};
