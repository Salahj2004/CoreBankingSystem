#pragma once
#include <iostream>
#include <string>
#include "clsDate.h";
#include "clsUser.h";
#include "Global.h";
using namespace std;

class clsScreen
{
protected:
	 static void _DrawHeader(string Title, string SubTitle = "") {
		cout << "\t\t\t\t _________________________________________";
		cout << "\n\n\t\t\t\t\t\t  " << Title;
		if (SubTitle != "")
			cout << "\n\t\t\t\t\t\t  " << SubTitle;
		cout << "\n\t\t\t\t _________________________________________\n";
		cout << "\n\t\t\t\t\t\t User : " << CurrentUser.UserName << endl;
		cout << "\t\t\t\t\t\t Date : " << clsDate::DateToString(clsDate::TodaysDate())<<endl<<"\n";
	}
	static bool CheckAccessRights(clsUser::enPerm Permission) {
		if (CurrentUser.CheckAccessPerm(Permission))
			return true;
		else {
			cout<<"Access Denied , Contact your Admin ...";
			return false;
		}
	}
	
};

