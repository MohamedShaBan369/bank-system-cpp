#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <fstream>
#include <algorithm>
#include <limits>
#include <cctype>

using namespace std ;

const string FilePathName = "Clients.txt" ;

enum enMainMenueOptions  {
    Show_Client = 1 , 
    AddNew_Client = 2 , 
    Delete_Client = 3 , 
    Update_Client = 4 , 
    Find_Client = 5 , 
    Transactions = 6 ,
    Exit = 7
} ;

enum enTransactions 
{
    Deposit = 1 ,
    Withdraw = 2 ,
    TotalBalances = 3 ,
    MainMenue = 4
} ;

struct sClient
{
    string AccountNumber = "" ;
    string PinCode = "" ;
    string Name = "" ;
    string Phone = "" ;
    double AccountBalance = 0 ;
} ;

void StartBank (vector <sClient> &vClients) ;

string ReadString (string Message)
{
    string S1 ;
    cout << Message << endl;
    getline(cin , S1) ;

    return S1 ;
}

int ReadNumber (string Message , int From , int To)
{
    int Number = 0 ;
    cout << Message << endl;
    cin >> Number ;

    while (cin.fail() || Number < From || Number > To)
    {
        cin.clear() ;
        cin.ignore(numeric_limits<std::streamsize>::max() , '\n') ;
        cout <<"Invalid Choose in Menue , Enter Number from " << From <<" to " << To << " ? " ;
        cin >> Number ;
    } 
    
    return Number ;
}

vector <string> SeplitFun (string Record , string Delim = "#//#")
{
    string Word = "" ;
    size_t pos = 0 ;
    vector <string> vClient ;

    while((pos = Record.find(Delim)) != std::string::npos)
    {
        Word = Record.substr(0 , pos) ;
        vClient.push_back(Word) ;
        Record.erase(0 , pos + Delim.length() ) ;
    }

    vClient.push_back(Record) ;
    
    return vClient ;
}

sClient ConvertLienToRecord (string Record)
{
    sClient Client ;
    vector <string> vClient = SeplitFun(Record) ;

    if(vClient.size() == 5)
    {
        Client.AccountNumber = vClient[0] ;
        Client.PinCode = vClient[1] ;
        Client.Name = vClient[2] ;
        Client.Phone = vClient[3] ;
        Client.AccountBalance = stod(vClient[4]) ;
    }

    return Client ;
}

vector <sClient> LoadDataFormFileToVector ()
{
    fstream Clients ;
    vector <sClient> vClients ;
    Clients.open(FilePathName , ios :: in) ;

    if(Clients.is_open())
    {
        string lien = "" ;
        
        while (getline(Clients , lien))
        {
            
            vClients.push_back(ConvertLienToRecord(lien)) ;
        }

        Clients.close() ;
    }

    return vClients ;
}

void PrintClientRecord (sClient Client)
{
    cout << "| " << left << setw(15) << Client.AccountNumber ;
    cout << "| " << left << setw(10) << Client.PinCode; 
    cout << "| " << left << setw(30) << Client.Name; 
    cout << "| " << left << setw(12) << Client.Phone; 
    cout << "| " << left << setw(12) << Client.AccountBalance;  
}

void ShowClientList (vector <sClient> &vClients)
{
    cout <<"\t\t\t Client List (" << vClients.size() <<") Client(s)\n" ;
    cout <<"_______________________________________________________________________________________\n" ;
    cout << "| " << left << setw(15) << "Account Number"; 
    cout << "| " << left << setw(10) << "Pin Code "; 
    cout << "| " << left << setw(30) << "Client Name"; 
    cout << "| " << left << setw(12) << "Phone "; 
    cout << "| " << left << setw(12) << "Balance "; 
    cout <<"\n_______________________________________________________________________________________\n" ;

    if(vClients.size() == 0)
    {
        cout << "No Clients Available In the System!";
    }
    else
    {
        for (sClient &Client : vClients)
        {
            PrintClientRecord(Client) ;
            cout << endl;
        }
    }

    cout <<"_______________________________________________________________________________________\n" ;

}

void PrintMainMenueScreen ()
{
    system("cls") ;
    cout <<"================================================\n" ;
    cout <<"\t\tMain Menue Screen\n" ;
    cout <<"================================================\n" ;
    cout <<"\t  [1] Show Client List. \n" ;
    cout <<"\t  [2] Add New Client. \n" ; 
    cout <<"\t  [3] Delete Client. \n" ;
    cout <<"\t  [4] Update Client. \n" ;
    cout <<"\t  [5] Find Client. \n" ;
    cout <<"\t  [6] Transactions. \n" ;
    cout <<"\t  [7] Exit. \n" ;
    cout <<"================================================\n" ;
}

string ConvertRecordToLien (sClient Client , string Delim = "#//#")
{
    string Lien = Client.AccountNumber + Delim ;
    Lien = Lien + Client.PinCode + Delim ;
    Lien = Lien + Client.Name + Delim ;
    Lien = Lien + Client.Phone + Delim ;
    Lien = Lien + to_string(Client.AccountBalance) ;

    return Lien ;
}

void SaveDataFromVectorToFile (vector <sClient> vClients)
{
    fstream Clients ;
    Clients.open(FilePathName , ios::out) ;

    if(Clients.is_open())
    {
        for (sClient &Client : vClients)
        {
            Clients << ConvertRecordToLien(Client) << endl;
        }
        Clients.close() ;
    }
}


bool ClientExistsByAccountNumber (string AccountNumberSearch , vector < sClient> &vClients)
{
    for (sClient &Client : vClients)
    {
        if(Client.AccountNumber == AccountNumberSearch)
        {
            return true ;
        }
    }

    return false ;
}

void AddNewClients (vector <sClient> &vClients)
{
    sClient NewClient ;
    string AccountNumberSearch = ReadString("Enter Account Number ? ") ;

    bool Find = ClientExistsByAccountNumber(AccountNumberSearch , vClients) ;
    
        while (Find)
        {
            cout <<"Client with [" << AccountNumberSearch <<"] already exists," ;
            AccountNumberSearch =  ReadString("Enter another Account Number ?") ;
            Find = ClientExistsByAccountNumber(AccountNumberSearch , vClients) ;
        } 
    
    if (!Find)
    {
        
        cout <<"Adding New Client: \n\n" ;

        cout <<"Enter Account Number ? " << AccountNumberSearch << endl;
        NewClient.AccountNumber = AccountNumberSearch ;
        

        cout <<"Enter Pin Code ? " ;
        getline(cin , NewClient.PinCode) ;

        cout <<"Enter Name ? " ;
        getline(cin , NewClient.Name) ;

        cout <<"Enter Phone ? " ;
        getline(cin , NewClient.Phone) ;

        cout <<"Enter Account Balance ? " ;
        cin >> ws >> NewClient.AccountBalance ;
    }

    vClients.push_back(NewClient) ;
}

void WantAddMoreClient (vector <sClient> &vClients)
{
    char WantMore  ; 
        cout <<"------------------------------------------\n" ;
        cout <<"\t\tAdd New Clients Screen\n" ;
        cout <<"------------------------------------------\n" ;
    do
    {
        
        AddNewClients(vClients) ;
        cout <<"\nClient Added Successfully, do you want to add more Clients ? Y/N ? " ;
        cin >> WantMore ;

        cin.ignore(numeric_limits<std::streamsize>::max() , '\n') ;

    } while (toupper(WantMore) == 'Y');

}

vector <sClient>::iterator ReturnDetailsClient (string AccountNumber , vector <sClient> &vClients)
{
    vector <sClient>::iterator itClient = vClients.begin() ;

    for (itClient ; itClient != vClients.end() ; )
    {
        if(itClient->AccountNumber == AccountNumber)
        {
            cout <<"The following are the client details : \n" ;
            cout <<"-------------------------------------------------\n" ;
            cout <<"Account Number : " << itClient->AccountNumber << endl;
            cout <<"Pin Code       : " << itClient->PinCode << endl;
            cout <<"Name           : " << itClient->Name << endl;
            cout <<"Phone          : " << itClient->Phone << endl;
            cout <<"Account Balance: " << itClient->AccountBalance << endl;
            cout <<"-------------------------------------------------\n\n" ;
            return itClient ;
        }
        else
        {
            itClient++ ;
        }
    }

    return vClients.end() ;
}

void DeleteClient (vector <sClient> &vClients)
{
    sClient ClientDeleted ;

    cout <<"-------------------------------------------------\n" ;
    cout <<"\t\tDelete Client Screen \n" ;
    cout <<"-------------------------------------------------\n\n" ;
    string AccountNumberSearch = ReadString("Enter Account Number ? ") ;
    
        if(ClientExistsByAccountNumber(AccountNumberSearch , vClients))
        {
            
            *ReturnDetailsClient(AccountNumberSearch , vClients) ;

            char SureDelete ;
            cout <<"Are you sure you want delete this client ? n/y ? " ;
            cin >> SureDelete ;

            vector <sClient>::iterator itClient = vClients.begin() ;

            if(toupper(SureDelete) == 'Y')
            {
                for(itClient ; itClient != vClients.end() ; )
                {
                    if(itClient->AccountNumber == AccountNumberSearch)
                    {
                        vClients.erase(itClient) ;
                        cout <<"\nClient Deleted Successfully." ;
                        break;
                    }
                    else
                    {
                        itClient++ ;
                    }
                }
            }
        }
        else
        {
            cout <<"Client with [" << AccountNumberSearch <<"] is Not Found!\n" ;
        }        
}

void UpdateClientInfo (vector <sClient> &vClients)
{
    cout <<"--------------------------------------------------\n" ;
    cout <<"\t\tUpdate Client Info Screen\n" ;
    cout <<"--------------------------------------------------\n" ;

    string AccountNumberSearch = ReadString("\nPlease Enter Account Number ? ") ;

    if(ClientExistsByAccountNumber(AccountNumberSearch , vClients))
    {
        
        *ReturnDetailsClient(AccountNumberSearch , vClients) ;

        char SureUpdate  ;
        cout <<"Are you sure want update this client ? y/n ? " ;
        cin >> SureUpdate ;

        if(toupper(SureUpdate) == 'Y')
        {
            vector <sClient>::iterator itClient = vClients.begin() ;
            for (itClient ; itClient != vClients.end() ; )
            {
                if(itClient->AccountNumber == AccountNumberSearch)
                {
                    cout <<"Enter PinCode ? " ;
                    getline(cin >> ws , itClient->PinCode) ;

                    cout <<"Enter Name ? " ;
                    getline(cin , itClient->Name) ;

                    cout <<"Enter Phone ? " ;
                    getline(cin , itClient->Phone) ;

                    cout <<"Enter Account Balance ? " ;
                    cin >> itClient->AccountBalance ;


                    cout <<"\n\nClient Update Successfully." ;
                    break;
                }
                else
                {
                    itClient++ ;
                }
            }
        }
    }
    else
    {
        cout <<"Client with [" << AccountNumberSearch <<"] is Not Found!\n" ;
    }
}


void FindClientScreen (vector <sClient> vClients)
{
    cout <<"----------------------------------------\n" ;
    cout <<"\t\tFind Client Screen\n" ;
    cout <<"----------------------------------------\n" ;

    string AccountNumberSearch = ReadString("Please Enter Account Number ? ") ;

    if(ClientExistsByAccountNumber(AccountNumberSearch , vClients))
    {
        ReturnDetailsClient(AccountNumberSearch , vClients) ;
    }
    else
    {
        cout <<"Client with [" << AccountNumberSearch <<"] is Not Found!\n" ;
    }
}

void ShowTransactionsMenueScreen ()
{
    system("cls") ;
    cout <<"=======================================\n" ;
    cout <<"\t Transactions Menue Screen\n" ;
    cout <<"=======================================\n" ;
    cout <<"\t [1] Deposit.\n" ;
    cout <<"\t [2] Withdraw.\n" ;
    cout <<"\t [3] Total Balances.\n" ;
    cout <<"\t [4] Main Menue.\n" ;
    cout <<"=======================================\n" ;
}

int ReadNumber (string Message)
{
    int Amount = 0 ;
    cout << Message << endl;
    cin >> Amount ;

    return Amount ;
}

void TransactionDeposit (vector <sClient> &vClients)
{
    string AccountNumberSearch = ReadString("Please Enter Account Number ? ") ;
    bool Find = ClientExistsByAccountNumber(AccountNumberSearch , vClients) ;

    while (!Find)
    {
        cout <<"Client with [" << AccountNumberSearch <<"] does not exist.\n" ;
        AccountNumberSearch = ReadString("\nPlease Enter Account Number ? ") ;
        Find = ClientExistsByAccountNumber(AccountNumberSearch, vClients);
    }

    if(Find)
    {
        vector<sClient>::iterator itClient = ReturnDetailsClient(AccountNumberSearch , vClients) ;

        int AmountDeposit = ReadNumber("Please Enter deposit amount? ") ;

        char SureTransaction ;
        cout <<"\nAre you sure want perfom this transaction ? y/n ?" ;
        cin >> SureTransaction ;

        if(toupper(SureTransaction) == 'Y')
        {
            itClient->AccountBalance += AmountDeposit ; // AccountBalance + Amount
            cout <<"Done Sucssfuly New Balance is : " << itClient->AccountBalance ;
        }
    }
    
}

void ShowDepositScreen (vector <sClient> &vClients)
{
    cout <<"-------------------------------------\n" ;
    cout <<"\t  Deposit Screen \n" ;
    cout <<"-------------------------------------\n" ;
    TransactionDeposit(vClients) ;
}

void GoBackToTransactionMenue ()
{
    cout <<"\n\nPress any Key to go back to main Menue .." ;
    system("pause > 0") ;
    ShowTransactionsMenueScreen() ;
}

bool IsAmountAvailable (sClient Client , int Amount)
{
    return Amount > 0 && Amount <= Client.AccountBalance ;
}

void TransactionWithdraw (vector <sClient> &vClients)
{
    string AccountNumberSearch = ReadString("Please enter Account Number ? \n") ;
    bool Find = ClientExistsByAccountNumber(AccountNumberSearch , vClients) ;

    while(!Find)
    {
        cout <<"Client with [" << AccountNumberSearch <<"] does not exist.\n" ;
        AccountNumberSearch = ReadString("\nPlease Enter Account Number ? \n") ;
        Find = ClientExistsByAccountNumber(AccountNumberSearch, vClients);
    }

    if(Find)
    {
        vector<sClient>::iterator itClient = ReturnDetailsClient(AccountNumberSearch , vClients) ;

        
            int AmountWithdrow = ReadNumber("Please Enter a Amount Withdraw ? ") ;

            while (!IsAmountAvailable(*itClient , AmountWithdrow)) 
            {
                cout <<"\nAmount Exceeds the balance, you can withdraw up to : " << itClient->AccountBalance << endl;
                cout <<"Please Enter another amount ? " ;
                cin >> AmountWithdrow ;
            }

        char SureTransaction ;
        cout <<"\nAre you sure want perfom this transaction ? y/n ?" ;
        cin >> SureTransaction ;

        if(toupper(SureTransaction) == 'Y')
        {
            itClient->AccountBalance -= AmountWithdrow;
            cout <<"Done Sucssfuly New Balance is a " << itClient->AccountBalance << endl ;
        }
    }
}

void ShowWithdrawScreen (vector <sClient> &vClients)
{
    cout <<"-----------------------------------------\n" ;
    cout <<"\t  Withdraw Screen \n" ;
    cout <<"-----------------------------------------\n" ;
    TransactionWithdraw(vClients) ;
}

void PrintClientBalance (sClient Client)
{
    cout << "| " << left << setw(25) << Client.AccountNumber ;
    cout << "| " << left << setw(30) << Client.Name; 
    cout << "| " << left << setw(30) << Client.AccountBalance;  
}

int CalcTotalBalances (sClient Client , double &Sum)
{
    return Sum + Client.AccountBalance ;
}

void PrintTotalBalance (vector <sClient> &vClients)
{
    double TotalBalances = 0 ;
    cout <<"\t\t\t Balances List (" << vClients.size() <<") Client(s)\n" ;
    cout <<"_______________________________________________________________________________________\n" ;
    cout << "| " << left << setw(25) << "Account Number"; 
    cout << "| " << left << setw(30) << "Client Name"; 
    cout << "| " << left << setw(30) << "Balance "; 
    cout <<"\n_______________________________________________________________________________________\n" ;
    
    if(vClients.size() == 0)
    {
        cout << "No Clients Available In the System!";
    }
    else
    {
        for (sClient &Client : vClients)
        {
            PrintClientBalance(Client) ;
            TotalBalances =  CalcTotalBalances(Client , TotalBalances) ;
            cout << endl;
        }
    }

    cout <<"_______________________________________________________________________________________\n\n" ;
    cout <<"\t\t\t  Total Balances =  " << TotalBalances << endl;
}


void TransactionMenue (vector <sClient> &vClients)
{
    ShowTransactionsMenueScreen() ;
    enTransactions Transaction ;
    do{
        Transaction = (enTransactions) ReadNumber("Choose what do you want to do ? [1 to 4]? " , 1 , 4) ;
        cin.ignore(numeric_limits<std::streamsize>::max() , '\n') ;

        switch (Transaction)
        {
        case enTransactions::Deposit :
            system("cls") ;
            ShowDepositScreen(vClients) ;
            GoBackToTransactionMenue() ;
            break;
        case enTransactions::Withdraw :
            system("cls") ;
            ShowWithdrawScreen(vClients) ;
            GoBackToTransactionMenue() ;
            break;
        case enTransactions::TotalBalances :
            system("cls") ;
            PrintTotalBalance(vClients) ;
            GoBackToTransactionMenue() ;
            break;
        case enTransactions ::MainMenue :
            system("cls") ;
            StartBank(vClients) ;
            break;
        }

        SaveDataFromVectorToFile(vClients) ;
    } while (Transaction != enTransactions::MainMenue) ;
}

void ExitMessage ()
{
    cout <<"--------------------------------\n";
    cout <<"\t Program Ends :-) \n" ;
    cout <<"--------------------------------\n";
}

void GoBackToMainMenue ()
{
    cout <<"\n\nPress any Key to go back to main Menue .." ;
    system("pause > 0") ;
    PrintMainMenueScreen() ;
}

void StartBank (vector <sClient> &vClients)
{
    PrintMainMenueScreen() ;

    enMainMenueOptions Choose ;
    do
    {
        Choose = (enMainMenueOptions) ReadNumber("Choose what do you want to do ? [1 to 7] ? " , 1 , 7) ;
        cin.ignore(numeric_limits<std::streamsize>::max() , '\n') ;

        switch (Choose)
        {
        case enMainMenueOptions::Show_Client :
            system("cls") ;
            ShowClientList(vClients) ;
            GoBackToMainMenue() ;
            break;
        case enMainMenueOptions::AddNew_Client :
            system("cls") ;
            WantAddMoreClient(vClients) ;
            GoBackToMainMenue() ;
            break;
        case enMainMenueOptions::Delete_Client :
            system("cls") ;
            DeleteClient(vClients) ;
            GoBackToMainMenue() ;
            break;
        case enMainMenueOptions::Update_Client :
            system("cls") ;
            UpdateClientInfo(vClients) ;
            GoBackToMainMenue() ;
            break;
        case enMainMenueOptions::Find_Client :
            system("cls") ;
            FindClientScreen(vClients) ;
            GoBackToMainMenue() ;
            break;
        case enMainMenueOptions::Transactions :
            system("cls") ;
            TransactionMenue(vClients) ;
            GoBackToMainMenue() ;
            break;
        case enMainMenueOptions::Exit :
            system("cls") ;
            ExitMessage() ;
            break;
        }

        SaveDataFromVectorToFile(vClients) ;
    }  while (Choose != enMainMenueOptions::Exit) ;

}

int main ()
{
    vector <sClient> vClients = LoadDataFormFileToVector() ;

    StartBank(vClients) ;

    return 0;
}
