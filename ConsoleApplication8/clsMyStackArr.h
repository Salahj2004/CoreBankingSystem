#pragma once
#include "clsInputValidate.h"
#include <iostream>
#include <queue>
#include "clsDynamicArray.h"
#include "clsMyQueueArr.h";

using namespace std;

template <typename T> class clsMyStackArr: public clsMyQueueArr <T>
{
public :
	void push(T value) {
		clsMyQueueArr <T>::Array.InsertAtEnd(value);
	}
	void pop() {
		clsMyQueueArr <T>::Array.DeleteLastItem();
	}
	T Top() {
		return clsMyQueueArr<T>::front();
	}
	T Bottom() {
		return clsMyQueueArr<T>::back();
	}

};

