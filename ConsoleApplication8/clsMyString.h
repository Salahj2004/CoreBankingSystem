#pragma once
#include <iostream>
#include "clsInputValidate.h"
#include <stack>

class clsMyString
{
private:
	string _value;
	stack <string> _Undo;
	stack <string> _Redo;

public:
	void SetValue(string value) {
		_Undo.push(_value);
		_value = value;
	}
	string GetValue() {
		return _value;
	}
	__declspec(property(get = GetValue, put = SetValue)) string value;
	clsMyString(string value = "") {
		SetValue(value);
	}
	void Undo(){
		if (!_Undo.empty()) {
			_Redo.push(_Undo.top());
			_value = _Undo.top();
			_Undo.pop();
		}
	}
	void Redo() {
		if (!_Redo.empty()) {
			_Undo.push(_Redo.top());
			_value = _Redo.top();
			_Redo.pop();
		}
	}


};

