#pragma once
#include "clsScreen.h";
#include <iostream>
#include "clsUser.h";
#include <iomanip>
#include "clsInputValidate.h";

using namespace std;


class clsDeleteUserScreen : protected clsScreen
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
	static void DeleteUserScreen() {
		if (!CheckAccessRights(clsUser::enPerm::pAddNewClient)) {
			return;
		}
		_DrawHeader("Delete User Screen");
		string UserName;
		do {
			UserName = clsInputValidate::ReadString("Enter a User Name that exists :");
		} while (!clsUser::IsUserExist(UserName));
		clsUser u = clsUser::Find(UserName);
		_PrintUser(u);
		char Answer = 'y';
		cout << "\nAre you sure do you want to delete this user ?\n";
		cin >> Answer;
		if (tolower(Answer) == 'y') {
			u.Delete();
			if (u.Save()==clsUser::svSucceeded)
		        cout << "User Deleted successfully :)\n";
		}
		else
			cout << "User could not be deleted :(\n";
	}
};

