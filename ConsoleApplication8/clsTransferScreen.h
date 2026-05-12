#pragma once
#include "clsScreen.h";
#include <iostream>
#include "clsBankClient.h";
#include "clsMainMenuScreen.h";
#include "clsInputValidate.h";
#include <string>;
#include "cGlobal.h";
using namespace std;

class clsTransferScreen : protected clsScreen
{
public :
	static void TransferScreen(){
		_DrawHeader("Transfer Screen");
		string FromAccountNum = clsInputValidate::ReadString("Enter an Account Number to transfer From ?");
		while (!clsBankClient::IsExists(FromAccountNum)) {
			FromAccountNum = clsInputValidate::ReadString("Invalid Account Number , please enter another one ?");
		}
		clsBankClient FromClient = clsBankClient::Find(FromAccountNum);
		FromClient.Print(FromClient);
		string ToAccountNum = clsInputValidate::ReadString("Enter an Account Number to transfer To ?");
		while (!clsBankClient::IsExists(ToAccountNum)) {
			ToAccountNum = clsInputValidate::ReadString("Invalid Account Number , please enter another one ?");
		}
		clsBankClient ToClient = clsBankClient::Find(ToAccountNum);
		ToClient.Print(ToClient);
		double TransAmount = clsInputValidate::ReadNumberBetween<double>(0, FromClient.AccountBalance, "Amount Exceeds Account Balance !");
		char Answer = clsInputValidate::ReadChar("Are you sure do you want to Transfer this amount ?");
		if (tolower(Answer) == 'y') {
			FromClient.Transfer(TransAmount, ToClient);
			cout << "Transfered successfully :)\n";
			FromClient.Print(FromClient);
			ToClient.Print(ToClient);
		}
	}
};

