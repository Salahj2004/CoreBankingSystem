#pragma once

#include <iostream>
#include <string>

using namespace std;
namespace inputs {
	short ReadDay(string message) {
		short day;
		do {
			cout << message << endl;
			cin >> day;
		} while (day > 31 || day < 1);
		return day;
	}
	short ReadMonth(string Message) {
		short Month;
		do {
			cout << Message << endl;
			cin >> Month;
		} while (Month > 12 || Month < 1);
		return Month;
	}
	int Read(string message) {
		int number;
		do{
			cout << message << endl;
			cin >> number;
		} while (number < 0);
		return number;
	}string ReadString(string message) {
		string text;
		cout << message << endl;
		getline(cin >> ws, text);
		return text;
	}char ReadChar(string message) {
		char text;
		cout << message << endl;
		cin >> text;
		return text;
	}float ReadFloat(string message) {
		float number;
		do {
			cout << message << endl;
			cin >> number;
		} while (number < 0);
		return number;
	}
}
