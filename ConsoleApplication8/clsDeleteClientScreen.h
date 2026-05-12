#pragma once
#include "clsScreen.h";
#include <iostream>
#include "clsBankClient.h";
#include "clsMainMenuScreen.h";
#include "clsInputValidate.h";
using namespace std;

class clsDeleteClientScreen : protected clsScreen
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
	static void DeleteClientScreen() {
		if (!CheckAccessRights(clsUser::enPerm::pDeleteClient)) {
			return;
		}
		_DrawHeader("Delete Client Screen");
		string AccountNumber;
		do {
			AccountNumber = clsInputValidate::ReadString("enter an Account Number that exists :");
		} while (!(clsBankClient::IsExists(AccountNumber)));
		clsBankClient Client = clsBankClient::Find(AccountNumber);
	    _PrintClient(Client);
		char Ans = 'y';
		cout << "Are you sure do you want to delete this client ?";
		cin >> Ans;
		if (tolower(Ans) == 'y') {
			if (Client.Delete(AccountNumber)) {
				cout << "Deleted succussfully :)";
				_PrintClient(Client);
			}
			else
				cout << "client was not deleted\n";
		}
	}
};

