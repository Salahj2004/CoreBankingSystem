#pragma once
#include "clsScreen.h";
#include <iostream>
#include "clsBankClient.h";
#include "clsMainMenuScreen.h";
#include "clsInputValidate.h";
#include <string>;
using namespace std;

class clsWithdrawScreen : protected clsScreen
{
private:
	static void _PrintClient(clsBankClient client) {
		cout << "\nClient Card    : ";
		cout << "\n_______________________";
		cout << "\nFirstName      : " << client.FirstName;
		cout << "\nPhone          : " << client.Phone;
		cout << "\nAccount Number : " << client.AccountNumber();
		cout << "\nPassword       : " << client.PinCode;
		cout << "\nBalance        : " << client.AccountBalance;
		cout << "\n_______________________\n";
	}
public:
	static void WithdrawScreen() {
		_DrawHeader("Withdraw Screen");
		string AccountNumber;
		do {
			AccountNumber = clsInputValidate::ReadString("Enter an Account Number that exists :");
		} while (!(clsBankClient::IsExists(AccountNumber)));
		clsBankClient c = clsBankClient::Find(AccountNumber);
		_PrintClient(c);
		char Ans = 'y';
		cout << "Are You sure do you want to deposit this client ?\n";
		cin >> Ans;
		if (tolower(Ans) == 'y') {
			double Amount = clsInputValidate::ReadNumberBetween<double>(0, c.AccountBalance, "the amount exceeds your balance !");
			c.Withdraw(Amount);
			cout << "Account Withdrawed succussfully :)\n";
		}
		else
			cout << "Withdraw failed :(\n";
	}
};

