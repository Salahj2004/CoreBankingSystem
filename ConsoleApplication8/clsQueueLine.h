#pragma once
#include <iostream>
#include "clsInputValidate.h"
#include <queue>
#include "clsDate.h"
#include <iomanip>
#include <stack>

using namespace std;

class clsQueueLine
{

private:
	string _Prefix;
	int _WaitTime;
	int _Num;

	struct stTicket {
		string Prefix;
		string DateTime;
		int WaitClients;
		int WaitTime;
	};
	queue <stTicket> qTickets;

public:
	int ServedClient = 0;
	clsQueueLine(string Prefix, int WaitTime) {
		_Prefix = Prefix;
		_WaitTime = WaitTime;
		 _Num = 0;
	}
	void ServeNextClient() {
		ServedClient++;
		qTickets.pop();
	}
	void IssueTicket() {
		stTicket Ticket;
		_Num++;
		Ticket.Prefix = to_string(_Num);
		Ticket.DateTime = clsDate::GetSystemDateTimeString();
		Ticket.WaitClients =qTickets.size() - ServedClient - 1;
		Ticket.WaitTime = _WaitTime * Ticket.WaitClients;
		qTickets.push(Ticket);
	}
	void PrintInfo() {
		cout << "\t\t\t\t _________________________________________";
		cout << "\n\n\t\t\t\t\t\t  Queue Info" ;
		cout << "\n\t\t\t\t _________________________________________\n";
		cout << "\n\n\t\t\t\t\t   Prefix          = " << _Prefix;
		cout << "\n\n\t\t\t\t\t   Total Tickets   = " << _Num;
		cout << "\n\n\t\t\t\t\t   Served Clients  = " << ServedClient;
		cout << "\n\n\t\t\t\t\t   Waiting Clients = " << _Num - ServedClient;
		cout << "\n\n\t\t\t\t _________________________________________\n\n";
	}
	void PrintTicketsLineRL() {
		cout << "\t\t\t\t";
		queue <stTicket> temp = qTickets;
		while(!temp.empty()) {
			cout << _Prefix << temp.front().Prefix << " <--";
			temp.pop();
		}cout << endl;
	}
	void PrintTicketsLineLR() {
		cout << "\t\t\t\t";
		stack <stTicket> Stack;
		queue <stTicket> temp = qTickets;
		while (!temp.empty()) {
			Stack.push(temp.front());
			temp.pop();
		}
		while (!Stack.empty()) {
			cout << "--> " << _Prefix << Stack.top().Prefix;
			Stack.pop();
		}cout << endl;
	}
	void PrintTicket(stTicket Ticket) {
		cout << "\n\n\t\t\t-------------------------------";
		cout << "\n\n\t\t\t\t\t" << _Prefix << Ticket.Prefix;
		cout << "\n\n\t\t\t\t" << Ticket.DateTime;
		cout << "\n\n\t\t\tWaiting Clients = " << Ticket.WaitClients;
		cout << "\n\n\t\t\tServe Time = " << Ticket.WaitTime << " min";
		cout << "\n\n\t\t\t-------------------------------\n";
	}
	void PrintAllTickets() {
		cout << "\n\n\t\t\t\t---Tickets---";
		queue <stTicket> temp=qTickets;
		while(!temp.empty()) {
			PrintTicket(temp.front());
			temp.pop();
		}
	}

};

