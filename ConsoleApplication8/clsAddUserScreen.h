#pragma once
#include "clsScreen.h";
#include <iostream>
#include "clsUser.h";
#include <iomanip>
#include "clsInputValidate.h";
#include "inputs.h";

using namespace std;

class clsAddUserScreen : protected clsScreen
{
private :
	static int _ReadPermissions() {
		int Permissions=0;
		char Answer = 'y';
		cout << "Do you want to give this user full access ?\n";
		cin >> Answer;
		if (tolower(Answer) == 'y')
			Permissions += clsUser::enPerm::eAll;
		else {
			cout << "Do you want to give access to :\n";
			 Answer = inputs::ReadChar("List Clients ?");
			if (tolower(Answer) == 'y')
				Permissions += clsUser::enPerm::pListClients;
			 Answer = inputs::ReadChar("Add Clients ?");
			if (tolower(Answer) == 'y')
				Permissions += clsUser::enPerm::pAddNewClient;
			 Answer = inputs::ReadChar("Delete Clients ?");
			if (tolower(Answer) == 'y')
				Permissions += clsUser::enPerm::pDeleteClient;
			 Answer = inputs::ReadChar("Update Clients ?");
			if (tolower(Answer) == 'y')
				Permissions += clsUser::enPerm::pUpdateClient;
			 Answer = inputs::ReadChar("Find Clients ?");
			if (tolower(Answer) == 'y')
				Permissions += clsUser::enPerm::pFindClient;
			 Answer = inputs::ReadChar("Transactions ?");
			if (tolower(Answer) == 'y')
				Permissions += clsUser::enPerm::pTransactions;
			 Answer = inputs::ReadChar("Manage Users ?");
			if (tolower(Answer) == 'y')
				Permissions += clsUser::enPerm::pManageUsers;
			Answer = inputs::ReadChar("Login Register ?");
			if (tolower(Answer) == 'y')
				Permissions += clsUser::enPerm::pLoginRegister;
		}
		return Permissions;
	}
	static void _ReadUserData(clsUser &user) {
		user.Password= clsInputValidate::ReadString("Please Enter Password :");
		user.FirstName = clsInputValidate::ReadString("Please Enter First Name :");
		user.LastName = clsInputValidate::ReadString("Please Enter Last Name :");
		user.Phone = clsInputValidate::ReadString("Please Enter Phone :");
		user.Email = clsInputValidate::ReadString("Please Enter Email :");
		user.Permissions = _ReadPermissions();
	}
	static void _PrintUser(clsUser user) {
		cout << "\nUser Card       : ";
		cout << "\n_______________________";
		cout << "\nFirst Name            : " << user.FirstName;
		cout << "\nLast Name             : " << user.LastName;
		cout << "\nPhone                 : " << user.Phone;
		cout << "\nUser Name             : " << user.UserName;
		cout << "\nPassword              : " << user.Password;
		cout << "\nEmail                 : " << user.Email;
		cout << "\nPermissions           : " << user.Permissions;
		cout << "\n_______________________\n";
	}
public :
	static void AddUserScreen() {
		_DrawHeader("Add User Screen");
		string UserName;
		do {
			UserName = clsInputValidate::ReadString("Enter a User Name that does not exists  :");
		} while (clsUser::IsUserExist(UserName));
		clsUser u = clsUser::GetAddNewUserObject(UserName);
		_ReadUserData(u);
		if (u.Save() == clsUser::svSucceeded) {
			cout << "User Added succussfully :)\n";
			_PrintUser(u);
		}
		else
			cout << "User could not be added :(\n";
	}
};

