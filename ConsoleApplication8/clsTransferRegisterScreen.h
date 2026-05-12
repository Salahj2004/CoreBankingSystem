#pragma once
#include "clsScreen.h";
#include <iostream>
#include "clsBankClient.h";
#include "clsMainMenuScreen.h";
#include "clsInputValidate.h";
#include <string>;
#include "Global.h";

using namespace std;

class clsTransferRegisterScreen : protected clsScreen
{
private:
	static void _PrintTransferRecord(clsBankClient::stTransfer t) {
		cout << setw(8) << left << "" << "| " << setw(20) << left << t.DateTime;
		cout << "| " << setw(15) << left << t.FromAccountNum;
		cout << "| " << setw(15) << left << t.ToAccountNum;
		cout << "| " << setw(6) << left << t.Amount;
		cout << "| " << setw(9) << left << t.FromBalance;
		cout << "| " << setw(15) << left << t.ToBalance;
		cout << "| " << setw(7) << left << t.UserName;
	}
public:
	static void TransferRegisterScreen() {
		vector <clsBankClient::stTransfer> vTransfers = clsBankClient::TransferList();
		_DrawHeader("Transfer Register Screen",to_string(vTransfers.size())+" Transfer(s)");
		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_________________________________________\n" << endl;

		cout << setw(8) << left << "" << "| " << left << setw(20) << "Date/Time";
		cout << "| " << left << setw(15) << "Source Account";
		cout << "| " << left << setw(15) << "Destination Account";
		cout << "| " << left << setw(6) << "Amount";
		cout << "| " << left << setw(9) << "Source Account Balance";
		cout << "| " << left << setw(15) << "Destination Account Balance";
		cout << "| " << left << setw(8) << "UserName";
		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_________________________________________\n" << endl;
		for (clsBankClient::stTransfer T : vTransfers) {
			_PrintTransferRecord(T);
			cout << "\n";
		}
	}
};

