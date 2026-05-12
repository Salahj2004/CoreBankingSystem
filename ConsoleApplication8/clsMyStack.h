#pragma once
#include <iostream>
#include "clsInputValidate.h"
#include "clsDblLinkedList.h";
#include "clsMyQueue.h";

using namespace std;

template <typename T> class clsMyStack :public clsMyQueue <T>
{
public:
	void push(T value) {
		clsMyQueue <T>::MyList.InsertAtBeginning(value);
	}
	T Top() {
		return clsMyQueue <T> ::front();
	}
	T Bottom() {
		return clsMyQueue<T>::back();
	}
	void pop() {
		clsMyQueue <T>::MyList.DeleteLastNode();
	}
};

