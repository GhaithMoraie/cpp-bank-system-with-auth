#include<ctime>
#include <iostream>
#include<string>
#include<cctype>
#include <cmath>
#include<cstdlib>
#include <time.h>
#include<iomanip>
#include<vector>
#include<fstream>


using namespace std;
const string ClientsFileName = "Clients.txt";
const string UsersFileName = "Users.txt";

enum enTransactionsMenueOptions { eDeposit = 1, eWithdraw = 2, eShowTotalBalance = 3, eShowMainMenue = 4 };

enum enMainMenueOptions { eListClients = 1, eAddNewClient = 2, eDeleteClient = 3, eUpdateClient = 4, eFindClient = 5, eShowTransactionsMenue = 6, eManageMenue = 7, eLogin = 8 };

enum enManageMenueOptios
{
	eListUser = 1, eAddNewUser = 2,
	eDeleteUser = 3, eUpdateUser = 4,
	eFindUser = 5, MainManue = 6

};

enum enMainMenuePermissons {
	Admin = -1, List = 1, Add = 2,
	Delete = 4, Update = 8, Find = 16,
	Transaction = 32, Manage = 64
};

struct sClient
{
	string AccountNumber;
	string PinCode;
	string Name;
	string Phone;
	double AccountBalance;
	bool MarkForDelete = false;


};

struct sUser
{
	string UserName;
	string Password;
	int Permission;
	bool MarkForDelete = false;

};

sUser CurrentUser;

void ShowMainMenue();
void ShowTransactionsMenue();
void PerfromMainMenueOption(enMainMenueOptions);
void ShowMangeMenue();
void Login();
void ShowAccessDeniedMessage();
bool CheckIfHaveAPermission(enMainMenuePermissons);
int NumberOfPermission();


vector<string> SplitString(string S1, string Delim)
{

	vector<string> vString;

	short pos = 0;
	string sWord; // define a string variable  

	// use find() function to get the position of the delimiters  
	while ((pos = S1.find(Delim)) != std::string::npos)
	{
		sWord = S1.substr(0, pos); // store the word   
		if (sWord != "")
		{
			vString.push_back(sWord);
		}

		S1.erase(0, pos + Delim.length());  /* erase() until positon and move to next word. */
	}

	if (S1 != "")
	{
		vString.push_back(S1); // it adds last word of the string.
	}

	return vString;

}

sClient ConvertLinetoRecord(string Line, string Seperator = "#//#")
{

	sClient Client;
	vector<string> vClientData;

	vClientData = SplitString(Line, Seperator);

	Client.AccountNumber = vClientData[0];
	Client.PinCode = vClientData[1];
	Client.Name = vClientData[2];
	Client.Phone = vClientData[3];
	Client.AccountBalance = stod(vClientData[4]);//cast string to double


	return Client;

}

string ConvertRecordToLine(sClient Client, string Seperator = "#//#")
{

	string stClientRecord = "";

	stClientRecord += Client.AccountNumber + Seperator;
	stClientRecord += Client.PinCode + Seperator;
	stClientRecord += Client.Name + Seperator;
	stClientRecord += Client.Phone + Seperator;
	stClientRecord += to_string(Client.AccountBalance);

	return stClientRecord;

}

bool ClientExistsByAccountNumber(string AccountNumber, string FileName)
{

	vector <sClient> vClients;

	fstream MyFile;
	MyFile.open(FileName, ios::in);//read Mode

	if (MyFile.is_open())
	{

		string Line;
		sClient Client;

		while (getline(MyFile, Line))
		{

			Client = ConvertLinetoRecord(Line);
			if (Client.AccountNumber == AccountNumber)
			{
				MyFile.close();
				return true;
			}


			vClients.push_back(Client);
		}

		MyFile.close();

	}

	return false;


}

sClient ReadNewClient()
{
	sClient Client;

	cout << "Enter Account Number? ";

	// Usage of std::ws will extract allthe whitespace character
	getline(cin >> ws, Client.AccountNumber);

	while (ClientExistsByAccountNumber(Client.AccountNumber, ClientsFileName))
	{
		cout << "\nClient with [" << Client.AccountNumber << "] already exists, Enter another Account Number? ";
		getline(cin >> ws, Client.AccountNumber);
	}


	cout << "Enter PinCode? ";
	getline(cin, Client.PinCode);

	cout << "Enter Name? ";
	getline(cin, Client.Name);

	cout << "Enter Phone? ";
	getline(cin, Client.Phone);

	cout << "Enter AccountBalance? ";
	cin >> Client.AccountBalance;

	return Client;

}

vector <sClient> LoadCleintsDataFromFile(string FileName)
{

	vector <sClient> vClients;

	fstream MyFile;
	MyFile.open(FileName, ios::in);//read Mode

	if (MyFile.is_open())
	{

		string Line;
		sClient Client;

		while (getline(MyFile, Line))
		{

			Client = ConvertLinetoRecord(Line);

			vClients.push_back(Client);
		}

		MyFile.close();

	}

	return vClients;

}

void PrintClientRecordLine(sClient Client)
{

	cout << "| " << setw(15) << left << Client.AccountNumber;
	cout << "| " << setw(10) << left << Client.PinCode;
	cout << "| " << setw(40) << left << Client.Name;
	cout << "| " << setw(12) << left << Client.Phone;
	cout << "| " << setw(12) << left << Client.AccountBalance;

}

void PrintClientRecordBalanceLine(sClient Client)
{

	cout << "| " << setw(15) << left << Client.AccountNumber;
	cout << "| " << setw(40) << left << Client.Name;
	cout << "| " << setw(12) << left << Client.AccountBalance;

}

void ShowAllClientsScreen()
{
	if (!CheckIfHaveAPermission(enMainMenuePermissons::List))
	{
		ShowAccessDeniedMessage();
		return;
	}

	vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);

	cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ") Client(s).";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	cout << "| " << left << setw(15) << "Accout Number";
	cout << "| " << left << setw(10) << "Pin Code";
	cout << "| " << left << setw(40) << "Client Name";
	cout << "| " << left << setw(12) << "Phone";
	cout << "| " << left << setw(12) << "Balance";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	if (vClients.size() == 0)
		cout << "\t\t\t\tNo Clients Available In the System!";
	else

		for (sClient Client : vClients)
		{

			PrintClientRecordLine(Client);
			cout << endl;
		}

	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

}

void ShowTotalBalances()
{

	vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);

	cout << "\n\t\t\t\t\tBalances List (" << vClients.size() << ") Client(s).";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	cout << "| " << left << setw(15) << "Accout Number";
	cout << "| " << left << setw(40) << "Client Name";
	cout << "| " << left << setw(12) << "Balance";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	double TotalBalances = 0;

	if (vClients.size() == 0)
		cout << "\t\t\t\tNo Clients Available In the System!";
	else

		for (sClient Client : vClients)
		{

			PrintClientRecordBalanceLine(Client);
			TotalBalances += Client.AccountBalance;

			cout << endl;
		}

	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	cout << "\t\t\t\t\t   Total Balances = " << TotalBalances;

}

void PrintClientCard(sClient Client)
{
	cout << "\nThe following are the client details:\n";
	cout << "-----------------------------------";
	cout << "\nAccout Number: " << Client.AccountNumber;
	cout << "\nPin Code     : " << Client.PinCode;
	cout << "\nName         : " << Client.Name;
	cout << "\nPhone        : " << Client.Phone;
	cout << "\nAccount Balance: " << Client.AccountBalance;
	cout << "\n-----------------------------------\n";

}

bool FindClientByAccountNumber(string AccountNumber, vector <sClient> vClients, sClient & Client)
{

	for (sClient C : vClients)
	{

		if (C.AccountNumber == AccountNumber)
		{
			Client = C;
			return true;
		}

	}
	return false;

}

sClient ChangeClientRecord(string AccountNumber)
{
	sClient Client;

	Client.AccountNumber = AccountNumber;

	cout << "\n\nEnter PinCode? ";
	getline(cin >> ws, Client.PinCode);

	cout << "Enter Name? ";
	getline(cin, Client.Name);

	cout << "Enter Phone? ";
	getline(cin, Client.Phone);

	cout << "Enter AccountBalance? ";
	cin >> Client.AccountBalance;

	return Client;

}

bool MarkClientForDeleteByAccountNumber(string AccountNumber, vector <sClient> & vClients)
{

	for (sClient& C : vClients)
	{

		if (C.AccountNumber == AccountNumber)
		{
			C.MarkForDelete = true;
			return true;
		}

	}

	return false;

}

vector <sClient> SaveCleintsDataToFile(string FileName, vector <sClient> vClients)
{

	fstream MyFile;
	MyFile.open(FileName, ios::out);//overwrite

	string DataLine;

	if (MyFile.is_open())
	{

		for (sClient C : vClients)
		{

			if (C.MarkForDelete == false)
			{
				//we only write records that are not marked for delete.  
				DataLine = ConvertRecordToLine(C);
				MyFile << DataLine << endl;

			}

		}

		MyFile.close();

	}

	return vClients;

}

void AddDataLineToFile(string FileName, string  stDataLine)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out | ios::app);

	if (MyFile.is_open())
	{

		MyFile << stDataLine << endl;

		MyFile.close();
	}

}

void AddNewClient()
{
	sClient Client;
	Client = ReadNewClient();
	AddDataLineToFile(ClientsFileName, ConvertRecordToLine(Client));

}

void AddNewClients()
{
	char AddMore = 'Y';
	do
	{
		//system("cls");
		cout << "Adding New Client:\n\n";

		AddNewClient();
		cout << "\nClient Added Successfully, do you want to add more clients? Y/N? ";


		cin >> AddMore;

	} while (toupper(AddMore) == 'Y');

}

bool DeleteClientByAccountNumber(string AccountNumber, vector <sClient> & vClients)
{

	sClient Client;
	char Answer = 'n';

	if (FindClientByAccountNumber(AccountNumber, vClients, Client))
	{

		PrintClientCard(Client);

		cout << "\n\nAre you sure you want delete this client? y/n ? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			MarkClientForDeleteByAccountNumber(AccountNumber, vClients);
			SaveCleintsDataToFile(ClientsFileName, vClients);

			//Refresh Clients 
			vClients = LoadCleintsDataFromFile(ClientsFileName);

			cout << "\n\nClient Deleted Successfully.";
			return true;
		}

	}
	else
	{
		cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
		return false;
	}

}

bool UpdateClientByAccountNumber(string AccountNumber, vector <sClient> & vClients)
{

	sClient Client;
	char Answer = 'n';

	if (FindClientByAccountNumber(AccountNumber, vClients, Client))
	{

		PrintClientCard(Client);
		cout << "\n\nAre you sure you want update this client? y/n ? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{

			for (sClient& C : vClients)
			{
				if (C.AccountNumber == AccountNumber)
				{
					C = ChangeClientRecord(AccountNumber);
					break;
				}

			}

			SaveCleintsDataToFile(ClientsFileName, vClients);

			cout << "\n\nClient Updated Successfully.";
			return true;
		}

	}
	else
	{
		cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
		return false;
	}

}

bool DepositBalanceToClientByAccountNumber(string AccountNumber, double Amount, vector <sClient> & vClients)
{


	char Answer = 'n';


	cout << "\n\nAre you sure you want perfrom this transaction? y/n ? ";
	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y')
	{

		for (sClient& C : vClients)
		{
			if (C.AccountNumber == AccountNumber)
			{
				C.AccountBalance += Amount;
				SaveCleintsDataToFile(ClientsFileName, vClients);
				cout << "\n\nDone Successfully. New balance is: " << C.AccountBalance;

				return true;
			}

		}


		return false;
	}

}

string ReadClientAccountNumber()
{
	string AccountNumber = "";

	cout << "\nPlease enter AccountNumber? ";
	cin >> AccountNumber;
	return AccountNumber;

}

void ShowDeleteClientScreen()
{
	if (!CheckIfHaveAPermission(enMainMenuePermissons::Delete))
	{
		ShowAccessDeniedMessage();
		return;
	}


	cout << "\n-----------------------------------\n";
	cout << "\tDelete Client Screen";
	cout << "\n-----------------------------------\n";

	vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
	string AccountNumber = ReadClientAccountNumber();
	DeleteClientByAccountNumber(AccountNumber, vClients);

}

void ShowUpdateClientScreen()
{
	if (!CheckIfHaveAPermission(enMainMenuePermissons::Update))
	{
		ShowAccessDeniedMessage();
		return;
	}

	cout << "\n-----------------------------------\n";
	cout << "\tUpdate Client Info Screen";
	cout << "\n-----------------------------------\n";

	vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
	string AccountNumber = ReadClientAccountNumber();
	UpdateClientByAccountNumber(AccountNumber, vClients);

}

void ShowAddNewClientsScreen()
{
	if (!CheckIfHaveAPermission(enMainMenuePermissons::Add))
	{
		ShowAccessDeniedMessage();
		return;
	}

	cout << "\n-----------------------------------\n";
	cout << "\tAdd New Clients Screen";
	cout << "\n-----------------------------------\n";

	AddNewClients();

}

void ShowFindClientScreen()
{
	if (!CheckIfHaveAPermission(enMainMenuePermissons::Find))
	{
		ShowAccessDeniedMessage();
		return;
	}

	cout << "\n-----------------------------------\n";
	cout << "\tFind Client Screen";
	cout << "\n-----------------------------------\n";

	vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
	sClient Client;
	string AccountNumber = ReadClientAccountNumber();
	if (FindClientByAccountNumber(AccountNumber, vClients, Client))
		PrintClientCard(Client);
	else
		cout << "\nClient with Account Number[" << AccountNumber << "] is not found!";

}

void ShowEndScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tProgram Ends :-)";
	cout << "\n-----------------------------------\n";

}

void ShowDepositScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tDeposit Screen";
	cout << "\n-----------------------------------\n";


	sClient Client;

	vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
	string AccountNumber = ReadClientAccountNumber();


	while (!FindClientByAccountNumber(AccountNumber, vClients, Client))
	{
		cout << "\nClient with [" << AccountNumber << "] does not exist.\n";
		AccountNumber = ReadClientAccountNumber();
	}


	PrintClientCard(Client);

	double Amount = 0;
	cout << "\nPlease enter deposit amount? ";
	cin >> Amount;

	DepositBalanceToClientByAccountNumber(AccountNumber, Amount, vClients);

}

void ShowWithDrawScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tWithdraw Screen";
	cout << "\n-----------------------------------\n";

	sClient Client;

	vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
	string AccountNumber = ReadClientAccountNumber();


	while (!FindClientByAccountNumber(AccountNumber, vClients, Client))
	{
		cout << "\nClient with [" << AccountNumber << "] does not exist.\n";
		AccountNumber = ReadClientAccountNumber();
	}

	PrintClientCard(Client);

	double Amount = 0;
	cout << "\nPlease enter withdraw amount? ";
	cin >> Amount;

	//Validate that the amount does not exceeds the balance
	while (Amount > Client.AccountBalance)
	{
		cout << "\nAmount Exceeds the balance, you can withdraw up to : " << Client.AccountBalance << endl;
		cout << "Please enter another amount? ";
		cin >> Amount;
	}

	DepositBalanceToClientByAccountNumber(AccountNumber, Amount * -1, vClients);

}

void ShowTotalBalancesScreen()
{

	ShowTotalBalances();

}


void GoBackToMainMenue()
{
	cout << "\n\nPress any key to go back to Main Menue...";
	system("pause>0");
	ShowMainMenue();

}
void GoBackToTransactionsMenue()
{
	cout << "\n\nPress any key to go back to Transactions Menue...";
	system("pause>0");
	ShowTransactionsMenue();

}
short ReadTransactionsMenueOption()
{
	cout << "Choose what do you want to do? [1 to 4]? ";
	short Choice = 0;
	cin >> Choice;

	return Choice;
}

void PerfromTranactionsMenueOption(enTransactionsMenueOptions TransactionMenueOption)
{
	switch (TransactionMenueOption)
	{
	case enTransactionsMenueOptions::eDeposit:
	{
		system("cls");
		ShowDepositScreen();
		GoBackToTransactionsMenue();
		break;
	}

	case enTransactionsMenueOptions::eWithdraw:
	{
		system("cls");
		ShowWithDrawScreen();
		GoBackToTransactionsMenue();
		break;
	}


	case enTransactionsMenueOptions::eShowTotalBalance:
	{
		system("cls");
		ShowTotalBalancesScreen();
		GoBackToTransactionsMenue();
		break;
	}


	case enTransactionsMenueOptions::eShowMainMenue:
	{

		ShowMainMenue();

	}
	}

}

void ShowTransactionsMenue()
{
	if (!CheckIfHaveAPermission(enMainMenuePermissons::Transaction))
	{
		ShowAccessDeniedMessage();
		return;
	}

	system("cls");
	cout << "===========================================\n";
	cout << "\t\tTransactions Menue Screen\n";
	cout << "===========================================\n";
	cout << "\t[1] Deposit.\n";
	cout << "\t[2] Withdraw.\n";
	cout << "\t[3] Total Balances.\n";
	cout << "\t[4] Main Menue.\n";
	cout << "===========================================\n";
	PerfromTranactionsMenueOption((enTransactionsMenueOptions)ReadTransactionsMenueOption());
}

short ReadMainMenueOption()
{
	cout << "Choose what do you want to do? [1 to 8]? ";
	short Choice = 0;
	cin >> Choice;

	return Choice;
}

void PerfromMainMenueOption(enMainMenueOptions MainMenueOption)
{
	switch (MainMenueOption)
	{
	case enMainMenueOptions::eListClients:
	{
		system("cls");
		ShowAllClientsScreen();
		GoBackToMainMenue();
		break;
	}
	case enMainMenueOptions::eAddNewClient:
		system("cls");
		ShowAddNewClientsScreen();
		GoBackToMainMenue();
		break;

	case enMainMenueOptions::eDeleteClient:
		system("cls");
		ShowDeleteClientScreen();
		GoBackToMainMenue();
		break;

	case enMainMenueOptions::eUpdateClient:
		system("cls");
		ShowUpdateClientScreen();
		GoBackToMainMenue();
		break;

	case enMainMenueOptions::eFindClient:
		system("cls");
		ShowFindClientScreen();
		GoBackToMainMenue();
		break;

	case enMainMenueOptions::eShowTransactionsMenue:
		system("cls");
		ShowTransactionsMenue();
		break;

	case enMainMenueOptions::eManageMenue:
		system("cls");
		ShowMangeMenue();
		break;

	case enMainMenueOptions::eLogin:
		system("cls");
		Login();
		break;
	}

}

void ShowMainMenue()
{
	system("cls");
	cout << "===========================================\n";
	cout << "\t\tMain Menue Screen\n";
	cout << "===========================================\n";
	cout << "\t[1] Show Client List.\n";
	cout << "\t[2] Add New Client.\n";
	cout << "\t[3] Delete Client.\n";
	cout << "\t[4] Update Client Info.\n";
	cout << "\t[5] Find Client.\n";
	cout << "\t[6] Transactions.\n";
	cout << "\t[7] Mange Menue.\n";
	cout << "\t[8] Login.\n";
	cout << "===========================================\n";
	PerfromMainMenueOption((enMainMenueOptions)ReadMainMenueOption());
}

// Users Functions:


bool CheckIfHaveAPermission(enMainMenuePermissons Option)
{
	if (CurrentUser.Permission == enMainMenuePermissons::Admin)
		return true;

	if ((Option & CurrentUser.Permission) == Option)
		return true;
	else
		return false;
}

void ShowAccessDeniedMessage()
{
	system("cls");
	cout << "\n-------------------------------------------\n";
	cout << "Access Denied,"
		<< "\nYou don`t have Permission to do This."
		<< "\nPlease Connact Your Admoin.";
	cout << "\n-------------------------------------------\n";
	GoBackToMainMenue();
}

int NumberOfPermission()
{
	int NumberPermission = 0;
	char Answer = 'n';

	cout << "\nDo you want to give Full Access? y/n?";
	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y')
		return NumberPermission = enMainMenuePermissons::Admin;

	cout << "\n-Shwo Users List? y/n?";
	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y')
		NumberPermission += enMainMenuePermissons::List;

	cout << "-Add New Users? y/n?";
	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y')
		NumberPermission += enMainMenuePermissons::Add;

	cout << "-Delete Users? y/n?";
	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y')
		NumberPermission += enMainMenuePermissons::Delete;

	cout << "-Find Users? y/n?";
	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y')
		NumberPermission += enMainMenuePermissons::Find;

	cout << "-Transaction? y/n?";
	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y')
		NumberPermission += enMainMenuePermissons::Transaction;

	cout << "-Manage Users? y/n?";
	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y')
		NumberPermission += enMainMenuePermissons::Manage;

	return NumberPermission;
}



sUser ConvertUSerLinetoRecord(string Line, string Seperator = "#//#")
{

	sUser User;
	vector<string> vUserData;

	vUserData = SplitString(Line, Seperator);

	User.UserName = vUserData[0];
	User.Password = vUserData[1];
	User.Permission = stoi(vUserData[2]);

	return User;

}

vector <sUser> LoadUsersDataFromFile(string FileName)
{

	vector <sUser> vUsers;

	fstream MyFile;
	MyFile.open(FileName, ios::in);//read Mode

	if (MyFile.is_open())
	{

		string Line;
		sUser User;

		while (getline(MyFile, Line))
		{

			User = ConvertUSerLinetoRecord(Line);

			vUsers.push_back(User);
		}

		MyFile.close();

	}

	return vUsers;

}

string ConvertUserRecordToLine(sUser User, string Seperator = "#//#")
{

	string stUserRecord = "";

	stUserRecord += User.UserName + Seperator;
	stUserRecord += User.Password + Seperator;
	stUserRecord += to_string(User.Permission);

	return stUserRecord;

}

bool UserExistsByUserName(string UserNAme, string FileName)
{

	vector <sUser> vUsers;

	fstream MyFile;
	MyFile.open(FileName, ios::in);//read Mode

	if (MyFile.is_open())
	{

		string Line;
		sUser User;

		while (getline(MyFile, Line))
		{

			User = ConvertUSerLinetoRecord(Line);
			if (User.UserName == UserNAme)
			{
				MyFile.close();
				return true;
			}


			vUsers.push_back(User);
		}

		MyFile.close();

	}

	return false;


}

void PrinCardUser(sUser User)
{
	cout << "\nThe following are the User details:\n";
	cout << "-----------------------------------";
	cout << "\nUser Name   : " << User.UserName;
	cout << "\nPassword    : " << User.Password;
	cout << "\nPermission  : " << User.Permission;
	cout << "\n-----------------------------------\n";

}

bool FindUserByUserName(string UserName, vector <sUser> vUsers, sUser & User)
{

	for (sUser U : vUsers)
	{

		if (U.UserName == UserName)
		{
			User = U;
			return true;
		}

	}
	return false;

}

void PrintUserRecordLine(sUser User)
{

	cout << "| " << setw(15) << left << User.UserName;
	cout << "| " << setw(10) << left << User.Password;
	cout << "| " << setw(40) << left << User.Permission;

}

sUser ReadNewUser()
{
	sUser User;

	cout << "Enter User Name? ";

	// Usage of std::ws will extract allthe whitespace character
	getline(cin >> ws, User.UserName);

	while (UserExistsByUserName(User.UserName, UsersFileName))
	{
		cout << "\nUser with [" << User.UserName << "] already exists, Enter another User Name? ";
		getline(cin >> ws, User.UserName);
	}


	cout << "Enter Passwrod? ";
	getline(cin, User.Password);

	User.Permission = NumberOfPermission();


	return User;

}

string ReadUserName()
{
	string UserName = "";

	cout << "\nPlease enter UserName? ";
	cin >> UserName;
	return UserName;

}

void ShowAllUsersScreen()
{

	vector <sUser> vUsers = LoadUsersDataFromFile(UsersFileName);

	cout << "\n\t\t\t\t\tUser List (" << vUsers.size() << ") User(s).";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	cout << "| " << left << setw(15) << "User Name";
	cout << "| " << left << setw(10) << "Password";
	cout << "| " << left << setw(40) << "Permission";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	if (vUsers.size() == 0)
		cout << "\t\t\t\tNo Users Available In the System!";
	else

		for (sUser User : vUsers)
		{

			PrintUserRecordLine(User);
			cout << endl;
		}

	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

}

sUser ChangeUserRecord(string UserName)
{
	sUser User;

	User.UserName = UserName;

	cout << "\n\nEnter Password? ";
	getline(cin >> ws, User.Password);

	User.Permission = NumberOfPermission();

	return User;

}

bool MarkUserForDeleteByUserName(string UserName, vector <sUser> & vUsers)
{

	for (sUser& U : vUsers)
	{

		if (U.UserName == UserName)
		{
			U.MarkForDelete = true;
			return true;
		}

	}

	return false;

}

vector <sUser> SaveUsersDataToFile(string FileName, vector <sUser> vUsers)
{

	fstream MyFile;
	MyFile.open(FileName, ios::out);//overwrite

	string DataLine;

	if (MyFile.is_open())
	{

		for (sUser U : vUsers)
		{

			if (U.MarkForDelete == false)
			{
				//we only write records that are not marked for delete.  
				DataLine = ConvertUserRecordToLine(U);
				MyFile << DataLine << endl;

			}

		}

		MyFile.close();

	}

	return vUsers;

}

void AddNewUser()
{
	sUser User;
	User = ReadNewUser();
	AddDataLineToFile(UsersFileName, ConvertUserRecordToLine(User));

}

void AddNewUsers()
{

	char AddMore = 'Y';
	do
	{
		//system("cls");
		cout << "Adding New User:\n\n";

		AddNewUser();
		cout << "\nUser Added Successfully, do you want to add more Users? Y/N? ";


		cin >> AddMore;

	} while (toupper(AddMore) == 'Y');

}

void ShowAddNewUsersScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tAdd New Users Screen";
	cout << "\n-----------------------------------\n";

	AddNewUsers();

}

void ShowFindUserScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tFind User Screen";
	cout << "\n-----------------------------------\n";

	vector <sUser> vUsers = LoadUsersDataFromFile(UsersFileName);;
	sUser User;
	string UserNAme = ReadUserName();
	if (FindUserByUserName(UserNAme, vUsers, User))
		PrinCardUser(User);
	else
		cout << "\nUser with User Name[" << UserNAme << "] is not found!";

}

bool DeleteUserByUserName(string UserName, vector <sUser> & vUsers)
{

	sUser User;
	char Answer = 'n';

	if (FindUserByUserName(UserName, vUsers, User))
	{

		PrinCardUser(User);

		cout << "\n\nAre you sure you want delete this User? y/n ? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			MarkUserForDeleteByUserName(UserName, vUsers);
			SaveUsersDataToFile(ClientsFileName, vUsers);

			//Refresh Clients 
			vUsers = LoadUsersDataFromFile(UsersFileName);

			cout << "\n\nUser Deleted Successfully.";
			return true;
		}

	}
	else
	{
		cout << "\nUser with Account Number (" << UserName << ") is Not Found!";
		return false;
	}

}

bool UpdateUserByUserName(string UserName, vector <sUser> & vUSers)
{

	sUser User;
	char Answer = 'n';

	if (FindUserByUserName(UserName, vUSers, User))
	{

		PrinCardUser(User);
		cout << "\n\nAre you sure you want update this User? y/n ? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{

			for (sUser& U : vUSers)
			{
				if (U.UserName == UserName)
				{
					U = ChangeUserRecord(UserName);
					break;
				}

			}

			SaveUsersDataToFile(UsersFileName, vUSers);

			cout << "\n\nUSer Updated Successfully.";
			return true;
		}

	}
	else
	{
		cout << "\nUser with Account Number (" << UserName << ") is Not Found!";
		return false;
	}

}

void ShowDeleteUserScreen()
{
	cout << "\n-----------------------------------\n";
	cout << "\tDelete User Screen";
	cout << "\n-----------------------------------\n";

	vector <sUser> vUsers = LoadUsersDataFromFile(UsersFileName);
	string UserName = ReadUserName();
	DeleteUserByUserName(UserName, vUsers);

}

void ShowUpdateUserScreen()
{


	cout << "\n-----------------------------------\n";
	cout << "\tUpdate User Info Screen";
	cout << "\n-----------------------------------\n";

	vector <sUser> vUsers = LoadUsersDataFromFile(UsersFileName);
	string UserName = ReadUserName();
	UpdateUserByUserName(UserName, vUsers);

}

void GoBacktoManageMenue()
{
	cout << "\n\nPress any key to go back to Main Menue...";
	system("pause>0");
	ShowMangeMenue();
}

short ReadManageMenueOption()
{
	short Choice = 0;

	cout << "Choose What yoy want to do: [1 To 6]? ";
	cin >> Choice;

	return Choice;
}

void PerformManageMenueOptios(enManageMenueOptios ManageMenueOptios)
{
	switch (ManageMenueOptios)
	{
	case enManageMenueOptios::eListUser:
	{
		system("cls");
		ShowAllUsersScreen();
		GoBacktoManageMenue();
		break;
	}
	case enManageMenueOptios::eAddNewUser:
	{
		system("cls");
		AddNewUsers();
		GoBacktoManageMenue();
		break;
	}
	case enManageMenueOptios::eDeleteUser:
	{
		system("cls");
		ShowDeleteUserScreen();
		GoBacktoManageMenue();
		break;
	}
	case enManageMenueOptios::eUpdateUser:
	{
		system("cls");
		ShowUpdateUserScreen();
		GoBacktoManageMenue();
		break;
	}
	case enManageMenueOptios::eFindUser:
	{
		system("cls");
		ShowFindUserScreen();
		GoBacktoManageMenue();
		break;
	}
	case enManageMenueOptios::MainManue:
	{
		system("cls");
		ShowMainMenue();
		break;
	}

	}



}

void ShowMangeMenue()
{
	if (!CheckIfHaveAPermission(enMainMenuePermissons::Manage))
	{
		ShowAccessDeniedMessage();
		return;
	}

	system("cls");
	cout << "===========================================\n";
	cout << "\t\tMange Menue Screen\n";
	cout << "===========================================\n";
	cout << "\t[1] Show User List.\n";
	cout << "\t[2] Add New User.\n";
	cout << "\t[3] Delete User.\n";
	cout << "\t[4] Update User Info.\n";
	cout << "\t[5] Find User.\n";
	cout << "\t[6] Main Menue.\n";
	cout << "===========================================\n";

	PerformManageMenueOptios(enManageMenueOptios(ReadManageMenueOption()));
}


bool FindUserByUserNameAndPassword(string UserName, string Password, sUser & User)
{
	vector<sUser> vUser = LoadUsersDataFromFile(UsersFileName);

	for (sUser& U : vUser)
	{
		if (U.UserName == UserName && U.Password == Password)
		{
			User = U;
			return true;
		}
	}

	return false;

}

bool LoadUserInfo(string Username, string Password)
{
	if (FindUserByUserNameAndPassword(Username, Password, CurrentUser))
		return true;
	else
		return false;
}

void LogInScreen()
{
	system("cls");
	cout << "\n===========================================\n";
	cout << "\t\tLogin Screem";
	cout << "\n===========================================\n";

}

void Login()
{
	bool NotFind = false;

	string Username, Passwrod;

	do
	{
		LogInScreen();

		if (NotFind)
		{
			cout << "Invalid Username/Password\n";
		}

		cout << "\nEnter User Name?";
		getline(cin >> ws, Username);

		cout << "Enter Passwrod?";
		getline(cin >> ws, Passwrod);

		NotFind = !LoadUserInfo(Username, Passwrod);


	} while (NotFind);

	ShowMainMenue();
}

int main()

{
	Login();

	system("pause>0");

	return 0;
}
