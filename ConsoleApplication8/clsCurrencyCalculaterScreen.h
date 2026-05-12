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

class clsCurrencyCalculaterScreen : protected clsScreen
{
private:
	static void _PrintCurrency(clsCurrency c,string Message) {
		cout << Message << endl;
		cout << "\n----------------------------------------\n\n";
		cout << "Currency Info Card\n";
		cout << "Country       : " << c.Country() << endl;
		cout << "Currency Code : " << c.CurrencyCode() << endl;
		cout << "Currency Name : " << c.CurrencyName() << endl;
		cout << "Currency Rate : " << c.Rate() << endl << endl;
		cout << "----------------------------------------\n";
	}
	static clsCurrency _GetCurrency(string Message) {
		string Code;
		do {
			Code = clsInputValidate::ReadString("Please Enter Code that exists to Exchange "+Message+ " ?");
		} while (!clsCurrency::IsCurrencyExist(Code));
		clsCurrency c = clsCurrency::FindByCode(Code);
		if (c.IsEmpty())
			cout << "Empty :(\n";
		return c;
	}
	static void _ShowResult(clsCurrency c1, clsCurrency c2, float Amount) {
		if (c2.CurrencyCode() == "USD")
			cout << Amount << " " << c1.CurrencyName() << " = " << c1.ConvertToUSD(Amount) <<" USD" << endl;
		else {
			float AmountInUSD = c1.ConvertToUSD(Amount);
			cout << Amount << " " << c1.CurrencyName() << " = " << c1.ConvertToUSD(Amount) << " USD" << endl;
			cout << AmountInUSD << " USD = " << c1.ConvertToAnyCurrency(AmountInUSD, c2) << " " << c2.CurrencyName() << endl;
		}
	}
public:
	static void CurrencyCalculaterScreen() {
		char Answer = 'y';
		do {
			system("cls");
			_DrawHeader("Currency Calculater Screen");
			clsCurrency c1 = _GetCurrency("From");
			_PrintCurrency(c1, "From : ");
			clsCurrency c2 = _GetCurrency("To");
			_PrintCurrency(c2, "To : ");
			cout << "Enter Amount to Exchange ?\n";
			float Amount = clsInputValidate::ReadNumber<float>();
			_ShowResult(c1, c2, Amount);
			Answer = clsInputValidate::ReadChar("Do you want to perform another exchange ?");
		} while (tolower(Answer) == 'y');
	}
};

