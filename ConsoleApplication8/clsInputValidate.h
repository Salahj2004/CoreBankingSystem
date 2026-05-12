#pragma once
#include <iostream>
#include <string>
#include "clsDate.h";
#include "clsBankClient.h";

using namespace std;

class clsInputValidate {
public:
	/*static bool IsNumberBetween(int num, int from, int to) {
		return (num <= to && num >= from);
	}
	static bool IsNumberBetween(float num, float from, float to) {
		return (num <= to && num >= from);
	}*/
	template <typename T> T static IsNumberBetween(T num,T from, T to) {
		return (num <= to && num >= from);
	}
    static bool IsDateBetween(clsDate date, clsDate date1, clsDate date2) {
		if (clsDate::isDate1AfterDate2(date1,date2))
			clsDate::SwapDates(date1, date2);
		return clsDate::isDate1AfterDate2(date, date1) && clsDate::isDate1BeforeDate2(date, date2);
	}
	/*static bool IsDateBetween(clsDate date, clsDate date2, clsDate date1) {
		return clsDate::isDate1AfterDate2(date, date2) && clsDate::isDate1BeforeDate2(date, date1);
	}*/
	/*static int ReadIntNumber(string Message) {
		int num;
		while (!(cin >> num)) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << Message;
		}return num;
	}
	static int ReadIntNumberBetween(int from, int to, string message = "Number is not within range\n") {
		int num;
		bool isInRange = false;
		do {
			num = ReadIntNumber("number is not Integer\n");
			isInRange = (num <= to && num >= from);
			if (!isInRange)
				cout << message;
		} while (isInRange == false);
		return num;
	}
	static double ReadNumber(string message = "Invalid Number \n") {
		double num;
		while (!(cin >> num)) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << message;
		}
		return num;
	}
	static double ReadNumberBetween(double from, double to, string message = "Number is not within range\n") {
		double num;
		bool isInRange = false;
		do {
			num = ReadNumber("number is not double\n");
			isInRange = (num <= to && num >= from);
			if (!isInRange)
				cout << message;
		} while (!isInRange);
		return num;
	}*/
	template <typename T> static T ReadNumber(string Message="Number is not Integer/Double") {
		T num;
		while (!(cin >> num)) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << Message;
		}return num;
	}
	template <typename T> static T ReadNumberBetween(T from, T to, string message = "Number is not within range\n") {
		T num;
		bool isInRange = false;
		do {
			num = ReadNumber<T>("number is not Integer/Float\n");
			isInRange = (num <= to && num >= from);
			if (!isInRange)
				cout << message;
		} while (isInRange == false);
		return num;
	}
	static char ReadChar(string message) {
		char text;
		cout << message << endl;
		cin >> text;
		return text;
	}
	static bool isValidDate(clsDate date) {
		return clsDate::isValidDate(date);
	}
	static string ReadString(string message) {
		string text;
		cout << message << endl;
		getline(cin >> ws, text);
		return text;
	}
	static void ReadClientData(clsBankClient& Client) {
		Client.FirstName = clsInputValidate::ReadString("Please Enter First Name :");
		Client.PinCode = clsInputValidate::ReadString("Please Enter Pin Code :");
		Client.Phone = clsInputValidate::ReadString("Please Enter Phone :");
		Client.AccountBalance = inputs::ReadFloat("Please Enter Balance :");
	}
};