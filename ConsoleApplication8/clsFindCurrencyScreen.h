#pragma once
#include<iostream>
#include<string>
#include "clsString.h"
#include <vector>
#include <fstream>
#include "clsScreen.h";
#include "clsInputValidate.h";
#include "clsMainMenuScreen.h";
#include "clsCurrency.h";
using namespace std;

class clsFindCurrencyScreen : protected clsScreen
{
private:
	static void _PrintCurrency(clsCurrency c) {
		cout << "----------------------------------------\n\n";
		cout << "Currency Info Card\n";
		cout << "Country       : " << c.Country() << endl;
		cout << "Currency Code : " << c.CurrencyCode() << endl;
		cout << "Currency Name : " << c.CurrencyName() << endl;
		cout << "Currency Rate : " << c.Rate() << endl<<endl;
		cout << "----------------------------------------\n";
	}
public:
	static void FindCurrencyScreen() {
		_DrawHeader("Find Currency Screen");
		string CurrencyCode;
		do {
			CurrencyCode = clsInputValidate::ReadString("Please enter Currency Code that exists To Find Currency ?");
		} while (!clsCurrency::IsCurrencyExist(CurrencyCode));
		clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);
		_PrintCurrency(Currency);
	}
};

