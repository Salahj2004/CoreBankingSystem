#pragma once
#include "clsScreen.h";
#include <iostream>
#include "clsUser.h";
#include <iomanip>
#include "clsInputValidate.h";

using namespace std;

class clsFindUserScreen : protected clsScreen
{
private:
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
public:
	static void FindUserScreen() {
		string UserName;
		do {
			UserName = clsInputValidate::ReadString("Please Enter a User Name that exists :");
		} while (!clsUser::IsUserExist(UserName));
		clsUser u = clsUser::Find(UserName);
		_PrintUser(u);
	}
};

