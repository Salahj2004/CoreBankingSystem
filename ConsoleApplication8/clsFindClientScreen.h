#pragma once
#include "clsScreen.h";
#include <iostream>
#include "clsBankClient.h";
#include "clsMainMenuScreen.h";
#include "clsInputValidate.h";
using namespace std;

class clsFindClientScreen: protected clsScreen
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
public :
	static void FindClientScreen() {
		if (!CheckAccessRights(clsUser::enPerm::pFindClient)) {
			return;
		}
		_DrawHeader("Find Client Screen");
		string AccountNumber;
		do {
			AccountNumber=clsInputValidate::ReadString("Enter an Account Number that exists :");
		} while (!(clsBankClient::IsExists(AccountNumber)));
		clsBankClient c = clsBankClient::Find(AccountNumber);
		if (c.IsEmpty())
			cout << "Client not found \n";
		else
			cout << "Client Found :)\n";
		_PrintClient(c);
	}
};

