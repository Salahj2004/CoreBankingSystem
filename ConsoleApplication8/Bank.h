#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <iterator>
#include <fstream>
#include "inputs.h";
#include <cmath>;
#include <iomanip>
#include "String.h";

using namespace std;

namespace Bank {
    struct stClient {
        string AccountNumber;
        string PinCode;
        string Name;
        string Phone;
        float Balance;
        bool DeletionMark = false;
        bool UpdatingMark = false;
    }; const string ClientsFileName = "Clients.txt";
    void PrintClientData(stClient client) {
        cout << client.AccountNumber << endl << client.PinCode << endl << client.Name << endl;
        cout << client.Phone << endl << client.Balance << endl;
    }
    void AddLineToFile(string FileName, string line) {
        fstream MyFile;
        MyFile.open(FileName, ios::out | ios::app);
        if (MyFile.is_open()) {
            MyFile << line << endl;
            MyFile.close();
        }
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
    
    stClient ReadClientData() {
        stClient client;
        cout << "Account Number :\n";
        getline(cin >> ws, client.AccountNumber);
        client.PinCode = inputs::ReadString("Pin Code :");
        client.Name = inputs::ReadString("Name :");
        client.Phone = inputs::ReadString("Phone number :");
        client.Balance = inputs::Read("Balance :");
        return client;
    }
    void AddClient() {
        stClient Client;
        Client = ReadClientData();
        AddLineToFile(ClientsFileName,ConvertRecordToLine(Client) );
    }
    void AddClients() {
        char Answer = 'y';
        do {
            AddClient();
            cout << "\nDo you want to add more clients ?\n";
            cin >> Answer;
            system("cls");
        } while (tolower(Answer) == 'y');
    }
    vector <string> SplitString(string text, string seper) {
        vector <string> vWords;
        short pos = 0;
        string word;
        while ((pos = text.find(seper)) != std::string::npos) {
            word = text.substr(0, pos);
            if (word != "") {
                vWords.push_back(word);
            }
            text.erase(0, pos + seper.length());
        }if (text != seper)
            vWords.push_back(text);
        return vWords;
    }
    stClient ConvertLineToRecord(string Line, string seper) {
        stClient Client;
        vector <string> vClient;
        vClient = SplitString(Line, seper);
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
                Client = ConvertLineToRecord(line,"##");
                vClients.push_back(Client);
            }
            MyFile.close();
        }return vClients;
    }
    void ShowClient(stClient Client) {
       std::cout << setw(17) << Client.AccountNumber << "|" << setw(14) << Client.PinCode << "|" << setw(15) << Client.Name;
       std::cout << "|" << setw(20) << Client.Phone << "|" << setw(6) << Client.Balance << "|" << endl << endl;
       std::cout << "----------------------------------------------------------------------\n\n";
    }
    void ShowClients() {
        vector <stClient> vClients = AddFileDataToVector(ClientsFileName);
       std::cout << setw(40) << "Client List (" << vClients.size() << ")\n\n";
       std::cout << "----------------------------------------------------------------------\n\n";
       std::cout << setw(17) << "Account Number |" << setw(14) << "Pin Code |" << setw(15) << "Client Name |";
       std::cout << setw(20) << "Phone |" << setw(11) << "Balance |\n\n";
        
       for (stClient Client : vClients)
       {
           ShowClient(Client);
           cout << endl;
       }
        cout <<
            "\n_______________________________________________________";
        cout << "_________________________________________\n" << endl;
    }

    
    void PrintClientCard(stClient Client) {
        cout << "\nThe following are the client details:\n";
        cout << "-----------------------------------";
        cout << "\nAccout Number: " << Client.AccountNumber;
        cout << "\nPin Code : " << Client.PinCode;
        cout << "\nName : " << Client.Name;
        cout << "\nPhone : " << Client.Phone;
        cout << "\nAccount Balance: " << Client.Balance;
        cout << "\n-----------------------------------\n";
    }
    bool FindClientByAccountNum(vector <stClient> vClients, string AccountNum, stClient& Client) {

        for (stClient C : vClients) {
            if (C.AccountNumber == AccountNum) {
                Client = C;
                return true;
            }
        }return false;
    }
    bool MarkClientToDelete(vector <stClient>& vClients, string AccountNum) {
        for (stClient& C : vClients) {
            if (C.AccountNumber == AccountNum) {
                C.DeletionMark = true;
                return true;
            }
        }return false;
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
    void DeleteClientByAccountNum(vector <stClient>& vClients, string AccountNum) {
        stClient Client;
        cout << "enter account number ?\n";
        cin >> AccountNum;
        if (FindClientByAccountNum(vClients, AccountNum, Client)) {
            char Answer = 'y';
            PrintClientCard(Client);
            cout << "\nAre you sure you want to delete this client ?\n";
            cin >> Answer;
            if (tolower(Answer) == 'y') {
                MarkClientToDelete(vClients, AccountNum);
                UploadVectorDataToFile(ClientsFileName, vClients);
                cout << "Deleted succussfully\n";
            }
        }
        else {
            cout << "Client with this Account Number not found\n";
        }
    }
    bool UpdateClientByAccountNum(vector <stClient>& vClients, string AccountNum) {
        stClient Client;
        cout << "enter account number ?\n";
        cin >> AccountNum;
        if (FindClientByAccountNum(vClients, AccountNum, Client)) {
            PrintClientCard(Client);
            char Answer = 'y';
            cout << "Do you want to update this client ?\n";
            cin >> Answer;
            if (tolower(Answer) == 'y') {
                for (stClient& C : vClients) {
                    if (C.AccountNumber == AccountNum) {
                        C = ReadClientData();
                        break;
                    }
                }UploadVectorDataToFile(ClientsFileName, vClients);
                cout << "Client updated successfully";
                return true;
            }
        }
        else {
            cout << "Clinet with " << AccountNum << " not found\n";
            return false;
        }
    }


    enum enChoice { Show = 1, Add, Delete, Update, Find, Transactions, Exit };
    enum enTChoice { Deposit = 1, Withdraw, TotalBalances, MainMenu };
    void ShowMainMenu();
    int ReadChoice() {
        int Choice;
        do {
            cout << "Choose what do you want to do ? [1 to 6]  ";
            cin >> Choice;
        } while (Choice > 7 || Choice < 1);
        return Choice;
    }
    void AddClientsScreen() {
        cout << "--------------------------------------\n\n";
        cout << "        Add New Client Screen         \n\n";
        cout << "--------------------------------------\n\n";
        cout << "Adding New Client :\n\n";
        AddClients();
    }
    void DeleteClientScreen() {
        cout << "--------------------------------------\n\n";
        cout << "        Delete Client Screen        \n\n";
        cout << "--------------------------------------\n\n";
        /*vector <stClient> vClients;
        string AccountNumber;
        DeleteClientByAccountNum(vClients, AccountNumber);*/
    }
    void UpdateClientScreen() {
        cout << "--------------------------------------\n\n";
        cout << "       Update Client info Screen       \n\n";
        cout << "--------------------------------------\n\n";
        /*vector <stClient> vClients;
        string AccountNumber;
        UpdateClientByAccountNum(vClients, AccountNumber);*/
    }
    void FindScreen() {
        cout << "--------------------------------------\n\n";
        cout << "         Find Client Screen          \n\n";
        cout << "--------------------------------------\n\n"; 
        vector <stClient> vClients = AddFileDataToVector(ClientsFileName);
        string AccountNum = inputs::ReadString("enter account Number to find\n");
        stClient Client;
        if (FindClientByAccountNum(vClients, AccountNum, Client))
            PrintClientCard(Client);
        else
            cout << "Clients with [" << AccountNum << "] not found\n";
    }
    void ShowTransactionsMenu();
    void ExitScreen() {
        
            cout << "--------------------------------------\n\n";
            cout << "          Program Ends :-)           \n\n";
            cout << "--------------------------------------\n\n";
        
    }
    void DepositScreen() {
        cout << "--------------------------------------\n\n";
        cout << "           Deposit Screen           \n\n";
        cout << "--------------------------------------\n\n";
    }
    void BalancesScreen() {
        cout << "--------------------------------------\n\n";
        cout << "         Balances List Screen         \n\n";
        cout << "--------------------------------------\n\n";
    }
    void WithdrawScreen() {
        cout << "--------------------------------------\n\n";
        cout << "           Withdraw Screen           \n\n";
        cout << "--------------------------------------\n\n";
    }
    short ReadTChoice() {
        short TChoice;
        do {
            TChoice = inputs::Read("Choose what do you want to do ?");
        } while (TChoice < 1 || TChoice>4);
        return TChoice;
    }
    bool AskifSure() {
        char Answer = inputs::ReadChar("Are you sure ?");
        return (tolower(Answer) == 'y');
    }
    bool CheckBalance(stClient Client, float Amount) {
        return ((Client.Balance + Amount) >= 0);
    }
    void DepositClientByAccountNum(vector <stClient>& vClients, float Amount, string AccountNum) {
        for (stClient& C : vClients) {
            if (C.AccountNumber == AccountNum) {
                C.Balance += Amount;
                UploadVectorDataToFile(ClientsFileName, vClients);
                cout << "Done Successfully  ";
                cout << C.Balance << endl;
                break;
            }
        }
    }
    void Deposite() {
        vector <stClient> vClients = AddFileDataToVector(ClientsFileName);
        string AccountNum;
        cout << "enter account number ?\n";
        cin >> AccountNum;
        stClient Client;
        if (FindClientByAccountNum(vClients, AccountNum, Client)) {
            PrintClientCard(Client);
            if (AskifSure()) {
                float Amount = inputs::ReadFloat("enter deposit amount ?");
                DepositClientByAccountNum(vClients, Amount, AccountNum);
            }
        }
        else {
            cout << "Clinet with " << AccountNum << " not found\n";
        }
    }
    void WithDraw() {
        vector <stClient> vClients = AddFileDataToVector(ClientsFileName);
        string AccountNum;
        cout << "enter account number ?\n";
        cin >> AccountNum;
        stClient Client;
        if (FindClientByAccountNum(vClients, AccountNum, Client)) {
            PrintClientCard(Client);
            if (AskifSure()) {
                float Amount = inputs::ReadFloat("enter withdraw amount ?");
                if (CheckBalance(Client, Amount * -1))
                    DepositClientByAccountNum(vClients, Amount * -1, AccountNum);
                else {
                    do {
                        cout << "Balance is not enough . You can withdraw up to \n" << Client.Balance;
                        Amount = inputs::ReadFloat("enter another amount ?");
                    } while (!CheckBalance(Client, Amount * -1));
                }
            }
        }
        else {
            cout << "Client with " << AccountNum << " not found\n";
        }
    }
    void TotalBalance() {
        vector <stClient> vClients = AddFileDataToVector(ClientsFileName);
        float Total = 0;
        ShowClients();
        for (stClient& C : vClients) {
            Total += C.Balance;
        }cout << Total << endl << endl;
    }
    void GoBackToTransactionsMenu() {
        cout << "press any key to go back to transactions menu\n";
        system("pause>0");
        system("cls");
        ShowTransactionsMenu();
    }
    void GoBackToMainMenu() {
        cout << "\nPress any key to go back to Main Menu...\n";
        system("pause>0");
        system("cls");
        ShowMainMenu();
    }
    void PerformTransactions() {
        enTChoice TChoice = (enTChoice)ReadTChoice();
        string AccountNum;
        switch (TChoice) {
        case(enTChoice::Deposit):
            DepositScreen();
            Deposite();
            GoBackToTransactionsMenu();
            break;
        case(enTChoice::Withdraw):
            WithdrawScreen();
            WithDraw();
            GoBackToTransactionsMenu();
            break;
        case(enTChoice::TotalBalances):
            BalancesScreen();
            TotalBalance();
            GoBackToTransactionsMenu();
            break;
        default:
            GoBackToMainMenu();
        }
    }
    void ShowTransactionsMenu() {
        cout << "--------------------------------------\n\n";
        cout << "       Transactions Menu Screen        \n\n";
        cout << "--------------------------------------\n\n";
        cout << "[1] Deposit.\n";
        cout << "[2] Withdraw.\n";
        cout << "[3] Total Balances.\n";
        cout << "[4] Main Menu.\n";
        PerformTransactions();
    }
    void PerformMainMenuOption(enChoice Choice) {
        stClient Client;
        vector <stClient> vClients = AddFileDataToVector(ClientsFileName);
        string AccountNum;
        switch (Choice) {
        case(enChoice::Show):
            system("cls");
            ShowClients();
            GoBackToMainMenu();
            break;
        case(enChoice::Add):
            system("cls");
            AddClientsScreen();
            AddClients();
            GoBackToMainMenu();
            break;
        case(enChoice::Delete):
            system("cls");
            DeleteClientScreen();
            DeleteClientByAccountNum(vClients, AccountNum);
            GoBackToMainMenu();
            break;
        case(enChoice::Update):
            system("cls");
            UpdateClientScreen();
            UpdateClientByAccountNum(vClients, AccountNum);
            GoBackToMainMenu();
            break;
        case(enChoice::Find):
            system("cls");
            FindScreen();
            /*FindClientByAccountNum(vClients, AccountNum, Client);
            PrintClientCard(Client);*/
            GoBackToMainMenu();
            break;
        case(enChoice::Transactions):
            system("cls");
            ShowTransactionsMenu();
            PerformTransactions();
            break;
        default:
            system("cls");
            ExitScreen();
            break;
        }
    }
    void ShowMainMenu() {
        cout << "--------------------------------------\n\n";
        cout << "         Main Menu Screen           \n\n";
        cout << "--------------------------------------\n\n";
        cout << "[1] Show Client List.\n";
        cout << "[2] Add New Client.\n";
        cout << "[3] Delete Client.\n";
        cout << "[4] Update Client info.\n";
        cout << "[5] Find Client.\n";
        cout << "[6] Transactions.\n";
        cout << "[7] Exit.\n";
        PerformMainMenuOption((enChoice)ReadChoice());
    }
    
}
