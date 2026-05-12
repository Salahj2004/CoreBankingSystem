#pragma once
#include <iostream>
#include <string>
#include "clsScreen.h";
#include "clsInputValidate.h";
#include "clsMainMenuScreen.h";
#include "clsDepositeScreen.h";
#include "clsWithdrawScreen.h";
#include "clsShowBalancesScreen.h";
#include "clsTransferScreen.h";
#include "clsTransferRegisterScreen.h";
using namespace std;

class clsTransactionsMenu : protected clsScreen
{
private:
	enum enTrans{eDeposite=1,eWithdraw,eShowBalances,eTransfer,eTransferRegister,eMainMenu};
	static short _ReadTransOption() {
		short Choice = clsInputValidate::ReadNumberBetween(1,6);
		return Choice;
	}
	static void _ShowDepositeScreen() {
		clsDepositeScreen::DepositeScreen();
	}
	static void _ShowWithdrawScreen() {
		clsWithdrawScreen::WithdrawScreen();
	}
	static void _ShowBalancesScreen() {
		clsShowBalancesScreen::ShowBalancesScreen();
	}
	static void _ShowTransferScreen() {
		clsTransferScreen::TransferScreen();
	}
	static void _ShowTransferRegisterScreen() {
		clsTransferRegisterScreen::TransferRegisterScreen();
	}
	static void _GoBackToTransactionsMenu() {
		cout << "Press any key to go back to transactions menu ..\n";
		system("pause>0");
		system("cls");
		ShowTransactionsMenu();
	}
	static void _PerformTransactionsMenu(enTrans Choice) {
		switch (Choice) {
		case enTrans::eDeposite:
			system("cls");
			_ShowDepositeScreen();
			_GoBackToTransactionsMenu();
			break;
		case enTrans::eWithdraw:
			system("cls");
			_ShowWithdrawScreen();
			_GoBackToTransactionsMenu();
			break;
		case enTrans::eShowBalances:
			system("cls");
			_ShowBalancesScreen();
			_GoBackToTransactionsMenu();
			break;
		case enTrans::eTransfer:
			system("cls");
			_ShowTransferScreen();
			_GoBackToTransactionsMenu();
			break;
		case enTrans::eTransferRegister:
			system("cls");
			_ShowTransferRegisterScreen();
			_GoBackToTransactionsMenu();
			break;
		case enTrans::eMainMenu:
			system("cls");
			break;
		}
	}
public:
	static void ShowTransactionsMenu() {
		if (!CheckAccessRights(clsUser::enPerm::pTransactions)) {
			return;
		}
		cout << setw(37) << left << "" << "==================================\n";
		cout << setw(37) << left << "" << "\t\tMain Menue\n";
		cout << setw(37) << left << "" << "==================================\n";
		cout << setw(37) << left << "" << "\t[1] Deposit\n";
		cout << setw(37) << left << "" << "\t[2] Withdraw\n";
		cout << setw(37) << left << "" << "\t[3] Show Balances\n";
		cout << setw(37) << left << "" << "\t[4] Transfer\n";
		cout << setw(37) << left << "" << "\t[5] Transfer Register\n";
		cout << setw(37) << left << "" << "\t[6] Main Menu\n";
		_PerformTransactionsMenu(enTrans(_ReadTransOption()));
	}
};

