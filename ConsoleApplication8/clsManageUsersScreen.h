#pragma once
#include "clsScreen.h";
#include <iostream>
#include "clsBankClient.h";
#include "clsMainMenuScreen.h";
#include "clsInputValidate.h";
#include <string>
#include "clsListUsersScreen.h";
#include "clsAddUserScreen.h";
#include "clsDeleteUserScreen.h";
#include "clsUpdateUserScreen.h";
#include "clsFindUserScreen.h";
using namespace std;

class clsManageUsersScreen : protected clsScreen
{
private:
	static void _ShowManageUsersScreen() {
		_DrawHeader("Manage Users Screen");
		cout << setw(37) << left << "" << "\t[1] List Users.\n";
		cout << setw(37) << left << "" << "\t[2] Add New User.\n";
		cout << setw(37) << left << "" << "\t[3] Delete User.\n";
		cout << setw(37) << left << "" << "\t[4] Update User.\n";
		cout << setw(37) << left << "" << "\t[5] Find User.\n";
		cout << setw(37) << left << "" << "\t[6] Main Menue.\n";
		cout << setw(37) << left << "" << "==================================\n";
	}
	enum enManageUsers{
		eListUsers = 1, eAddNewUser, eDeleteUser
		, eUpdateUser, eFindUser,eMainMenue};
	static short _ReadManageUsersOption() {
		cout << "\t\t\t\t\tPlease choose from [1] to [6] :\n";
		short Choice = clsInputValidate::ReadNumberBetween(1, 6);
		return  Choice;
	}
	static void _GoBackToManageUsersMenue() {
		cout << "Press Any key to go back to manage users menue ..";
		system("pause>0");
		system("cls");
		ShowManageUsers();
	}
	static void _ShowListUsersScreen() {
		clsUsersListScreen::ListUsersScreen();
	}
	static void _ShowAddNewUserScreen() {
		clsAddUserScreen::AddUserScreen();
	}
	static void _ShowDeleteUserScreen() {
		clsDeleteUserScreen::DeleteUserScreen();
	}
	static void _ShowUpdateUserScreen() {
		clsUpdateUserScreen::UpdateUserScreen();
	}
	static void _ShowFindUserScreen() {
		clsFindUserScreen::FindUserScreen();
	}
	static void _PerformManageUsersOption(enManageUsers Choice) {
		switch (Choice) {
		case enManageUsers::eListUsers:
			system("cls");
			_ShowListUsersScreen();
			_GoBackToManageUsersMenue();
			break;
		case enManageUsers::eAddNewUser:
			system("cls");
			_ShowAddNewUserScreen();
			_GoBackToManageUsersMenue();
			break;
		case enManageUsers::eDeleteUser:
			system("cls");
			_ShowDeleteUserScreen();
			_GoBackToManageUsersMenue();
			break;
		case enManageUsers::eUpdateUser:
			system("cls");
			_ShowUpdateUserScreen();
			_GoBackToManageUsersMenue();
			break;
		case enManageUsers::eFindUser:
			system("cls");
			_ShowFindUserScreen();
			_GoBackToManageUsersMenue();
			break;
		case enManageUsers::eMainMenue:
			system("cls");
			break;
		}
	}
public:
	static void ShowManageUsers() {
		system("cls");
		if (!CheckAccessRights(clsUser::enPerm::pManageUsers)) {
			return;
		}
		_ShowManageUsersScreen();
		_PerformManageUsersOption(enManageUsers(_ReadManageUsersOption()));
	}
};

