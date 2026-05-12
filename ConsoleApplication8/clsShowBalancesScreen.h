#pragma once
#include "clsScreen.h";
#include <iostream>
#include "clsBankClient.h";
#include "clsMainMenuScreen.h";
#include "clsInputValidate.h";
#include <string>;
using namespace std;

class clsShowBalancesScreen :protected clsScreen
{
private :
	static void _PrintClientRecordLine(clsBankClient Client) {
		cout << "| " << setw(15) << left << Client.AccountNumber();
		cout << "| " << setw(40) << left << Client.FirstName;
		cout << "| " << setw(12) << left << Client.AccountBalance;
	}
public :
	static void ShowBalancesScreen() {
		vector <clsBankClient> vClients = clsBankClient::GetClientList();
		_DrawHeader("Show Balances Screen", "Client(s) ["+to_string(vClients.size())+"] ");
		if (vClients.size() > 0) {
			cout << "-------------------------------------------------------------";
			cout << "-------------------------\n" << endl;
			cout << "| " << left << setw(15) << "Account Number";
			cout << "| " << left << setw(40) << "Client Name";
			cout << "| " << left << setw(12) << "Balance";
			cout << "\n-------------------------------------------------------------";
			cout << "-------------------------\n" << endl;
			double TotalBal = 0;
			for (clsBankClient c : vClients) {
				TotalBal += c.AccountBalance;
				_PrintClientRecordLine(c);
				cout << "\n" << endl;
			}cout <<setw(55)<<right<<"Total balances = " << TotalBal << endl<<endl;
		}
		else
			cout << "There arent Available Clients :(\n";
	}
};

