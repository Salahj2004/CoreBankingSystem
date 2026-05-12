#pragma once
#include <iostream>
#include <string>
#include "clsScreen.h";
#include "clsInputValidate.h";
#include "clsClientsListScreen.h";
#include "clsAddNewClientScreen.h";
#include "clsDeleteClientScreen.h";
#include "clsUpdateClientScreen.h";
#include "clsFindClientScreen.h";
#include "clsTransactionsMenu.h";
#include "clsManageUsersScreen.h";
#include "Global.h";
#include "clsLoginRegisterScreen.h";
#include "clsCurrencyMainScreen.h";
#include "clsCurrency.h";
using namespace std;

class clsMainMenuScreen: protected clsScreen
{
private:
	static void _ShowMainMenuScreen() {
		cout << setw(37) << left << "" << "==================================\n";
		cout << setw(37) << left << "" << "\t\tMain Menue\n";
		cout << setw(37) << left << "" << "==================================\n";
		cout << setw(37) << left << "" << "\t[1] Show Client List.\n";
		cout << setw(37) << left << "" << "\t[2] Add New Client.\n";
		cout << setw(37) << left << "" << "\t[3] Delete Client.\n";
		cout << setw(37) << left << "" << "\t[4] Update Client.\n";
		cout << setw(37) << left << "" << "\t[5] Find Client.\n";
		cout << setw(37) << left << "" << "\t[6] Transactions.\n";
		cout << setw(37) << left << "" << "\t[7] Manage Users.\n";
		cout << setw(37) << left << "" << "\t[8] Login Record.\n";
		cout << setw(37) << left << "" << "\t[9] Currency Exchange.\n";
		cout << setw(37) << left << "" << "\t[10] Exit.\n";
		cout << setw(37) << left << "" << "==================================\n";
	}
	enum enOption{
		eListClients=1,eAddNewClient,eDeleteClient
		,eUpdateClient,eFindClient,eTransactions,eManageUsers,
		eLoginRegister,eExchange,eExit};
	static short _ReadMainMenuOption() {
		cout << "\t\t\t\t\tPlease choose from [1] to [10] :\n";
		short Option = clsInputValidate::ReadNumberBetween(1, 10);
		return Option;
	}
	 /*void ShowMainMenu();*/
	static void _ShowListClients() {
		clsClientsListScreen::ShowClientsList();
	}
	static void _ShowAddNewClientScreen() {
		clsAddNewClientScreen::AddClientScreen();
	}
	static void _ShowDeleteClientScreen() {
		clsDeleteClientScreen::DeleteClientScreen();
	}
	static void _ShowUpdateClientScreen() {
		clsUpdateClientScreen::UpdateClientScreen();
	}
	static void _ShowFindClientScreen() {
		clsFindClientScreen::FindClientScreen();
	}
	static void _ShowTransactionsScreen() {
		clsTransactionsMenu::ShowTransactionsMenu();
	}
	static void _ShowManageUsersScreen() {
		clsManageUsersScreen::ShowManageUsers();
	}
	static void _ShowLoginRegisterScreen() {
		clsLoginRegisterScreen::LoginRegisterScreen();
	}
	static void _ShowCurrencyMainScreen() {
		clsCurrencyMainScreen::ShowCurrencyMainScreen();
	}
	static void _ShowLogoutScreen() {
		CurrentUser = clsUser::Find("", "");
	}
	static void _GoBackToMainMenu() {
		cout << setw(37) << left << "";
		cout << "\n\tPress any key to go back to main menu ..";
		system("pause>0");
		ShowMainMenu();
	}
	static void _PerformMainMenuOption(enOption Options) {
		switch (Options) {
		case enOption::eListClients:
			system("cls");
			_ShowListClients();
			_GoBackToMainMenu();
			break;
		case enOption::eAddNewClient:
			system("cls");
			_ShowAddNewClientScreen();
			_GoBackToMainMenu();
			break;
		case enOption::eDeleteClient:
			system("cls");
			_ShowDeleteClientScreen();
			_GoBackToMainMenu();
			break;
		case enOption::eUpdateClient:
			system("cls");
			_ShowUpdateClientScreen();
			_GoBackToMainMenu();
			break;
		case enOption::eFindClient:
			system("cls");
			_ShowFindClientScreen();
			_GoBackToMainMenu();
			break;
		case enOption::eTransactions:
			system("cls");
			_ShowTransactionsScreen();
			_GoBackToMainMenu();
			break;
		case enOption::eManageUsers:
			system("cls");
			_ShowManageUsersScreen();
			_GoBackToMainMenu();
			break;
		case enOption::eLoginRegister:
			system("cls");
			_ShowLoginRegisterScreen();
			_GoBackToMainMenu();
			break;
		case enOption::eExchange:
			system("cls");
			_ShowCurrencyMainScreen();
			_GoBackToMainMenu();
			break;
		case enOption::eExit:
			system("cls");
			_ShowLogoutScreen();
			break;
		}
	}
public:
	static void ShowMainMenu() {
		system("cls");
		_DrawHeader("Main Menu");
		_ShowMainMenuScreen();
		_PerformMainMenuOption(enOption(_ReadMainMenuOption()));
	}

};

