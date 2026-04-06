//  Project 2 - ATM System (Requirements)

#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>

using namespace std;

const string ClientsFileName = "Clients.txt";

void ShowATMMainMenue();
void GoBackToMainMenue();
void Login();
void ShowQuickWithdrawScreen();

struct sClient
{
	string AccountNumber;
	string PinCode;
	string Name;
	string Phone;
	double AccountBalance = 0;
	bool MarkForDelete = false;
};

enum enATMMainMenueOptions
{
	eQuickWithdraw = 1, eNormalWithdraw = 2,
	eDeposit = 3 ,eCheckBalance = 4, eLogout = 5
};

sClient Currentclient;

int ReadWithdrawAmount() {

	int Balance = 0;

	do
	{
		cout << "\nEnter an amount multiple of 5's : ";
		cin >> Balance;

	} while ((Balance % 5) != 0);
	
	return Balance;
}

vector <string> SplitString(string S1, string delim) {

	vector <string> vString;
	int pos = 0;
	string sWord;

	while ((pos = S1.find(delim)) != std::string::npos) {

		sWord = S1.substr(0, pos);
		if (sWord != "") {
			vString.push_back(sWord);
		}

		S1.erase(0, pos + delim.length());
	}

	if (S1 != "") {
		vString.push_back(S1);
	}

	return vString;
}

sClient ConvertLineToRecord(const string& stLine, const string Separator = "#//#") {

	sClient Client;
	vector <string> vClientData;
	vClientData = SplitString(stLine, Separator);

	if (vClientData.size() == 5) {
		Client.AccountNumber = vClientData[0];
		Client.PinCode = vClientData[1];
		Client.Name = vClientData[2];
		Client.Phone = vClientData[3];
		Client.AccountBalance = stod(vClientData[4]);
	}

	return Client;
}

vector <sClient> LoadClientsDataFromFile(const string& FileName) {

	vector <sClient> vClients;
	fstream MyFile;
	MyFile.open(FileName, ios::in);

	if (MyFile.is_open())
	{
		string Line = "";
		sClient Client;

		while (getline(MyFile, Line)) {

			Client = ConvertLineToRecord(Line);
			vClients.push_back(Client);
		}

		MyFile.close();
	}

	return vClients;
}

bool FindClientByAccountNumberAndPinCode(const string& AccountNumber, const string& PinCode, sClient& Client) {

	vector <sClient> vClients = LoadClientsDataFromFile(ClientsFileName);

	for (const sClient& C : vClients) {

		if (C.AccountNumber == AccountNumber && C.PinCode == PinCode) {
			Client = C;
			return true;
		}
	}

	return false;
}

bool LoadClientInfo(const string& AccoutNumber, const string& PinCode) {

	if (FindClientByAccountNumberAndPinCode(AccoutNumber, PinCode, Currentclient))
		return true;
	else
		return false;
}

short ReadATMMainMenueOption() {

	short Option = 0;

	do
	{
		cout << "Choose what do you want to do: [1 to 5]  ";
		cin >> Option;

	} while (Option < 1 || Option > 5);

	return Option;
}

void GoBackToMainMenue() {
	 
	cout << "\n\nPress any key to back to Main Menue...";
	system("pause > 0");
	ShowATMMainMenue();
}

void ShowCheckBalanceScreen() {

	system("cls");
	cout << "===========================================";
	cout << "\n\t\tCheck Balance Screen";
	cout << "\n===========================================";

	cout << "\nYour Balance is : " << Currentclient.AccountBalance;
}

short ReadQuickWithrawOption() {

	short Option = 0;

	do
	{
		cout << "Choose what to withdraw from [1] to [8] ? ";
		cin >> Option;

	} while (Option < 1 || Option >9);
	
	return Option;
}

string ConvertRecordToLine(const sClient& Client, const string Separator = "#//#") {

	string stDataLine = "";

	stDataLine += Client.AccountNumber + Separator;
	stDataLine += Client.PinCode + Separator;
	stDataLine += Client.Name + Separator;
	stDataLine += Client.Phone + Separator;
	stDataLine += to_string(Client.AccountBalance);

	return stDataLine;
}

void SaveDataClientsInFile(const string& FileName, const vector <sClient>& vClients) {

	fstream MyFile;
	MyFile.open(FileName, ios::out);

	if (MyFile.is_open()) {

		string Line = "";

		for (const sClient& C : vClients) {

			if (C.MarkForDelete == false) {

				Line = ConvertRecordToLine(C);
				MyFile << Line << endl;
			}
		}

		MyFile.close();
	}
}

bool DepositBalanceToClientByAccountNumber(const string& AccountNumber, const double& Amount, vector <sClient>& vClients) {

	char Answer = 'N';


	cout << "\nAre you sure you want perform this trasaction? y/n ";
	cin >> Answer;

	if (Answer == 'Y' || Answer == 'y')
	{
		for (sClient& C : vClients) {
			if (C.AccountNumber == AccountNumber) {
				C.AccountBalance += Amount;
				SaveDataClientsInFile(ClientsFileName, vClients);
				cout << "\nDone Successfully, New Balance is : " << C.AccountBalance << endl;
				return true;
			}
		}
	}


	return false;
}

short GetQuickWithdrawAmount(short QuickWithdrawOption) {

	switch (QuickWithdrawOption) {
	case 1 : 
		return 20;
	case 2:
		return 50;
	case 3:
		return 100;
	case 4:
		return 200;
	case 5:
		return 400;
	case 6:
		return 600;
	case 7:
		return 800;
	case 8:
		return 1000;
	default:
		return 0;
	}
}

void PerformQuickWithdrawOptions(short QuickWithdrawOption) {

	if (QuickWithdrawOption == 9) {
		return;
	}

	short WithdrawBalnce = GetQuickWithdrawAmount(QuickWithdrawOption);

	if (WithdrawBalnce > Currentclient.AccountBalance) {

		cout << "\nThe amount exceeds your balance, make another choice.\n";
		cout << "Press any Key to continue...";
		system("pause>0");
		ShowQuickWithdrawScreen();
		return;
	}

	vector <sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
	DepositBalanceToClientByAccountNumber(Currentclient.AccountNumber, WithdrawBalnce * -1, vClients);
	Currentclient.AccountBalance -= WithdrawBalnce;
}

void ShowQuickWithdrawScreen() {

	system("cls");
	cout << "===========================================";
	cout << "\n\t\tQuick Withdraw";
	cout << "\n===========================================";
	cout << "\n\t[1] 20  \t[2] 50";
	cout << "\n\t[3] 100 \t[4] 200";
	cout << "\n\t[5] 400 \t[6] 600";
	cout << "\n\t[7] 800 \t[8] 1000";
	cout << "\n\t[9] Exit";
	cout << "\n===========================================\n";
	cout << "Your Balance is " << Currentclient.AccountBalance << endl;
	PerformQuickWithdrawOptions(ReadQuickWithrawOption());

}

void PerformNormalWithdrawOption() {

	int WithdrawBalance = ReadWithdrawAmount();

	if (WithdrawBalance > Currentclient.AccountBalance) {

		cout << "\nThe amount exceeds your balance, make another choice.\n";
		cout << "Press any Key to continue...";
		system("pause>0");
		ShowNormalWithdrawScreen();
		return;
	}

	vector<sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
	DepositBalanceToClientByAccountNumber(Currentclient.AccountNumber, WithdrawBalance * -1, vClients);
	Currentclient.AccountBalance -= WithdrawBalance;
}

void ShowNormalWithdrawScreen() {

	system("cls");
	cout << "===========================================";
	cout << "\n\t\tNormal Withdraw";
	cout << "\n===========================================\n";

	PerformNormalWithdrawOption();
}

double ReadPositiveAmount() {

	double DepositAmount = 0;

	do
	{
		cout << "\nEnter a positve Deposit Amount : ";
		cin >> DepositAmount;

	} while (DepositAmount < 0);

	return DepositAmount;
}

void ShowDepositScreen() {

	system("cls");
	cout << "===========================================";
	cout << "\n\t\tDeposit Screen";
	cout << "\n===========================================\n";

	int DepositAmount = ReadPositiveAmount();

	vector <sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
	DepositBalanceToClientByAccountNumber(Currentclient.AccountNumber, DepositAmount, vClients);
	Currentclient.AccountBalance += DepositAmount;
}

void PerformATMMainMenueOpions(enATMMainMenueOptions ATMMainMenueOption) {

	switch (ATMMainMenueOption) {

	case enATMMainMenueOptions::eQuickWithdraw:
		system("cls");
		ShowQuickWithdrawScreen();
		GoBackToMainMenue();
		break;
	case enATMMainMenueOptions::eNormalWithdraw:
		system("cls");
		ShowNormalWithdrawScreen();
		GoBackToMainMenue();
		break;
	case enATMMainMenueOptions::eDeposit:
		system("cls");
		ShowDepositScreen();
		GoBackToMainMenue();
		break;
	case enATMMainMenueOptions::eCheckBalance:
		system("cls");
		ShowCheckBalanceScreen();
		GoBackToMainMenue();
		break;
	case enATMMainMenueOptions::eLogout:
		Login();
	}
}

void ShowATMMainMenue() {

	system("cls");
	cout << "===========================================";
	cout << "\n\t\tATM Main Menue Screen";
	cout << "\n===========================================";
	cout << "\n\t[1] Quick Withdraw.";
	cout << "\n\t[2] Normal Withdraw.";
	cout << "\n\t[3] Deposit.";
	cout << "\n\t[4] Check Balance.";
	cout << "\n\t[5] Logout.";
	cout << "\n===========================================\n";
	PerformATMMainMenueOpions((enATMMainMenueOptions)ReadATMMainMenueOption());
}

void Login() {

	bool FailedLogin = false;
	string AccountNumber, PinCode;
	do
	{
		system("cls");
		cout << "\n----------------------------------------------";
		cout << "\n\t\tLogin Screen";
		cout << "\n----------------------------------------------\n";

		if (FailedLogin) {
			
			cout << "Invalid Account Number/PinCode!\n";
		}

		cout << "Enter Account Number : ";
		getline(cin >> ws, AccountNumber);

		cout << "Enter PinCode : ";
		getline(cin, PinCode);

		FailedLogin = !LoadClientInfo(AccountNumber, PinCode);

	} while (FailedLogin);

	ShowATMMainMenue();

}

int main() { 

	Login();

	return 0;
}
