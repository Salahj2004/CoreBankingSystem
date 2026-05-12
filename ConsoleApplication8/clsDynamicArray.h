#pragma once
#include <iostream>
#include "clsInputValidate.h"

using namespace std;

template <typename T> class clsDynamicArray
{
protected:
	int _Size;
public:
	T* _ptr;
	clsDynamicArray(int Size=0) {
		_Size = Size;
		_ptr = new T[_Size];
	};
	~clsDynamicArray() {
		delete[] _ptr;
	}
	bool SetItem(int index, T value) {
		if (index < _Size) {
			_ptr[index] = value;
			return true;
		}
		cout << "index is not within range :( \n";
		return false;
	}
	bool IsEmpty() {
		return (_Size == 0);
	}
	int Size() {
		return _Size;
	}
	void PrintArray() {
		for (int i = 0; i < _Size; i++) {
			cout << _ptr[i] << " ";
		}cout << endl;
	}
	void Resize(int NewSize) {
		if (NewSize == _Size)
			return;
		if (NewSize > _Size)
			_Size = NewSize;
		else {
			T* temp = new T[_Size];
			temp = _ptr;
			_Size = NewSize;
			for (int i = 0; i < _Size; i++)
				SetItem(i, temp[i]);
		}
	}
	T GetItem(int index) {
		return _ptr[index];
	}
	void Reverse() {
		T* temp = new T[_Size];
		int len = _Size;
		for (int i = 0; i < _Size; i++) {
			len--;
			temp[i] = _ptr[len];
		}
		delete[] _ptr;
		_ptr = temp;
	}
	void Clear() {
		_Size = 0;
	}
	bool DeleteItemAt(int index) {
		if (index >= _Size || index < 0)
			return false;
		_Size--;
		T* temp = new T[_Size];
		for (int i = 0; i < _Size ; i++) {
			if (i >= index)
				temp[i] = _ptr[i+1];
			else
				temp[i] = _ptr[i];
		}
		delete[] _ptr;
		_ptr = temp;
		return true;
	}
	bool DeleteFirstItem() {
		return DeleteItemAt(0);
	}
	bool DeleteLastItem() {
		return DeleteItemAt(_Size - 1);
	}
	int Find(T value) {
		for (int i = 0; i < _Size; i++) {
			if (_ptr[i] == value) 
				return i;
		}
		return -1;
	}
	bool DeleteItem(T value) {
		return DeleteItemAt(Find(value));
	}
	void InsertAt(int index, T value) {
		_Size++;
		T* temp = new T[_Size];
		for (int i = 0; i < _Size; i++) {
			if (i < index)
				temp[i] = _ptr[i];
			else if (i == index)
				temp[i] = value;
			else
				temp[i] = _ptr[i - 1];
		}
		delete[] _ptr;
		_ptr = temp;
	}
	void InsertAtBeginning(T value) {
		InsertAt(0, value);
	}
	void InsertAtEnd(T value) {
		InsertAt(_Size, value);
	}
	void InsertBefore(int index ,T value) {
		if (index == 0)
			InsertAt(index, value);
		else
		    InsertAt(index - 1, value);
	}
	void InsertAfter(int index, T value) {
		if (index >= _Size)
			InsertAt(_Size,value);
		else
		    InsertAt(index + 1, value);
	}
	bool UpdateItem(int index, T value) {
		return SetItem(index, value);
	}

};

