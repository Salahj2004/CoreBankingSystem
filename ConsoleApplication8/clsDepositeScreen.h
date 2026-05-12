#pragma once
#include "clsScreen.h";
#include <iostream>
#include "clsBankClient.h";
#include "clsMainMenuScreen.h";
#include "clsInputValidate.h";
#include <string>;
using namespace std;

class clsDepositeScreen : protected clsScreen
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
	static void DepositeScreen() {
        _DrawHeader("Deposite Screen");
        string AccountNumber;
        do {
            AccountNumber = clsInputValidate::ReadString("Enter an Account Number that exists :");
        } while (!(clsBankClient::IsExists(AccountNumber)));
        clsBankClient c = clsBankClient::Find(AccountNumber);
        _PrintClient(c);
        char Ans = 'n';
        cout << "\nAre you sure do you want to deposite this account ?\n";
        cin >> Ans;
        if (tolower(Ans) == 'y') {
            double amount = clsInputValidate::ReadNumber<double>("Enter an ammount :");
            c.Deposite(amount);
            cout << "Amount deposited successfully :)\n";
            cout << c.AccountBalance<<endl;
        }
        else
            cout << "Deposite failed :(\n";
	}
};

