#include <iostream>
#include <fstream>
using namespace std;

class Account
{
public:
    int accNo;
    char name[50];
    float balance;
};

void createAccount()
{
    Account a;

    ofstream file("accounts.dat", ios::binary | ios::app);

    cout << "\nEnter Account Number: ";
    cin >> a.accNo;

    cout << "Enter Customer Name: ";
    cin.ignore();
    cin.getline(a.name, 50);

    cout << "Enter Initial Deposit: ";
    cin >> a.balance;

    file.write((char*)&a, sizeof(a));
    file.close();

    cout << "\nAccount Created Successfully!\n";
}

void checkBalance()
{
    int acc;
    bool found = false;
    Account a;

    cout << "\nEnter Account Number: ";
    cin >> acc;

    ifstream file("accounts.dat", ios::binary);

    while(file.read((char*)&a, sizeof(a)))
    {
        if(a.accNo == acc)
        {
            cout << "\nAccount Holder : " << a.name;
            cout << "\nBalance        : Rs." << a.balance;
            found = true;
            break;
        }
    }

    if(!found)
        cout << "\nAccount Not Found!";

    file.close();
}

void deposit()
{
    int acc;
    float amount;
    bool found = false;
    Account a;

    cout << "\nEnter Account Number: ";
    cin >> acc;

    fstream file("accounts.dat", ios::binary | ios::in | ios::out);

    while(file.read((char*)&a, sizeof(a)))
    {
        if(a.accNo == acc)
        {
            cout << "Enter Deposit Amount: ";
            cin >> amount;

            a.balance += amount;

            file.seekp(-sizeof(a), ios::cur);
            file.write((char*)&a, sizeof(a));

            cout << "\nAmount Deposited Successfully!";
            found = true;
            break;
        }
    }

    if(!found)
        cout << "\nAccount Not Found!";

    file.close();
}

void withdraw()
{
    int acc;
    float amount;
    bool found = false;
    Account a;

    cout << "\nEnter Account Number: ";
    cin >> acc;

    fstream file("accounts.dat", ios::binary | ios::in | ios::out);

    while(file.read((char*)&a, sizeof(a)))
    {
        if(a.accNo == acc)
        {
            cout << "Enter Withdrawal Amount: ";
            cin >> amount;

            if(amount > a.balance)
            {
                cout << "\nInsufficient Balance!";
            }
            else
            {
                a.balance -= amount;

                file.seekp(-sizeof(a), ios::cur);
                file.write((char*)&a, sizeof(a));

                cout << "\nWithdrawal Successful!";
            }

            found = true;
            break;
        }
    }

    if(!found)
        cout << "\nAccount Not Found!";

    file.close();
}

int main()
{
    int choice;

    do
    {
        cout << "\n\n===== BANK MANAGEMENT SYSTEM =====";
        cout << "\n1. Create Account";
        cout << "\n2. Deposit Money";
        cout << "\n3. Withdraw Money";
        cout << "\n4. Check Balance";
        cout << "\n5. Exit";

        cout << "\n\nEnter Your Choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                createAccount();
                break;

            case 2:
                deposit();
                break;

            case 3:
                withdraw();
                break;

            case 4:
                checkBalance();
                break;

            case 5:
                cout << "\nThank You!";
                break;

            default:
                cout << "\nInvalid Choice!";
        }

    } while(choice != 5);

    return 0;
}
