#pragma once
#include "clsScreen.h";
#include <iostream>
#include "clsBankClient.h";
#include "clsMainMenuScreen.h";
using namespace std;

class clsClientsListScreen : protected clsScreen
{
private:
    static void _PrintClientRecordLine(clsBankClient Client) {
        cout << "| " << setw(15) << left << Client.AccountNumber();
        cout << "| " << setw(20) << left << Client.FirstName;
        cout << "| " << setw(12) << left << Client.Phone;
        cout << "| " << setw(10) << left << Client.PinCode;
        cout << "| " << setw(12) << left << Client.AccountBalance;
    }
public:
    static void ShowClientsList() {
        if (!CheckAccessRights(clsUser::enPerm::pListClients)) {
            return;
        }
        vector <clsBankClient> vClients = clsBankClient::GetClientList();
        _DrawHeader("Client List", "Clients [" + to_string(vClients.size()) + "] ");
        /*cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ") Clients";*/
        cout << "\n---------------------------------------------------------------";
        cout << "-----------------------------------------\n" << endl;
        cout << "| " << left << setw(15) << "Account Number";
        cout << "| " << left << setw(20) << "Client Name";
        cout << "| " << left << setw(12) << "Phone";
        cout << "| " << left << setw(10) << "Pin Code";
        cout << "| " << left << setw(12) << "Balance";
        cout << "\n--------------------------------------------------------------";
        cout << "----------------------------------------\n";
        if (vClients.empty())
            cout << "\n\t\t\t\tNo Clients Available in the System!";
        else {
            for (clsBankClient c : vClients) {
                _PrintClientRecordLine(c);
                cout << endl;
            }
        }cout << "\n------------------------------------------------------";
        cout << "--------------------------------------\n" << endl;
    }
};

