#include<iostream>
using namespace std;

class BankAccount{

    private:
    double accountnumber,balance;
    string holdername;

    public:

    BankAccount(double acc,double bal,string name)
    {
        accountnumber = acc;
        balance = bal;
        holdername = name;
    }

    void deposite(double amount){
        balance = balance + amount;
    }

    void withdraw(double amount){
        if(amount > balance){
            cout<<"Not enough balance"<<endl;
        }
        else{
            balance = balance - amount;
        }
    }

    double getBalance(){
        return balance;
    }

    virtual double interest(){   
        return 0;
    }

    void show_details(){
        cout<<"Account Number : "<<accountnumber<<endl;
        cout<<"Account Holder Name : "<<holdername<<endl;
        cout<<"Account Balance : "<<balance<<endl;
    }
};

class Savings : public BankAccount {
private:
    double instrestrate = 6.5;   

public:
    Savings(double n, string h, double b)
        : BankAccount(n, b, h)
    {}

    double interest() {
        return getBalance() * instrestrate / 100;
    }
};

class CheckingAccount : public BankAccount {
    double overdraftLimit;

public:
    CheckingAccount(int n, string h, double b, double limit)
        : BankAccount(n, b, h)
    {
        overdraftLimit = limit;
    }

    void withdraw(double amount) {
        if (amount <= getBalance() + overdraftLimit) 
        {
            cout << "Withdraw with overdraft! Balance: " << getBalance() - amount << endl;
        } 
        else
        {
            cout << "Overdraft Limit Exceeded!" << endl;
        }
    }
};

class Fixdepo : public BankAccount {
private:
    int month;
    double rate = 10.0;  

public:
    Fixdepo(double n, double b, string h, int m)
        : BankAccount(n,b,h)
    {
        month = m;
    }

    double interest(){
        return (getBalance() * month * rate) / (100 * 12);
    }

    void withdraw(double amount) {
        cout << "Cannot withdraw from FD before maturity!" << endl;
    }
};

int main() 
{
    BankAccount* acc = NULL;

    int choice;
    cout << "1. Savings Account\n2. Checking Account\n3. Fixed Deposit\nChoose Account Type: ";
    cin >> choice;

    int number;
    string name;
    double bal;

    cout << "Enter Account Number: ";
    cin >> number;

    cout << "Enter Name: ";
    cin >> name;

    cout << "Enter Balance: ";
    cin >> bal;

    if (choice == 1) {
        acc = new Savings(number, name, bal);
    }
    else if (choice == 2) {
        double limit;
        cout << "Enter Overdraft Limit: ";
        cin >> limit;
        acc = new CheckingAccount(number, name, bal, limit);
    }
    else if (choice == 3) {
        int m;
        cout << "Enter Term (in months): ";
        cin >> m;
        acc = new Fixdepo(number, bal, name, m);
    }
    else {
        cout << "Invalid choice!";
        return 0;
    }

    int option;
    do {
        cout << "\n==== MENU ====\n";
        cout << "1. Deposit\n2. Withdraw\n3. Show Info\n4. Show Interest\n0. Exit\nChoose: ";
        cin >> option;

        if (option == 1) {
            double amt;
            cout << "Enter Deposit Amount: ";
            cin >> amt;
            acc->deposite(amt);
        }
        else if (option == 2) {
            double amt;
            cout << "Enter Withdraw Amount: ";
            cin >> amt;
            acc->withdraw(amt);   
        }
        else if (option == 3) {
            acc->show_details();
        }
        else if (option == 4) {
            cout << "Interest: " << acc->interest() << endl;
        }

    } while (option != 0);

    delete acc;
    return 0;
}
