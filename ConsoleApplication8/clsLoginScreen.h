#pragma once
#include "clsScreen.h";
#include <iostream>
#include "clsUser.h";
#include <iomanip>
#include "clsInputValidate.h";
#include "inputs.h";
#include "clsMainMenuScreen.h";
#include "Global.h";

using namespace std;

class clsLoginScreen : protected clsScreen
{
private:
	static bool _Login() {
		bool LoginFailed = false;
		short Trials = 0;
		do {
			string UserName = clsInputValidate::ReadString("\n\t\t\t\tPlease Enter User Name :");
			string Pass = clsInputValidate::ReadString("\t\t\t\tPlease Enter Password");
			CurrentUser = clsUser::Find(UserName,Pass);
			LoginFailed = CurrentUser.IsEmpty();
			if (LoginFailed) {
				Trials++;
				cout << "\nInvalid UserName / Password !\n\nYou have "<<3-Trials<<" Trial(s) to login \n";
			}if (Trials >= 3) {
				cout << "You are blocked :(\n";
				cout << "press any key to exit ..";
				system("pause>0");
				return false;
			}
		} while (LoginFailed);
		CurrentUser.RegisterLogin();
	    clsMainMenuScreen::ShowMainMenu();
		return true;
	}
public :
	bool static LoginScreen() {
		_DrawHeader("Login Screen");
		return _Login();
	}
};

