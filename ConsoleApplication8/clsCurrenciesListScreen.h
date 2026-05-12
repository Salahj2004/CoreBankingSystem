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

class clsCurrenciesListScreen : protected clsScreen
{
private:
	static void _PrintCurrency(clsCurrency Currency) {
		cout  <<"| " << setw(30) << left << Currency.Country();
		cout << "| " << setw(8) << left << Currency.CurrencyCode();
		cout << "| " << setw(45) << left << Currency.CurrencyName();
		cout << "| " << setw(10) << left << Currency.Rate();

	}
public:
	static void CurrenciesListScreen() {
		vector <clsCurrency> vCurrencies = clsCurrency::GetCurrenciesList();
		_DrawHeader("Currencies List", to_string(vCurrencies.size()) + " Currencies");
		cout << "\n---------------------------------------------------------------";
		cout << "-----------------------------------------\n" << endl;
		cout << "| " << left << setw(30) << "Country";
		cout << "| " << left << setw(8) << "Code";
		cout << "| " << left << setw(45) << "Name";
		cout << "| " << left << setw(10) << "Rate/$";
		cout << "\n--------------------------------------------------------------";
		cout << "----------------------------------------\n";
		for (clsCurrency c : vCurrencies) {
			_PrintCurrency(c);
			cout << endl;
		}
	}
};

