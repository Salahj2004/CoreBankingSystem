#pragma once
#pragma warning(disable : 4996);
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include "Bank.h";
#include "inputs.h";
#include "String.h";
#include "Atm.h";
#include "clsPerson.h";
#include "clsString.h";
#include "clsDate.h";
#include "Date.h";
#include "clsUtil.h";
#include "clsInputValidate.h";
#include "clsBankClient.h";
#include "clsMainMenuScreen.h";
#include "clsClientsListScreen.h";
#include "clsManageUsersScreen.h";
#include "clsUser.h";
#include <cmath>
#include "clsLoginScreen.h";
#include "Global.h";
#include "clsCurrency.h";
#include <stack>
#include <queue>
#include <map>
#include "clsDblLinkedList.h";
#include "clsMyQueue.h";
#include "clsMyStack.h";
#include "clsDynamicArray.h";
#include "clsMyQueueArr.h";
#include "clsMyStackArr.h";
#include "clsMyString.h"
#include "clsQueueLine.h"

using namespace std;

void ReadClientData(clsBankClient& Client) {
    Client.FirstName = clsInputValidate::ReadString("Please Enter First Name :");
    Client.PinCode = clsInputValidate::ReadString("Please Enter Pin Code :");
    Client.Phone = clsInputValidate::ReadString("Please Enter Phone :");
    Client.AccountBalance = inputs::ReadFloat("Please Enter Balance :");
}
void UpdateClient() {
    string AccountNumber;
    do {
        AccountNumber = clsInputValidate::ReadString("Enter a valid Account Number :");
    } while (!clsBankClient::IsExists(AccountNumber));
    clsBankClient Client = clsBankClient::Find(AccountNumber);
    Client.Print(Client);
    ReadClientData(Client);
    clsBankClient::enSave SaveResult;
    SaveResult = Client.Save();
    switch (SaveResult) {
    case(clsBankClient::enSave::svSucceeded):
        cout << "Client Updated successfully -)\n";
        Client.Print(Client);
        break;
    case(clsBankClient::enSave::svFailedEmpty):
        cout << "Update was Failed because Client date was empty\n";
        break;
    }
}
void AddNewClient() {
    string AccountNumber = "";
    do {
        AccountNumber = clsInputValidate::ReadString("Enter an Account Number that does not Exists :");
    } while (clsBankClient::IsExists(AccountNumber));
    clsBankClient NewClient = clsBankClient::GetAddNewClient(AccountNumber);
    ReadClientData(NewClient);
    clsBankClient::enSave SaveResult = NewClient.Save();
    switch (SaveResult) {
    case(clsBankClient::enSave::svSucceeded):
        cout << "Client Added successfully -)\n";
        NewClient.Print(NewClient);
        break;
    case(clsBankClient::enSave::svFailedEmpty):
        cout << "Add was Failed because Client date was empty\n";
        break;
    case(clsBankClient::enSave::svFailedExists):
        cout << "Add was Failed because Client already exists\n";
        break;
    }
}
void DeleteClient() {
    string AccountNumber;
    do {
        AccountNumber = inputs::ReadString("enter an Account Number that exists :");
    } while (!(clsBankClient::IsExists(AccountNumber)));
    clsBankClient Client = clsBankClient::Find(AccountNumber);
    Client.Print(Client);
    char Answer = 'n';
    cout << "Are you sure do you want to delete this client ?\n";
    cin >> Answer;
    if (tolower(Answer) == 'y') {
        if (Client.Delete(AccountNumber)) {
            cout << "Client deleted succussfully\n";
            Client.Print(Client);
        }
        else
            cout << "error ,Client was not deleted\n";
    }
}
void PrintClientRecordLine(clsBankClient Client) {
    cout << "| " << setw(15) << left << Client.AccountNumber();
    cout << "| " << setw(20) << left << Client.FirstName;
    cout << "| " << setw(12) << left << Client.Phone;
    cout << "| " << setw(10) << left << Client.PinCode;
    cout << "| " << setw(12) << left << Client.AccountBalance;
}
void ShowClientList() {
    vector <clsBankClient> vClients = clsBankClient::GetClientList();
    cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ") Clients";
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
            PrintClientRecordLine(c);
            cout << endl;
        }
    }cout << "\n------------------------------------------------------";
    cout << "--------------------------------------\n" << endl;
}
void PrintClientRecordBalanceLine(clsBankClient Client) {
    cout << "| " << setw(15) << left << Client.AccountNumber();
    cout << "| " << setw(40) << left << Client.FirstName;
    cout << "| " << setw(12) << left << Client.AccountBalance;
}
void ShowTotalBalances() {
    vector <clsBankClient> vClients = clsBankClient::GetClientList();
    cout << "\n\t\t\t\tTotal Balances (" << vClients.size() << ") Client(s)\n";
    cout << "-------------------------------------------------------------";
    cout << "-------------------------\n" << endl;
    cout << "| " << left << setw(15) << "Account Number";
    cout << "| " << left << setw(40) << "Client Name";
    cout << "| " << left << setw(12) << "Balance";
    cout << "\n-------------------------------------------------------------";
    cout << "-------------------------\n" << endl;
    float TotalBalances = clsBankClient::GetTotalBalances();
    if (vClients.empty())
        cout << "No Clients Available in the System!";
    else {
        for (clsBankClient c : vClients) {
            PrintClientRecordBalanceLine(c);
            cout << endl;
        }cout << "-------------------------------------------------------------";
        cout << "-------------------------\n" << endl;
        cout << "Total Balances = " << TotalBalances<<endl;
        cout << clsUtil::NumToText(TotalBalances);
    }
}
class Node {
public:
    int data;
    Node* next;
    Node* prev;
};
void InsertAtBeginning(Node*& head, int value) {
    Node* new_node = new Node();
    new_node->data = value;
    new_node->next = head;
    head = new_node;
}
void PrintList(Node* head) {
    while (head != NULL) {
        cout << head->data << endl;
        head = head->next;
    }cout << "\n";
}
Node* Find(Node* head, int num) {
    while (head != NULL) {
        if (head->data == num)
            return head;
        else
            head = head->next;
    }return NULL;
}
bool InsertAfter( Node* After,int value) {
    if (After) {
        Node* new_node = new Node();
        new_node->data = value;
        new_node->next = After->next;
        After->next = new_node;
        return true;
    }cout << "not found\n";
    return false;
}
void InsertAtEnd(Node*& head, int value) {
    Node* new_node = new Node();
    new_node->data = value;
    new_node->next = NULL;
    Node* Last = new Node();
    Last = head;
    while (Last->next != NULL) {
        Last = Last->next;
    }Last->next = new_node;
}
void DeleteNode(Node* &head,int value) {
    Node* Prev = head, * DelNode = head;
    if (head == NULL)
        return;
    if (DelNode->data == value) {
        head = DelNode->next;
        free(Prev);
        return;
    }
    while (DelNode !=NULL && DelNode->data != value) {
        Prev = DelNode;
        DelNode = DelNode->next;
    }if (DelNode == NULL) {
        cout << "not found\n";
        return;
    }Prev->next = DelNode->next;
    free(DelNode);
}
void DeleteFirstNode(Node*& head) {
    if (head == NULL)
        cout << "List is Empty :(\n";
    else {
        Node* DelNode = head;
        head = DelNode->next;
        free(DelNode);
    }
}
void DeleteLastNode(Node*& head) {
    if (head == NULL)
        cout << "List is Empty :(\n";
    else {
        Node* Last = head, * DelNode = head;
        while (DelNode->next != NULL) {
            Last = DelNode;
            DelNode = DelNode->next;
        }
         Last->next = DelNode->next;
         free(DelNode);
    }
}
void InsertAtBeginningD(Node*& head, int value) {
    Node* new_node = new Node();
    new_node->data = value;
    new_node->next = head;
    new_node->prev = NULL;
    head = new_node;
}
Node* FindNodeD(Node* head, int value) {
    while (head != NULL) {
        if (head->data == value)
            return head;
        head = head->next;
    }cout << "not found\n";
}
void InsertAfterD(Node* node, int value) {
    Node* new_node = new Node();
    new_node->data = value;
    new_node->next = node->next;
    new_node->prev = node;
    node->next = new_node;
}
void InsertAtEndD(Node*& head, int value) {
    Node* new_node = new Node();
    new_node->data = value;
    new_node->next = NULL;
    if (head == NULL) {
        new_node->prev = head;
        head = new_node;
        return;
    }
    Node* Last = head;
    while (Last->next != NULL)
        Last = Last->next;
    new_node->prev = Last;
    Last->next = new_node;
}
void DeleteNodeD(Node*& head, int value) {
    if (head == NULL)
        return;
    if (head->data == value) {
        head = head->next;
        return;
    }
    Node* DelNode = head;
    while (DelNode != NULL && DelNode->data != value)
        DelNode = DelNode->next;
    if (DelNode == NULL) {
        cout << value << " not found\n";
        return;
    }
    if(DelNode->next!=NULL)
        DelNode->next->prev = DelNode->prev;
    DelNode->prev->next = DelNode->next;
    free(DelNode);
}
void DeleteFirstNodeD(Node*& head) {
    if (head == NULL)
        return;
    if (head->next == NULL) {
        head = NULL;
        return;
    }head = head->next;
}








int main() {
    
    clsLoginScreen::LoginScreen();

    system("pause>0");

    return 0;
}
