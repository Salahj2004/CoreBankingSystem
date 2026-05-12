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

class clsUpdateRateScreen : protected clsScreen
{
public:
	static void _PrintCurrency(clsCurrency c) {
		cout << "----------------------------------------\n\n";
		cout << "Currency Info Card\n";
		cout << "Country       : " << c.Country() << endl;
		cout << "Currency Code : " << c.CurrencyCode() << endl;
		cout << "Currency Name : " << c.CurrencyName() << endl;
		cout << "Currency Rate : " << c.Rate() << endl << endl;
		cout << "----------------------------------------\n";
	}
public:
	static void UpdateRateScreen() {
		_DrawHeader("Update Currency Screen");
		string Code;
		do {
			Code = clsInputValidate::ReadString("Please enter Currency Code that exists to Update Currency?");
		} while (!clsCurrency::IsCurrencyExist(Code));
		clsCurrency Currency = clsCurrency::FindByCode(Code);
		_PrintCurrency(Currency);
		char Answer = clsInputValidate::ReadChar("Are you sure do you want to Update this Currency ?\n");
		if (tolower(Answer) == 'y') {
			float NewRate = clsInputValidate::ReadNumber<float>();
			Currency.UpdateRate(NewRate);
			_PrintCurrency(Currency);
			cout << "\nCurrency Rate Updated successfully :)\n";
		}
		else
			cout << "Currency Rate could'nt be Updated :(\n";
	}
};

