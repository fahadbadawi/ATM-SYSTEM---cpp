#include <iostream>
#include <vector>
#include <fstream>
using namespace std;
const string ClientFile = "Clients.txt";

struct stClient
{
    string AccountNumber;
    string PinCode;
    string Name;
    string phoneNumber;
    double Balance = 0;
};
stClient CurrentClient;
//--------------------------------------------------------------------------------
void GoBackToMainMunu();
void ShowMainMunu();
//--------------------------------------------------------------------------------
vector<string> Split(string Line, string Delm = "#//#")
{
    vector<string> Vstring;
    short pos = 0;
    string sWord = "";
    while ((pos = Line.find(Delm)) != std::string::npos)
    {
        sWord = Line.substr(0, pos);
        if (sWord != "")
        {
            Vstring.push_back(sWord);
        }
        Line.erase(0, pos + Delm.length());
    }
    if (Line != "")
    {
        Vstring.push_back(Line);
    }
    return Vstring;
}
stClient ConvertLineToRecord(string Line, string Seperator = "#//#")
{
    vector<string> vString = Split(Line, Seperator);
    stClient Client;
    Client.AccountNumber = vString[0];
    Client.PinCode = vString[1];
    Client.Name = vString[2];
    Client.phoneNumber = vString[3];
    Client.Balance = stold(vString[4]);
    return Client;
}
string ConvertRecordToLine(stClient Client, string Seperator = "#//#")
{
    string stClientRecord = "";

    stClientRecord += Client.AccountNumber + Seperator;
    stClientRecord += Client.PinCode + Seperator;
    stClientRecord += Client.Name + Seperator;
    stClientRecord += Client.phoneNumber + Seperator;
    stClientRecord += to_string(Client.Balance);

    return stClientRecord;
}
vector<stClient> LoadClientDataFromFile(string FileName)
{
    vector<stClient> vstClient;
    fstream Myfile;
    Myfile.open(FileName, ios ::in);
    if (Myfile.is_open())
    {

        string line;
        stClient Client;
        while (getline(Myfile, line))
        {
            Client = ConvertLineToRecord(line);
            vstClient.push_back(Client);
        }
        Myfile.close();
    }
    return vstClient;
}
vector<stClient> SaveClinetToFile(string FileName, vector<stClient> vstClient)
{
    fstream Myfile;
    Myfile.open(FileName, ios::out);
    if (Myfile.is_open())
    {
        string Line;
        for (stClient &C : vstClient)
        {
            Line = ConvertRecordToLine(C);
            Myfile << Line << endl;
        }
        Myfile.close();
    }
    return vstClient;
}
bool UpdateClientBalance(string AccountNumber, double Amount, vector<stClient> &vClients)
{
    for (stClient &C : vClients)
    {
        if (C.AccountNumber == AccountNumber)
        {
            C.Balance += Amount;
            SaveClinetToFile(ClientFile, vClients);

            cout << "\nDone Successfully. New Balance is : "
                 << C.Balance << endl;

            return true;
        }
    }

    return false;
}
bool FindClientByAccountNumber(string AccountNumber, stClient &Client)
{
    vector<stClient> vClients = LoadClientDataFromFile(ClientFile);
    for (stClient C : vClients)
    {

        if (C.AccountNumber == AccountNumber)
        {
            Client = C;
            return true;
        }
    }
    return false;
}
stClient ReadClientAccountNumberAndPinCode()
{
    stClient Client;
    cout << "Enter Account Number :";
    getline(cin >> ws, Client.AccountNumber);
    cout << "Enter PinCode :";
    getline(cin, Client.PinCode);
    return Client;
}
// Login -----------------------------------------------------------------------
void showLoginScreen()
{
    cout << "--------------------------------" << endl;
    cout << "         Login Secreen          " << endl;
    cout << "--------------------------------" << endl;
}
bool LoadClinetInfo(string AccountNumber, string Pincode)
{
    if (FindClientByAccountNumber(AccountNumber, CurrentClient))
    {
        if (CurrentClient.PinCode == Pincode)
            return true;
    }

    return false;
}
void Login()
{
    bool LoginFaled = false;
    stClient Client;
    do
    {
        system("cls");
        showLoginScreen();
        if (LoginFaled)
        {
            cout << "Invaled AccountNumber/Pincode !" << endl;
        }
        Client = ReadClientAccountNumberAndPinCode();
        LoginFaled = !LoadClinetInfo(Client.AccountNumber, Client.PinCode);
    } while (LoginFaled);
    ShowMainMunu();
}
// Quick WhithDrow -------------------------------------------------------------
int ArrQuickWithdrawAmounts[9] = {0, 20, 50, 100, 200, 400, 600, 800, 1000};
void PrintQuickWhithDrowScreen()
{
    cout << "==============================" << endl;
    cout << "        Quick WithDrow        " << endl;
    cout << "==============================" << endl;
    cout << "[1] 20" << "\t\t\t" << "[2] 50 " << endl;
    cout << "[3] 100" << "\t\t\t" << "[4] 200 " << endl;
    cout << "[5] 400" << "\t\t\t" << "[6] 600 " << endl;
    cout << "[7] 800" << "\t\t\t" << "[8] 1000 " << endl;
    cout << "[9]Exit                                    " << endl;
    cout << "==============================" << endl;
}
short ReadChoseQuickWhithDraw()
{
    short Chose = 1;
    do
    {
        cout << "Chose what to WithDrow From[1-9] ? ";
        cin >> Chose;
    } while (Chose < 1 || Chose > 9);
    return Chose;
}
bool ProcessQuickWhithDraw(stClient &Client, vector<stClient> &vstCLient)
{
    char Answer = 'Y';

    if (FindClientByAccountNumber(Client.AccountNumber, Client))
    {
        PrintQuickWhithDrowScreen();
        cout << "Your balance is " << Client.Balance << endl;

        short choes = ReadChoseQuickWhithDraw();
        if (choes == 9)
        {
            ShowMainMunu();
            return false;
        }

        if (Client.Balance >= ArrQuickWithdrawAmounts[choes])
        {
            cout << "Are you sure you want perform this transection? Y/N ";
            cin >> Answer;

            if (toupper(Answer) == 'Y')
            {

                UpdateClientBalance(Client.AccountNumber, -ArrQuickWithdrawAmounts[choes], vstCLient);
                Client.Balance -= ArrQuickWithdrawAmounts[choes];
                return true;
            }
        }
        else
        {
            cout << "Balance is Not enough !" << endl;
        }
    }

    return false;
}
void QuickWithDraw()
{

    vector<stClient> vstClient = LoadClientDataFromFile(ClientFile);
    ProcessQuickWhithDraw(CurrentClient, vstClient);
}
// Normal WhithDraw --------------------------------------------------------
void PrintNormalWhithDrawScreen()
{
    cout << "==============================" << endl;
    cout << "        Quick WithDrow        " << endl;
    cout << "==============================" << endl;
}
int ReadWhithDrawAmount()
{
    int Amount;

    cout << "Enter an Amount multiple 5's : ";
    cin >> Amount;

    while (Amount % 5 != 0)
    {
        cout << "Enter an Amount multiple 5's : ";
        cin >> Amount;
    }

    return Amount;
}
bool ProcessNormalWithDrow(stClient &Client, vector<stClient> &vstCLient)
{
    char Answer = 'Y';

    if (FindClientByAccountNumber(Client.AccountNumber, Client))
    {
        PrintNormalWhithDrawScreen();
        cout << "Your balance is " << Client.Balance << endl;

        short Amount = ReadWhithDrawAmount();

        if (Client.Balance >= Amount)
        {
            cout << "Are you sure you want perform this transection? Y/N ";
            cin >> Answer;

            if (toupper(Answer) == 'Y')
            {
                UpdateClientBalance(Client.AccountNumber, -Amount, vstCLient);
                Client.Balance -= Amount;

                return true;
            }
        }
        else
        {
            cout << "Balance is Not enough !" << endl;
        }
    }

    return false;
}
void NormalWithDraw()
{

    vector<stClient> vstClient = LoadClientDataFromFile(ClientFile);
    ProcessNormalWithDrow(CurrentClient, vstClient);
}
// Deposit  --------------------------------------------------------------------
void PrintDepositScreen()
{
    cout << "==============================" << endl;
    cout << "           Deppsit          " << endl;
    cout << "==============================" << endl;
}
int ReadingDepositAmount()
{
    int Amount = 0;
    do
    {
        cout << "Enter positive Deposit Amount : ";
        cin >> Amount;
    } while (Amount <= 0);
    return Amount;
}
bool ProcessDepositAmount(stClient &Client, vector<stClient> &vstClient)
{
    char Answer = 'Y';
    if (FindClientByAccountNumber(Client.AccountNumber, Client))
    {
        PrintDepositScreen();
        cout << "Your balance is " << Client.Balance << endl;
        int Amount = ReadingDepositAmount();

        cout << "Are you sure you want perform this transection? Y/N ";
        cin >> Answer;

        if (toupper(Answer) == 'Y')
        {
            UpdateClientBalance(Client.AccountNumber, Amount, vstClient);
            Client.Balance += Amount;
            
        }
    }
    return false;
}
void DepositAmount()
{

    vector<stClient> vstClient = LoadClientDataFromFile(ClientFile);
    ProcessDepositAmount(CurrentClient, vstClient);
}
// Check Balance -----------------------------------------------------------------
void PrintCheckBalanceScreen()
{
    cout << "==============================" << endl;
    cout << "         Check Balance        " << endl;
    cout << "==============================" << endl;
}
void PeoccessCheckBalance(stClient Client)
{
    PrintCheckBalanceScreen();
    cout << "Your Balance is :" << Client.Balance << endl;
}
void CheckBalance()
{

    PeoccessCheckBalance(CurrentClient);
}
// Main Munue ------------------------------------------------------------------
enum enATMMainMenuOptions
{
    eQuickWithdraw = 1,
    eNormalWithdraw = 2,
    eDeposit = 3,
    eCheckBalance = 4,
    eLogout = 5
};
void printATMMainMenu()
{
    system("cls");
    cout << "==============================\n";
    cout << "       ATM Main Menu Screen\n";
    cout << "==============================\n";
    cout << "[1] Quick Withdraw.\n";
    cout << "[2] Normal Withdraw.\n";
    cout << "[3] Deposit.\n";
    cout << "[4] Check Balance.\n";
    cout << "[5] Logout.\n";
    cout << "==============================\n";
}
short ReadATMMainMenuOption()
{
    short Chose = 1;
    do
    {
        cout << "Chose what do you want From[1-5] ? ";
        cin >> Chose;
    } while (Chose < 1 || Chose > 5);
    return Chose;
}
void PerformATMMainMenuOption(enATMMainMenuOptions ATMOption)
{
    switch (ATMOption)
    {
    case enATMMainMenuOptions::eQuickWithdraw:
        system("cls");
        QuickWithDraw();
        GoBackToMainMunu();
        break;

    case enATMMainMenuOptions::eNormalWithdraw:
        system("cls");
        NormalWithDraw();
        GoBackToMainMunu();
        break;

    case enATMMainMenuOptions::eDeposit:
        system("cls");
        DepositAmount();
        GoBackToMainMunu();
        break;

    case enATMMainMenuOptions::eCheckBalance:
        system("cls");
        CheckBalance();
        GoBackToMainMunu();
        break;

    case enATMMainMenuOptions::eLogout:
        Login();
        break;
    }
}
void ShowMainMunu()
{
    printATMMainMenu();
    PerformATMMainMenuOption(enATMMainMenuOptions(ReadATMMainMenuOption()));
}
void GoBackToMainMunu()
{
    cout << "\n\nPress any key to go back to Transactions Menue...";
    system("pause>0");
    ShowMainMunu();
}
int main()
{
    Login();
}