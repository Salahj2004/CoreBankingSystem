#pragma once
#include "clsScreen.h";
#include <iostream>
#include "clsBankClient.h";
#include "clsMainMenuScreen.h";
#include "clsInputValidate.h";
using namespace std;

class clsUpdateClientScreen: protected clsScreen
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
	static void UpdateClientScreen() {
        if (!CheckAccessRights(clsUser::enPerm::pUpdateClient)) {
            return;
        }
		_DrawHeader("Update Client Screen");
        string AccountNumber;
        do {
            AccountNumber = clsInputValidate::ReadString("Enter a valid Account Number :");
        } while (!clsBankClient::IsExists(AccountNumber));
        clsBankClient Client = clsBankClient::Find(AccountNumber);
        _PrintClient(Client);
        _ReadClientData(Client);
        clsBankClient::enSave SaveResult;
        SaveResult = Client.Save();
        switch (SaveResult) {
        case(clsBankClient::enSave::svSucceeded):
            cout << "Client Updated successfully -)\n";
            _PrintClient(Client);
            break;
        case(clsBankClient::enSave::svFailedEmpty):
            cout << "Update was Failed because Client date was empty\n";
            break;
        }
	}
};

