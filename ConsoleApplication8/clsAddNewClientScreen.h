#pragma once
#include "clsScreen.h";
#include <iostream>
#include "clsBankClient.h";
#include "clsMainMenuScreen.h";
#include "clsInputValidate.h";
using namespace std;

class clsAddNewClientScreen : protected clsScreen
{
private:
    static void _ReadClientData(clsBankClient& Client) {
        Client.FirstName = clsInputValidate::ReadString("Please Enter First Name :");
        Client.PinCode = clsInputValidate::ReadString("Please Enter Pin Code :");
        Client.Phone = clsInputValidate::ReadString("Please Enter Phone :");
        Client.AccountBalance = inputs::ReadFloat("Please Enter Balance :");
    }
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
	static void AddClientScreen() {
        if (!CheckAccessRights(clsUser::enPerm::pAddNewClient)) {
            return;
        }
		_DrawHeader("Add New Client Screen");
        string AccountNumber = "";
        do {
            AccountNumber = clsInputValidate::ReadString("Enter an Account Number that does not Exists :");
        } while (clsBankClient::IsExists(AccountNumber));
        clsBankClient NewClient = clsBankClient::GetAddNewClient(AccountNumber);
        _ReadClientData(NewClient);
        clsBankClient::enSave SaveResult = NewClient.Save();
        switch (SaveResult) {
        case(clsBankClient::enSave::svSucceeded):
            cout << "Client Added successfully -)\n";
            _PrintClient(NewClient);
            break;
        case(clsBankClient::enSave::svFailedEmpty):
            cout << "Add was Failed because Client date was empty\n";
            break;
        case(clsBankClient::enSave::svFailedExists):
            cout << "Add was Failed because Client already exists\n";
            break;
        }
	}
};

