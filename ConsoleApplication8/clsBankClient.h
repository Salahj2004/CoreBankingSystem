#pragma once

#include <iostream>
#include <string>
#include <fstream>
#include "clsPerson.h";
#include "clsString.h";
#include "clsInputValidate.h";
#include <cmath>;
#include "Bank.h";
#include "Global.h";
#include "clsUtil.h";

class clsBankClient : public clsPerson
{
private:
	
	static string _ConvertRecordToLine(clsBankClient client, string seper = "##") {
		string Line = "";
		string Balance = to_string(client._AccountBalance);
		Line += client._AccountNumber + seper;
		Line += (client.PinCode) + seper;
		Line += client.GetFirstName() + seper;
		Line += (client.Phone) + seper;
		Line += Balance;
		return Line;
	}
	/*static clsBankClient _ConvertLineToRecord(string Line) {
		vector <string> vClients = Bank::SplitString(Line, "##");
		clsBankClient Client;
		Client._AccountNumber = vClients[0];
		Client._PinCode = vClients[1];
		Client._FirstName = vClients[2];
		Client._Phone = vClients[3];
		Client._AccountBalance = stof(vClients[4]);
		Client._Mode = enMode::UpdateMode;
		return Client;
	}*/
	static clsBankClient _ConvertLineToRecord(string Line) {
		vector<string> vClients = Bank::SplitString(Line, "##");

		if (vClients.size() < 5) {
			return GetEmptyClientObject();
		}

		clsBankClient Client;
		Client._AccountNumber = vClients[0];
		Client._PinCode = vClients[1];
		Client._FirstName = vClients[2];
		Client._Phone = vClients[3];
		Client._AccountBalance = stof(vClients[4]);
		Client._Mode = enMode::UpdateMode;

		return Client;
	}
	//static clsBankClient _ConvertLineToRecord(string Line) {
	//	vector<string> vClients = Bank::SplitString(Line, "##");
	//	if (vClients.size() != 5) {
	//		// Handle invalid line format
	//		return GetEmptyClientObject();
	//	}
	//	clsBankClient Client;
	//	Client._AccountNumber = vClients[0];
	//	Client._PinCode = vClients[1];
	//	Client._FirstName = vClients[2];
	//	Client._Phone = vClients[3];
	//	Client._AccountBalance = stof(vClients[4]);
	//	Client._Mode = enMode::UpdateMode;
	//	return Client;
	//}
	static clsBankClient GetEmptyClientObject() {
		return clsBankClient("", "", "", "", 0, enMode::EmptyMode);
	}
	enum enMode { EmptyMode = 0, UpdateMode = 1 ,AddNewMode=2};
	enMode _Mode=enMode::UpdateMode ;
	string _AccountNumber;
	string _PinCode;
	float _AccountBalance;
	bool MarkToDelete = false;
	
	static vector <clsBankClient> _SaveFileDataToClient() {
		vector <clsBankClient> vClients;
		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);
		if (MyFile.is_open()) {
			string line;
			while (getline(MyFile, line)) {
				vClients.push_back(_ConvertLineToRecord(line));
			}
			MyFile.close();
		}return vClients;
	}
	static void _SaveClientDataToFile(vector <clsBankClient> vClients) {
		fstream MyFile;
		MyFile.open("Clients.txt", ios::out);
		if (MyFile.is_open()) {
			for (clsBankClient c : vClients) {
				if (c.MarkToDelete == false) {
					MyFile << _ConvertRecordToLine(c) << endl;
				}
			}
			MyFile.close();
		}
	}
	void _AddLineToFile(string line) {
		fstream MyFile;
		MyFile.open("Clients.txt", ios::out | ios::app);
		if (MyFile.is_open()) {
			MyFile << line << endl;
			MyFile.close();
		}
	}
	 void _Update() {
		vector <clsBankClient> vClients = _SaveFileDataToClient();
		for (clsBankClient &c : vClients) {
			if (c.AccountNumber() == AccountNumber()) {
				c = *this;
				break;
			}
		}_SaveClientDataToFile(vClients);
	}
	 void _AddClient() {
		 _AddLineToFile(_ConvertRecordToLine(*this));
		 /*vector <clsBankClient> vClients = _SaveFileDataToClient();
		 _SaveClientDataToFile(vClients);*/
	 }
	  string _PrepareTransRecord(double Amount,clsBankClient DestinationClient,string seper="##") {
		 string line = "";
		 line += clsDate::GetSystemDateTimeString() + seper;
		 line += _AccountNumber + seper;
		 line += DestinationClient._AccountNumber + seper;
		 line += to_string(Amount) + seper;
		 line += to_string(this->AccountBalance) + seper;
		 line += to_string(DestinationClient.AccountBalance) + seper;
		 line += CurrentUser.UserName;
		 return line;
	 }
	  void _RegisterTransfer(double Amount, clsBankClient DestinationClient) {
		  string line = _PrepareTransRecord(Amount, DestinationClient);
		  fstream MyFile;
		  MyFile.open("RegisterTransfer.txt", ios::out | ios::app);
		  if (MyFile.is_open()) {
			  MyFile << line << endl;
			  MyFile.close();
		  }
	  }
	  
public:
	struct stTransfer {
		string DateTime;
		string FromAccountNum;
		string ToAccountNum;
		double Amount;
		double FromBalance;
		double ToBalance;
		string UserName;
	};
	static stTransfer _ConvertTLineToRecord(string line, string seper = "##") {
		stTransfer record;
		vector <string> sLine = clsString::Split(line, seper);
		record.DateTime = sLine[0];
		record.FromAccountNum = sLine[1];
		record.ToAccountNum = sLine[2];
		record.Amount = stod(sLine[3]);
		record.FromBalance = stod(sLine[4]);
		record.ToBalance = stod(sLine[5]);
		record.UserName = sLine[6];
		return record;
	}
     bool IsEmpty() {
		return (_Mode == enMode::EmptyMode);
	}
	string AccountNumber() {
		return _AccountNumber;
	}
	void setPinCode(string PinCode) {
		_PinCode = PinCode;
	}
	string getPinCode() {
		return _PinCode;
	}
	__declspec(property(get = getPinCode, put = setPinCode))string PinCode;
	void setAccountBalance(float AccountBalance) {
		_AccountBalance = AccountBalance;
	}
	float getAccountBalance() {
		return _AccountBalance;
	}
	__declspec(property(get = getAccountBalance, put = setAccountBalance))float AccountBalance;
	clsBankClient() : _AccountBalance(0), _PinCode("") {}
	clsBankClient(string AccountNumber, string FirstName, string Phone, string PinCode, float Balance, enMode Mode)
		: clsPerson(FirstName, Phone),_AccountNumber(AccountNumber),_PinCode(PinCode),_AccountBalance(Balance) {
		setPinCode(PinCode);
		setAccountBalance(Balance);
		_Mode = Mode;
	}
	static void Print(clsBankClient client) {
		cout << "\nClient Card    : ";
		cout << "\n_______________________";
		cout << "\nFirstName      : " << client._FirstName;
		cout << "\nPhone          : " << client._Phone;
		cout << "\nAccount Number : " << client._AccountNumber;
		cout << "\nPassword       : " << client._PinCode;
		cout << "\nBalance        : " << client._AccountBalance;
		cout << "\n_______________________\n";
	}

	static clsBankClient Find(string AccountNumber) {
		vector <clsBankClient> vClients;
		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);
		if (MyFile.is_open()) {
			string line;
			while (getline(MyFile, line)) {
				clsBankClient client = _ConvertLineToRecord(line);
				/*line = _ConvertRecordToLine(client);*/
				if (client._AccountNumber == AccountNumber) {
					MyFile.close();
					return client;
				}vClients.push_back(client);
			}MyFile.close();
		}return GetEmptyClientObject();
	}
	static clsBankClient Find(string AccountNumber, string PinCode) {
		vector <clsBankClient> vClients;
		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);
		if (MyFile.is_open()) {
			string line;
			while (getline(MyFile, line)) {
				clsBankClient client = _ConvertLineToRecord(line);
				/*line = _ConvertRecordToLine(client);*/
				if (client._AccountNumber == AccountNumber && client._PinCode== PinCode) {
					MyFile.close();
					return client;
				}vClients.push_back(client);
			}MyFile.close();
		}return GetEmptyClientObject();
	}
	enum enSave{svFailedEmpty=0,svSucceeded,svFailedExists};
	 static bool IsExists(string AccountNumber) {
		clsBankClient client = Find(AccountNumber);
		return (!client.IsEmpty());
	}
	   enSave Save() {
		 switch (_Mode) {
		 case(enMode::UpdateMode):
			 _Update();
			 return enSave::svSucceeded;
			 break;
		 case(enMode::EmptyMode):
			 return enSave::svFailedEmpty;
			 break;
		 case(enMode::AddNewMode):
			 if (clsBankClient::IsExists(_AccountNumber)) {
				 return enSave::svFailedExists;
			 }
			 else {
				 _AddClient();
				 _Mode = enMode::UpdateMode;
				 return enSave::svSucceeded;
			 }
			 break;
		 }
	 }
	   static clsBankClient GetAddNewClient(string AccountNumber) {
		   return clsBankClient(AccountNumber, "", "", "", 0, enMode::AddNewMode);
	   }
	   bool Delete(string AccountNumber) {
		   vector <clsBankClient> vClients = _SaveFileDataToClient();
		   for (clsBankClient& c : vClients) {
			   if (c._AccountNumber == AccountNumber) {
				   c.MarkToDelete = true;
				   break;
			   }
		   }_SaveClientDataToFile(vClients);
		   *this = GetEmptyClientObject();
		   return true;
	   }
	   static vector <clsBankClient> GetClientList() {
		   return _SaveFileDataToClient();
	   }
	   static float GetTotalBalances() {
		   vector <clsBankClient> vClients = _SaveFileDataToClient();
		   float Sum = 0;
		   for (clsBankClient c : vClients) {
			   Sum += c.AccountBalance;
		   }return Sum;
	   }
	   void Deposite(double amount) {
		   _AccountBalance += amount;
		   Save();
	   }
	   void Withdraw(double Amount) {
			_AccountBalance -= Amount;
			Save();
	   }
	   bool Transfer(double Amount, clsBankClient &DestinationClient) {
			if (Amount > AccountBalance)
				return false;
			else {
				Withdraw(Amount);
				DestinationClient.Deposite(Amount);
				_RegisterTransfer(Amount, DestinationClient);
				return true;
			}
	   }
	   vector <stTransfer> static TransferList() {
		   fstream MyFile;
		   vector <stTransfer> vTransfers;
		   MyFile.open("RegisterTransfer.txt", ios::in);
		   if (MyFile.is_open()) {
			   string line;
			   while (getline(MyFile, line)) {
				   vTransfers.push_back(_ConvertTLineToRecord(line));
			   }
			   MyFile.close();
		   }return vTransfers;
	   }
};

