#pragma once
#include<iostream>
#include<string>
#include "clsString.h"
#include <vector>
#include <fstream>
#include "clsScreen.h";
#include "clsInputValidate.h";
#include "clsCurrenciesListScreen.h";
#include "clsFindCurrencyScreen.h";
#include "clsUpdateRateScreen.h";
#include "clsCurrencyCalculaterScreen.h";
#include "clsMainMenuScreen.h";
using namespace std;

class clsCurrencyMainScreen:protected clsScreen
{
private:
	static void _DrawCurrencyMainScreen() {
          cout << setw(37) << left << "" << "[1] List Currencies.\n";
          cout << setw(37) << left << "" << "[2] Find Currency.\n";
          cout << setw(37) << left << "" << "[3] Update Rate.\n";
          cout << setw(37) << left << "" << "[4] Currency Calculater.\n";
          cout << setw(37) << left << "" << "[5] Main Menue.\n";
	}
	static short _ReadChoice() {
		short Choice = clsInputValidate::ReadNumberBetween(1, 5);
		return Choice;
	}
	static void _ShowCurrenciesListScreen() {
		clsCurrenciesListScreen::CurrenciesListScreen();
	}
	static void _ShowFindCurrencyScreen() {
		clsFindCurrencyScreen::FindCurrencyScreen();
	}
	static void _ShowUpdateRateScreen() {
		clsUpdateRateScreen::UpdateRateScreen();
	}
	static void _ShowCurrencyCalculaterScreen() {
		clsCurrencyCalculaterScreen::CurrencyCalculaterScreen();
	}
	/*static void ShowCurrencyMainScreen();*/
	static void _GoBackToCurrencyMainMenu() {
		cout << "Press any key to go back to Currency Main Screen ..";
		system("pause>0");
		system("cls");
		ShowCurrencyMainScreen();
	}
	enum enOption{eList=1,eFind,eUpdate,eCalculater,eMainMenue};
	static void _PerformCurrencyMainMenuOption(enOption Choice) {
		switch (Choice) {
		case enOption::eList:
			system("cls");
			_ShowCurrenciesListScreen();
			_GoBackToCurrencyMainMenu();
			break;
		case enOption::eFind:
			system("cls");
			_ShowFindCurrencyScreen();
			_GoBackToCurrencyMainMenu();
			break;
		case enOption::eUpdate:
			system("cls");
			_ShowUpdateRateScreen();
			_GoBackToCurrencyMainMenu();
			break;
		case enOption::eCalculater:
			system("cls");
			_ShowCurrencyCalculaterScreen();
			_GoBackToCurrencyMainMenu();
			break;
		case enOption::eMainMenue:
			system("cls");
			break;
		}
	}
public :
	static void ShowCurrencyMainScreen() {
		_DrawHeader("Currency Main Screen","Currency Exchange Menue");
		_DrawCurrencyMainScreen();
		_PerformCurrencyMainMenuOption(enOption(_ReadChoice()));
	}
};

