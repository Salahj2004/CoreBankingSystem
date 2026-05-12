#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include "Bank.h";
#include "inputs.h";
#include "String.h";
using namespace std;

namespace Atm {

    struct stClient {
        string AccountNumber;
        string PinCode;
        string Name;
        string Phone;
        float Balance;
        bool DeletionMark = false;
        bool UpdatingMark = false;
    }; const string ClientsFileName = "Clients.txt";

    // ATM SYSTEM PROJECT


    enum enAtm { QuickW = 1, NormalW, DepositA, CheckBal, LogoutA };
    int Arr[8] = { 20,50,100,200,400,600,800,1000 };

    string AccountNum;
    stClient Client;

    short ReadChoice() {
        short choice;
        do {
            cout << "Choose what do you want to do? [1 to 5]?\n";
            cin >> choice;
        } while (choice < 1 || choice>5);
        return choice;
    }
    bool AmountExceedsBal(float Bal, float Amount) {
        return (Bal - Amount < 0);
    }
    int ReadQuickAmount(int Arr[8]) {
        int Amount;
        do {
            cout << "\nChoose what to withdraw from [1] to [8] ?\n";
            cin >> Amount;
        } while (Amount < 1 || Amount>8);
        return Arr[Amount - 1];
    }
    void ShowBal(stClient Client) {
        cout << "Your balance is \n" << Client.Balance;
    }
    void ShowBalByAccountNum(vector <stClient> vClients, string AccountNum) {
        for (stClient& c : vClients) {
            if (c.AccountNumber == AccountNum) {
                cout << "Your balance is : " << c.Balance;
                return;
            }
        }cout << "Client Not Found\n";
    }
    bool FindClientByAccountNum(vector <stClient> vClients, string AccountNum, stClient& Client) {

        for (stClient C : vClients) {
            if (C.AccountNumber == AccountNum) {
                Client = C;
                return true;
            }
        }return false;
    }
    string ConvertRecordToLine(stClient client, string seper = "##") {
        string Line = "";
        Line += client.AccountNumber + seper;
        Line += (client.PinCode) + seper;
        Line += client.Name + seper;
        Line += (client.Phone) + seper;
        Line += to_string(client.Balance);
        return Line;
    }
    vector <stClient> UploadVectorDataToFile(string FileName, vector <stClient> vClients) {
        fstream MyFile;
        MyFile.open(FileName, ios::out);
        if (MyFile.is_open()) {
            string line;
            for (stClient C : vClients) {
                if (C.DeletionMark == false) {
                    line = ConvertRecordToLine(C);
                    MyFile << line << endl;
                }
            }
            MyFile.close();
        }return vClients;
    }
    stClient ConvertLineToRecord(string Line, string seper) {
        stClient Client;
        vector <string> vClient;
        vClient = String::SplitString(Line, seper);
        Client.AccountNumber = vClient[0];
        Client.PinCode = vClient[1];
        Client.Name = vClient[2];
        Client.Phone = vClient[3];
        Client.Balance = stod(vClient[4]);
        return Client;
    }
    vector <stClient> AddFileDataToVector(string FileName) {
        fstream MyFile;
        vector <stClient> vClients;
        MyFile.open(FileName, ios::in);
        if (MyFile.is_open()) {
            string line;
            stClient Client;
            while (getline(MyFile, line)) {
                Client = ConvertLineToRecord(line, "##");
                vClients.push_back(Client);
            }
            MyFile.close();
        }return vClients;
    }
    void QuickWithdraw(vector <stClient>& vClients, string AccountNum) {
        for (stClient& c : vClients) {
            if (c.AccountNumber == AccountNum) {
                ShowBal(c);
                int Amount = ReadQuickAmount(Arr);
                while (AmountExceedsBal(c.Balance, Amount)) {
                    cout << "The amount exceeds your balance, make another choice.\n";
                    cout << "Press Anykey to continue...\n";
                    system("pause>0");
                    Amount = ReadQuickAmount(Arr);
                }c.Balance = c.Balance - Amount;
                cout << "\nDone Successfully.";
                UploadVectorDataToFile(ClientsFileName, vClients);
                ShowBal(c);
                return;
            }
        }cout << "Client not Found\n";
    }
    float ReadNormalAmount(short mul = 5) {
        int Amount;
        do {
            cout << "Enter an amount multiple of " << mul << "'s ? ";
            cin >> Amount;
        } while (Amount % mul != 0);
        return Amount;
    }
    void NormalWithdraw(vector <stClient>& vClients, string AccountNum) {
        for (stClient& c : vClients) {
            if (c.AccountNumber == AccountNum) {
                ShowBal(c);
                int Amount = ReadNormalAmount();
                while (AmountExceedsBal(c.Balance, Amount)) {
                    cout << "The amount exceeds your balance, make another choice.\n";
                    system("pause>0");
                    cout << "Press Anykey to continue...";
                    Amount = ReadNormalAmount();
                }if (Bank::AskifSure()) {
                    c.Balance -= Amount;
                    cout << "Done Successfully.";
                    UploadVectorDataToFile(ClientsFileName, vClients);
                    ShowBal(c);
                    return;
                }
                else {
                    cout << "Press Anykey to continue...";
                    system("pause>0");
                    return;
                }
            }
        }cout << "Client not Found\n";
    }
    void DepositAtm(vector <stClient>& vClients, string AccountNum) {
        for (stClient& c : vClients) {
            if (c.AccountNumber == AccountNum) {
                float Amount = inputs::Read("enter a positive amount ?");
                if (Bank::AskifSure()) {
                    c.Balance += Amount;
                    cout << "\nDone Successfully. ";
                    UploadVectorDataToFile(ClientsFileName, vClients);
                    ShowBal(c);
                    return;
                }
                else {
                    cout << "Press Anykey to continue...";
                    system("pause>0");
                    return;
                }
            }
        }cout << "Client not Found\n";
    }
    string space = "------------------------------------------------\n";
    int len = space.length();

    void QuickWithdrawScreen() {
        cout << space << endl;
        cout << setw(len / 2) << "Quick Withdraw\n" << endl;
        cout << space << endl;
        int j = 0;
        for (int i = 0; i < 7; i++) {
            i = j;
            j = i + 1;
            cout << setw(len / 4) << "[" << i + 1 << "] " << Arr[i];
            cout << setw(len / 4) << "[" << j + 1 << "] " << Arr[i + 1] << endl;
            j++;
        }cout << setw(len / 4) << "\t   [9] Logout\n";
        cout << space << endl;
        vector <stClient> vClients = AddFileDataToVector(ClientsFileName);
        /*   string AccountNum = inputs::ReadString("Enter AccountNum");*/
        QuickWithdraw(vClients, AccountNum);
    }
    void NormalWithdrawScreen() {
        cout << space << endl;
        cout << setw(len / 2) << "Normal Withdraw\n" << endl;
        cout << space << endl;
        vector <stClient> vClients = AddFileDataToVector(ClientsFileName);
        /*   string AccountNum = inputs::ReadString("enter account Number");*/
        NormalWithdraw(vClients, AccountNum);
    }
    void DepositAScreen() {
        cout << space << endl;
        cout << setw(len / 2) << "Deposit ATM\n" << endl;
        cout << space << endl;
        vector <stClient> vClients = AddFileDataToVector(ClientsFileName);
        //string AccountNum = inputs::ReadString("enter account Number");
        DepositAtm(vClients, AccountNum);
    }
    void CheckBalanceScreen() {
        cout << space << endl;
        cout << setw(len / 2) << "Check Balance\n" << endl;
        cout << space << endl;
        vector <stClient> vClients = AddFileDataToVector(ClientsFileName);
        ShowBalByAccountNum(vClients, AccountNum);
    }
    void LoginScreen();
    void Login();
    void AtmMainMenu();
    void GoBackToAtmMainMenu() {
        system("pause>0");
        cout << "Press Any key to go back to main menu...";
        system("cls");
        AtmMainMenu();
    }
    void PerformAtmOptions(enAtm Choice) {
        switch (Choice) {
        case(enAtm::QuickW):
            system("cls");
            QuickWithdrawScreen();
            GoBackToAtmMainMenu();
            break;
        case(enAtm::NormalW):
            system("cls");
            NormalWithdrawScreen();
            GoBackToAtmMainMenu();
            break;
        case(enAtm::DepositA):
            system("cls");
            DepositAScreen();
            GoBackToAtmMainMenu();
            break;
        case(enAtm::CheckBal):
            system("cls");
            CheckBalanceScreen();
            GoBackToAtmMainMenu();
            break;
        case(enAtm::LogoutA):
            system("cls");
            LoginScreen();
            break;
        }
    }
    void AtmMainMenu() {
        cout << space << endl;
        cout << setw(len / 2) << "ATM Main Menu\n";
        cout << space << endl;
        cout << "[1] Quick Withdraw.\n[2] Normal Withdraw.\n[3] Deposit.\n[4] Check Balance.\n[5] Logout.\n";
        cout << space << endl;
        PerformAtmOptions((enAtm)ReadChoice());
    }
    bool Loadinfo(vector <stClient> vClients, string AccountNum, string Pass) {
        for (stClient c : vClients) {
            if (c.AccountNumber == AccountNum && c.PinCode == Pass)
                return true;
        }
        return false;
    }
    void Login() {
        vector <stClient> vClients = AddFileDataToVector(ClientsFileName);
        bool info = true;
        do {
            AccountNum = inputs::ReadString("enter Account Number :");
            string Pass = inputs::ReadString("enter Password :");
            info = Loadinfo(vClients, AccountNum, Pass);
            if (info == false)
                cout << "invalid Account Number/Pin Code !\n";
        } while (info == false);
        system("cls");
        AtmMainMenu();
    }
    void LoginScreen() {
        cout << space << endl;
        cout << setw(len / 2) << "Login Screen\n\n";
        cout << space << endl;
        Login();
    }
}
