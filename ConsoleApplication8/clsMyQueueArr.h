#pragma once
#include "clsInputValidate.h"
#include <iostream>
#include <queue>
#include "clsDynamicArray.h"

using namespace std;

template <typename T> class clsMyQueueArr
{
protected :
	clsDynamicArray<T> Array;

public:
	clsMyQueueArr() {};
	void push(T value) {
		Array.InsertAtEnd(value);
	}
	void Print() {
		Array.PrintArray();
	}
	int Size(){
		return Array.Size();
	}
	T front() {
		T Item = Array.GetItem(0);
		return Item;
	}
	T back() {
		T Item = Array.GetItem(Size() - 1);
		return Item;
	}
	void pop() {
		Array.DeleteFirstItem();
	}
	T GetItem(int index) {
		return Array.GetItem(index);
	}
	void Reverse() {
		Array.Reverse();
	}
	bool UpdateItem(int index, T value) {
		return Array.UpdateItem(index, value);
	}
	void InsertAfter(int index, T value) {
		 Array.InsertAfter(index, value);
	}
	void InsertAtFront(T value) {
		Array.InsertAtBeginning(value);
	}
	void InsertAtBack(T value) {
		Array.InsertAtEnd(value);
	}
	void Clear() {
		Array.Clear();
	}

};

