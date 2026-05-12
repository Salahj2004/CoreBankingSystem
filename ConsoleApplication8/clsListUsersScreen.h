#pragma once
#include "clsScreen.h";
#include <iostream>
#include "clsUser.h";
#include <iomanip>;

using namespace std;
class clsUsersListScreen : protected clsScreen
{
private:
	static void _PrintUser(clsUser user) {
		cout << "| " << setw(15) << left << user.UserName;
		cout << "| " << setw(20) << left << user.FirstName;
		cout << "| " << setw(20) << left << user.LastName;
		cout << "| " << setw(12) << left << user.Phone;
		cout << "| " << setw(10) << left << user.Password;
		cout << "| " << setw(20) << left << user.Email;
		cout << "| " << setw(10) << left << user.Permissions;
	}
public:
	static void ListUsersScreen() {
		vector <clsUser> vUsers = clsUser::GetUsersList();
		_DrawHeader("List Users Screen", "Users [" + to_string(vUsers.size()) + "] ");
		cout << "\n---------------------------------------------------------------";
		cout << "-----------------------------------------\n" << endl;
		cout << "| " << left << setw(15) << "User Name";
		cout << "| " << left << setw(20) << "First Name";
		cout << "| " << left << setw(20) << "Last Name";
		cout << "| " << left << setw(12) << "Phone";
		cout << "| " << left << setw(10) << "Password";
		cout << "| " << left << setw(20) << "Email";
		cout << "| " << setw(10) << left << "Permissions";
		cout << "\n--------------------------------------------------------------";
		cout << "----------------------------------------\n";
		if (vUsers.empty())
			cout << "no Users Available :(\n";
		else {
			for (clsUser u : vUsers) {
				_PrintUser(u);
				cout << "\n";
			}
		}
	}
};


