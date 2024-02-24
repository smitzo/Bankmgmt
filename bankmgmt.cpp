// Author     :- Tirth jasoliya , Smit joshi
// Program    :-  Bank
// Problem    :-  Transfer Money from Account to Account , One Object to Another Object
// Start Date :-  14-May-2022
// End Date   :-

#include <iostream>
#include <stdlib.h>
#include <iomanip>
#include <string.h>
#include <time.h>
#include "console.h"
#include <cctype>
#include <string>
#include <limits>
#include <cmath>
#include <stdexcept>
#include <fstream>
#include <memory>

using namespace std;

template <typename T>
bool read_number(T &value)
{
    if (cin >> value) return true;
    if (cin.eof()) throw runtime_error("Input ended");
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Please enter a valid number" << endl;
    return false;
}

char read_choice()
{
    int value;
    do { value = _getch(); } while (value == ' ' || value == '\r' || value == '\n');
    if (value == EOF) throw runtime_error("Input ended");
    return static_cast<char>(toupper(static_cast<unsigned char>(value)));
}

string read_secret()
{
    string value;
    while (true)
    {
        int ch = _getch();
        if (ch == EOF) throw runtime_error("Input ended");
        if (ch == '\r' || ch == '\n') { if (value.empty()) continue; return value; }
        if (ch == 8 || ch == 127)
        {
            if (!value.empty()) { value.pop_back(); cout << "\b \b"; }
        }
        else if (value.size() < 128)
        {
            value.push_back(static_cast<char>(ch));
            cout << '*';
        }
    }
}

bool read_amount(double &value)
{
    return read_number(value) && isfinite(value) && value > 0;
}




class bank
{
private:
    string first, middle, last, usr_name;
    string acc_number;
    string OPASS;
    string OPIN;

    ofstream data;
    ifstream DATA;

    char acc_type = '\0';
    double s_balance = 0, c_balance = 0, loan_ammount = 0, FD = 0;
    int age = 0, acc = 0;

    void acc_num_generator()
    {

        const string range = "0123456789";
        string number;
        char temp;

        for (int i = 0; i < 5; i++)
        {
            temp = range[rand() % range.length()];
            number.push_back(temp);
        }

        switch (acc_type)
        {
        case 'S':
            acc_number = "SICIC" + number;
            break;
        case 'C':
            acc_number = "CICIC" + number;
            break;
        }
        number = "";
    }
    void PASSWORd()
    {
        OPASS.clear();

        while (OPASS.length() <= 4)
        {
            cout << "\t\t\t\t| Enter NEW Password            :-  ";
            if (!(cin >> OPASS)) throw runtime_error("Input ended");
        }

        cout << "\t\t\t\t| Adding Password";
        Sleep(500);
        cout << ".";
        Sleep(500);
        cout << ".";
        Sleep(500);
        cout << ".";
        Sleep(500);
        cout << "  Added...";
        cout << endl;
        Sleep(500);
    }
    void set_pin()
    {
        do
        {
            cout << "Enter new PIN (4 digits): ";
            if (!(cin >> OPIN)) throw runtime_error("Input ended");
        } while (OPIN.size() != 4 || OPIN.find_first_not_of("0123456789") != string::npos);
        cout << "PIN updated" << endl;
    }
    void correction(string &cor)
    {
        bool first_letter = true;
        for (char &letter : cor)
        {
            const unsigned char value = static_cast<unsigned char>(letter);
            letter = static_cast<char>(first_letter ? toupper(value) : tolower(value));
            first_letter = letter == ' ';
        }
    }

    static int account;

    char options(int &);

    void putdata();
    void withdraw();
    void deposit();
    void intrest(const int);
    void fix_deposit();
    void loan();
    void safe();
    void transfer();

public:
    void getdata();
    void enter();

    explicit bank(bool assign_number = true)
    {
        if (assign_number) acc = ++account;

        // data.open("Accounts.txt");
        // data << account;
        // data.close();
    }

    bool file_creation()
    {
        return file_creation(acc);
    }
    bool file_creation(int number)
    {
        ofstream output("Account_" + to_string(number) + ".txt");
        if (!output)
        {
            cout << "Account could not be saved" << endl;
            return false;
        }
        output << fixed << setprecision(2);
        output << first << '\n' << middle << '\n' << last << '\n' << age << '\n'
               << OPASS << '\n' << OPIN << '\n' << acc_type << '\n' << acc_number << '\n';
        if (acc_type == 'S') output << s_balance << '\n' << FD << '\n';
        else output << c_balance << '\n';
        output << loan_ammount << '\n';
        output.close();
        if (!output) cout << "Account could not be saved" << endl;
        return static_cast<bool>(output);
    }

    bool file_open()
    {
        return file_open(acc);
    }
    bool file_open(int number)
    {
        ifstream input("Account_" + to_string(number) + ".txt");
        bank loaded(false);
        if (!(input >> loaded.first >> loaded.middle >> loaded.last >> loaded.age
                    >> loaded.OPASS >> loaded.OPIN >> loaded.acc_type >> loaded.acc_number))
            return false;
        if (loaded.acc_type == 'S')
        {
            if (!(input >> loaded.s_balance >> loaded.FD >> loaded.loan_ammount)) return false;
        }
        else if (loaded.acc_type == 'C')
        {
            if (!(input >> loaded.c_balance >> loaded.loan_ammount)) return false;
        }
        else return false;
        if (loaded.age <= 0 || loaded.age > 120 || loaded.OPASS.size() < 5
            || loaded.OPIN.size() != 4
            || loaded.OPIN.find_first_not_of("0123456789") != string::npos)
            return false;
        for (double amount : {loaded.s_balance, loaded.c_balance, loaded.FD, loaded.loan_ammount})
            if (!isfinite(amount) || amount < 0) return false;
        first = loaded.first;
        middle = loaded.middle;
        last = loaded.last;
        age = loaded.age;
        OPASS = loaded.OPASS;
        OPIN = loaded.OPIN;
        acc_type = loaded.acc_type;
        acc_number = loaded.acc_number;
        s_balance = loaded.s_balance;
        c_balance = loaded.c_balance;
        FD = loaded.FD;
        loan_ammount = loaded.loan_ammount;
        return true;
    }

    void passbook_c(double amount)
    {
        data.open("Passbook_" + to_string(acc) + ".txt");
    }
    void passbook_o(double amount)
    {
        DATA.open("Passbook_" + to_string(acc) + ".txt");
    }
};

void bank ::getdata()
{
    cout << endl;

    cout << "\t\t\t\t-----------------------------------------------" << endl;
    cout << "\t\t\t\t| Enter Details of Account :- " << acc << endl;
    cout << "\t\t\t\t-----------------------------------------------" << endl;

    cout << "\n\t\t\t\t| Enter First Name              :-  ";
    cin >> first;
    cout << "\n\t\t\t\t| Enter Middle Name             :-  ";
    cin >> middle;
    cout << "\n\t\t\t\t| Enter Last Name               :-  ";
    cin >> last;

    correction(first);
    correction(middle);
    correction(last);

    cout << endl;
    do
    {
        cout << "\t\t\t\t| Enter Your Age                :-  ";
        if (!read_number(age)) age = 0;
    } while (age <= 0 || age > 120);

    cout << endl;
    PASSWORd();
    cout << endl;
    set_pin();
    cout << endl;

    do
    {
        cout << "\t\t\t\t| Enter Account Type [S/C]      :-  ";
        acc_type = read_choice();
        _putch(acc_type);
        cout << endl;

        switch (acc_type)
        {
        case 'S':
            acc_num_generator();
            cout << "\n\t\t\t\t| Account Number                :-  ";
            Sleep(1000);
            cout << acc_number << endl;

            cout << "\n\t\t\t\t| Enter Saving Account Balance  :-  ";
            while (!read_number(s_balance) || !isfinite(s_balance) || s_balance < 0)
                cout << "Enter a nonnegative balance: ";

            break;

        case 'C':
            acc_num_generator();
            cout << "\n\t\t\t\t| Account Number                :-  ";
            Sleep(1000);
            cout << acc_number << endl;

            cout << "\n\t\t\t\t| Enter Current Account Balance :-  ";
            while (!read_number(c_balance) || !isfinite(c_balance) || c_balance < 0)
                cout << "Enter a nonnegative balance: ";

            break;
        }
    } while (acc_type != 'C' && acc_type != 'S');

    cout << "\t\t\t\t-----------------------------------------------" << endl;

    Sleep(1000);
    cout << "\n\t\t\t\t| Creating Account " << acc;
    Sleep(500);
    cout << " .";
    Sleep(500);
    cout << ".";
    Sleep(500);
    cout << ".";
    Sleep(500);
    cout << " Created Successfully |";
    Sleep(1000);

    data.open("Accounts.txt", ios::trunc);
    data << acc;
    data.close();
}
void bank ::putdata()
{
    clear_screen();

    cout << endl;

    cout << "\t\t\t\t-----------------------------------------------" << endl;

    cout << "\t\t\t\tAccount :- " << acc << endl;

    cout << endl;

    char temp = middle.empty() ? '-' : middle[0];
    usr_name = first + " " + temp + "." + " " + last;

    cout << "\t\t\t\tUser Name                :-  " << setw(18) << usr_name << endl;
    cout << "\t\t\t\tAge                      :-  " << setw(18) << age << endl;
    cout << "\t\t\t\tAccount Number           :-  " << setw(18) << acc_number << endl;

    switch (acc_type)
    {
    case 'S':
        cout << "\t\t\t\tAccount Type             :-   " << setw(18) << " Saving " << endl;
        cout << "\t\t\t\tSaving Account Balance   :-  " << setw(18) << s_balance << endl;
        cout << "\t\t\t\tFixed Deposit Balance    :-  " << setw(18) << FD << endl;
        break;

    case 'C':
        cout << "\t\t\t\tAccount Type             :-   " << setw(18) << " Current " << endl;
        cout << "\t\t\t\tCurrent Account Balance  :-  " << setw(18) << c_balance << endl;
        break;
    }
    cout << "\t\t\t\tPayeble Loan Ammount     :-  " << setw(18) << loan_ammount << endl;
    cout << "\t\t\t\t-----------------------------------------------" << endl;
}

void bank ::withdraw()
{
    cout << endl;

    cout << "\t\t\t\t-----------------------------------------------" << endl;
    cout << "\t\t\t\t|                  Withdraw                   |" << endl;
    cout << "\t\t\t\t-----------------------------------------------" << endl;

    double withdraw;

    cout << "\t\t\t\t| Enter Ammount :- ";
    if (!read_amount(withdraw)) return;

    if (withdraw > 0)
    {
        switch (acc_type)
        {
        case 'S':
            if (s_balance >= withdraw)
            {
                s_balance -= withdraw;
                cout << "\t\t\t\t| Withdrawing";
                Sleep(500);
                cout << ".";
                Sleep(500);
                cout << ".";
                Sleep(500);
                cout << "." << endl;
                Sleep(500);
                cout << "\t\t\t\t| Money Withdrawed Successfully...";
            }
            else
            {
                Sleep(1500);
                cout << "\t\t\t\t| Insufficient Balance";
            }
            break;

        case 'C':
            if (c_balance >= withdraw)
            {
                c_balance -= withdraw;
                cout << "\t\t\t\t| Withdrawing";
                Sleep(500);
                cout << ".";
                Sleep(500);
                cout << ".";
                Sleep(500);
                cout << "." << endl;
                Sleep(500);
                cout << "\t\t\t\t| Money Withdrawed Successfully...";
            }
            else
            {
                Sleep(1500);
                cout << "\t\t\t\t| Insufficient Balance";
            }
            break;
        }
    }
    else
    {
        cout << "\t\t\t\t| Enter Valid Amount...";
    }
    cout << endl;
    cout << "\t\t\t\t-----------------------------------------------" << endl;
    Sleep(1500);
}
void bank ::deposit()
{
    cout << endl;

    cout << "\t\t\t\t-----------------------------------------------" << endl;
    cout << "\t\t\t\t|                   Deposit                   |" << endl;
    cout << "\t\t\t\t-----------------------------------------------" << endl;

    double deposit;
    cout << "\t\t\t\t| Enter Ammount :- ";
    if (!read_amount(deposit)) return;

    if (deposit > 0)
    {
        switch (acc_type)
        {
        case 'S':
            s_balance += deposit;
            cout << "\t\t\t\t| Depositing";
            Sleep(500);
            cout << ".";
            Sleep(500);
            cout << ".";
            Sleep(500);
            cout << "." << endl;
            Sleep(500);
            cout << "\t\t\t\t| Money Deposited Successfully...";
            break;

        case 'C':
            c_balance += deposit;
            cout << "\t\t\t\t| Depositing";
            Sleep(500);
            cout << ".";
            Sleep(500);
            cout << ".";
            Sleep(500);
            cout << "." << endl;
            Sleep(500);
            cout << "\t\t\t\t| Money Deposited Successfully...";
            break;
        }
    }
    else
    {
        cout << "\t\t\t\t| Enter Valid Amount...";
    }
    cout << endl;
    cout << "\t\t\t\t-----------------------------------------------" << endl;
    Sleep(1500);
}

void bank ::intrest(const int rate = 3)
{
    cout << endl;

    cout << "\t\t\t\t-----------------------------------------------" << endl;
    cout << "\t\t\t\t|                   Intrest                   |" << endl;
    cout << "\t\t\t\t-----------------------------------------------" << endl;

    int m;
    double intrest;

    cout << "\t\t\t\t| Enter Months :- ";
    if (!read_number(m) || m <= 0 || m > 1200) return;

    intrest = s_balance * (m / 12.0) * (rate / 100.0);

    cout << "\n\t\t\t\t| Your Intrest after " << m << " Months :- " << intrest;
    cout << endl;
    cout << "\t\t\t\t-----------------------------------------------" << endl;
    Sleep(2000);
}

void bank ::fix_deposit()
{
    cout << endl;

    cout << "\t\t\t\t-----------------------------------------------" << endl;
    cout << "\t\t\t\t|                 Fix Deposit                 |" << endl;
    cout << "\t\t\t\t-----------------------------------------------" << endl;

    cout << "\t\t\t\t| Press 1 for New Fix Deposit" << endl;
    cout << "\t\t\t\t| Press 2 for Exit Fix Deposit" << endl;
    cout << endl
         << "\t\t\t\t| Enter Your Choice :- ";

    char ch;
    ch = read_choice();
    _putch(ch);
    Sleep(600);
    cout << endl;

    switch (ch)
    {
    case '1':
        if (acc_type == 'S')
        {
            int month, ch;
            double ammount;

            cout << "\n\t\t\t\t1. Intrest on 12 Month to 24 Month :: 5% " << endl;
            cout << "\t\t\t\t2. Intrest on 24 Month to 36 Month :: 6% " << endl;
            cout << "\t\t\t\t3. Intrest on 36 Month to 48 Month :: 7% " << endl;
            cout << "\n\t\t\t\tNote Senior Cityzen get extra 0.5% Intrest  " << endl;

            cout << "\n\t\t\t\tEnter Ammount          :-    ";
            if (!read_amount(ammount)) return;

            if (ammount > 0)
            {
                if (ammount <= s_balance)
                {

                    cout << "\t\t\t\tEnter Month            :-    ";
                    if (!read_number(month) || month < 12 || month > 48)
                    {
                        cout << "Choose 12 to 48 months" << endl;
                        return;
                    }

                    if (month >= 12 && month < 24)
                        ch = 1;
                    else if (month >= 24 && month < 36)
                        ch = 2;
                    else
                        ch = 3;

                    FD += ammount;
                    s_balance -= ammount;

                    switch (ch)
                    {
                    case 1:

                        if (age >= 60)
                        {
                            FD += ammount * (month / 12.0) * (5.5 / 100.0);
                            cout << "\n\t\t\t\tAmmount After " << month << " Month's :- " << FD;
                        }
                        else
                        {
                            FD += ammount * (month / 12.0) * (5 / 100.0);
                            cout << "\n\t\t\t\tAmmount After " << month << " Month's :- " << FD;
                        }
                        break;

                    case 2:

                        if (age >= 60)
                        {
                            FD += ammount * (month / 12.0) * (6.5 / 100.0);
                            cout << "\n\t\t\t\tAmmount After " << month << " Month's :- " << FD;
                        }
                        else
                        {
                            FD += ammount * (month / 12.0) * (6 / 100.0);
                            cout << "\n\t\t\t\tAmmount After " << month << " Month's :- " << FD;
                        }
                        break;

                    case 3:

                        if (age >= 60)
                        {
                            FD += ammount * (month / 12.0) * (7.5 / 100.0);
                            cout << "\n\t\t\t\tAmmount After " << month << " Month's :- " << FD;
                        }
                        else
                        {
                            FD += ammount * (month / 12.0) * (7 / 100.0);
                            cout << "\n\t\t\t\tAmmount After " << month << " Month's :- " << FD;
                        }
                        break;

                    default:
                        cout << endl
                             << "\t\t\t\t|             -: Invalid Choice :-            |";
                    }
                }
                else
                {
                    cout << "\n\t\t\t\tInsufficient Balance";
                }
            }
            else
            {
                cout << "\t\t\t\t| Enter Valid Amount...";
            }
        }
        else
        {
            cout << "\n\t\t\t\t Current Account Can't Get Fixed Deposit";
        }
        break;

    case '2':
        s_balance += FD;
        FD -= FD;
        cout << "\n\t\t\t\t| FD Closed";
        Sleep(500);
        cout << " .";
        Sleep(500);
        cout << ".";
        Sleep(500);
        cout << ".";

        cout << endl;
        cout << "\t\t\t\t| Account Balance     :- " << s_balance << endl;
        cout << "\t\t\t\t| Fix Deposit Ammount :- " << FD;

        break;

    default:
        cout << endl
             << "\t\t\t\t|             -: Invalid Choice :-            |";
    }

    cout << endl;
    cout << "\t\t\t\t-----------------------------------------------" << endl;
    Sleep(2000);
}
void bank ::loan()
{
    cout << endl;

    cout << "\t\t\t\t-----------------------------------------------" << endl;
    cout << "\t\t\t\t|                     Loan                    |" << endl;
    cout << "\t\t\t\t-----------------------------------------------" << endl;

    cout << "\t\t\t\t| Press 1 For Take Loan...                     " << endl;
    cout << "\t\t\t\t| Press 2 For Pay  Loan...                     " << endl;
    cout << endl
         << "\t\t\t\t| Enter Your Choice :- ";

    char op;
    op = read_choice();
    _putch(op);
    Sleep(600);

    cout << endl
         << endl;

    switch (op)
    {
    case '1':
        char ch;
        int month;
        double loan;

        cout << "\t\t\t\t| Press 1 Personal Loan  (12%)" << endl;
        cout << "\t\t\t\t| Press 2 Home     Loan  (08%)" << endl;
        cout << "\t\t\t\t| Press 3 Car      Loan  (06%)" << endl;
        cout << endl
             << "\t\t\t\t| Enter Your Choice :- ";
        ch = read_choice();
        _putch(ch);
        Sleep(600);
        cout << endl
             << endl;

        cout << "\t\t\t\t| Enter Ammount :- ";
        if (!read_amount(loan)) return;
        cout << "\t\t\t\t| Enter Month's :- ";
        if (!read_number(month) || month <= 0 || month > 600) return;

        if (ch != '1' && ch != '2' && ch != '3')
        {
            cout << "Invalid loan choice" << endl;
            return;
        }
        loan_ammount += loan;
        if (acc_type == 'S') s_balance += loan;
        else if (acc_type == 'C') c_balance += loan;
        if (loan > 0)
        {
            switch (ch)
            {
            case '1':
                loan_ammount += loan * (month / 12.0) * (12.0 / 100.0);
                break;

            case '2':
                loan_ammount += loan * (month / 12.0) * (8.0 / 100.0);
                break;

            case '3':
                loan_ammount += loan * (month / 12.0) * (6.0 / 100.0);
                break;

            default:
                cout << endl
                     << "\t\t\t\t|             -: Invalid Choice :-            |";
            }
        }
        else
        {
            cout << "\t\t\t\t| Enter Valid Amount...";
        }

        cout << "\t\t\t\t| Loan Successfull";
        Sleep(500);
        cout << " .";
        Sleep(500);
        cout << ".";
        Sleep(500);
        cout << ".";

        break;

    case '2':
        if (loan_ammount <= 0)
        {
            cout << "No loan to repay" << endl;
            return;
        }
        switch (acc_type)
        {
        case 'S':
            if (loan_ammount <= s_balance)
            {
                s_balance -= loan_ammount;
                loan_ammount -= loan_ammount;

                cout << "\t\t\t\t| Loan Payed Successfull";
                Sleep(500);
                cout << " .";
                Sleep(500);
                cout << ".";
                Sleep(500);
                cout << ".";
            }
            else
            {
                Sleep(1500);
                cout << "\t\t\t\t| Insufficient Balance";
            }
            break;

        case 'C':
            if (loan_ammount <= c_balance)
            {
                c_balance -= loan_ammount;
                loan_ammount -= loan_ammount;

                cout << "\t\t\t\t| Loan Payed Successfull";
                Sleep(500);
                cout << " .";
                Sleep(500);
                cout << ".";
                Sleep(500);
                cout << ".";
            }
            else
            {
                Sleep(1500);
                cout << "\t\t\t\t| Insufficient Balance";
            }
            break;
        }
        break;

    default:
        cout << endl
             << "\t\t\t\t|             -: Invalid Choice :-            |";
    }
    cout << endl;
    cout << "\t\t\t\t-----------------------------------------------" << endl;
    Sleep(2000);
}

void bank ::transfer()
{
    cout << endl;

    cout << "\t\t\t\t-----------------------------------------------" << endl;
    cout << "\t\t\t\t|                   Transfer                  |" << endl;
    cout << "\t\t\t\t-----------------------------------------------" << endl;

    double ammount;
    int account;

    cout << "\t\t\t\t| Enter Account :- ";
    if (!read_number(account) || account <= 0) return;
    cout << "\t\t\t\t| Enter Ammount :- ";
    if (!read_amount(ammount)) return;

    if (account == acc)
    {
        cout << "Choose a different account" << endl;
        return;
    }
    bank temp(false);
    if (!temp.file_open(account))
    {
        cout << "Account could not be loaded" << endl;
        return;
    }

    switch (acc_type)
    {
    case 'S':

        if (ammount <= s_balance)
        {


            switch (temp.acc_type)
            {
            case 'S':
                temp.s_balance += ammount;
                break;

            case 'C':
                temp.c_balance += ammount;
                break;
            }

            if (!temp.file_creation(account)) return;
            s_balance -= ammount;

            cout << "\t\t\t\t| Transfering";
            Sleep(500);
            cout << ".";
            Sleep(500);
            cout << ".";
            Sleep(500);
            cout << "." << endl;
            Sleep(500);
            cout << "\t\t\t\t| Money Transfered Successfully...";
        }
        else
        {
            cout << "\t\t\t\t| Not Enough Balance in Account";
            Sleep(500);
            cout << ".";
            Sleep(500);
            cout << ".";
            Sleep(500);
            cout << ".";
            Sleep(500);
        }
        break;

    case 'C':

        if (ammount <= c_balance)
        {


            switch (temp.acc_type)
            {
            case 'S':
                temp.s_balance += ammount;
                break;

            case 'C':
                temp.c_balance += ammount;
                break;
            }

            if (!temp.file_creation(account)) return;
            c_balance -= ammount;

            cout << "\t\t\t\t| Transfering";
            Sleep(500);
            cout << ".";
            Sleep(500);
            cout << ".";
            Sleep(500);
            cout << "." << endl;
            Sleep(500);
            cout << "\t\t\t\t| Money Transfered Successfully...";
        }
        else
        {
            cout << "\t\t\t\t| Not Enough Balance in Account";
            Sleep(500);
            cout << ".";
            Sleep(500);
            cout << ".";
            Sleep(500);
            cout << ".";
            Sleep(500);
        }
        break;
    }
    cout << endl;
    cout << "\t\t\t\t-----------------------------------------------" << endl;
    Sleep(1500);
}

void bank ::enter()
{
    string TPIN;
    string TPASS;
    int attempt = 0;
    char ch1;

    do
    {
        cout << endl;
        TPIN.clear();
        cout << "\t\t\t\t| Enter     Pin    (4 Digit)      :-    ";
        TPIN = read_secret();

        if (TPIN == OPIN)
        {
            switch (acc_type)
            {
            case 'S':
                do
                {
                    putdata();

                    ch1 = options(attempt);

                    putdata();
                } while (ch1 == 'Y');
                break;

            case 'C':
                do
                {
                    putdata();

                    ch1 = options(attempt);

                    putdata();
                } while (ch1 == 'Y');
                break;
            }
        }
        else
        {
            cout << "\n\n\t\t\t\t         X-X-X-XWrong PIN X-X-X-X" << endl;
            attempt++;
            cout << "\t\t\t\t        " << attempt << " Wrong Attempt [Max :- 3] " << endl;
            Sleep(1000);

            if (attempt == 3)
            {
                cout << endl;
                TPASS.clear();
                cout << "\t\t\t\t| Enter your Password           :-    ";
                TPASS = read_secret();
                if (TPASS == OPASS)
                {
                    switch (acc_type)
                    {
                    case 'S':
                        do
                        {
                            putdata();

                            ch1 = options(attempt);

                            putdata();
                        } while (ch1 == 'Y');
                        break;

                    case 'C':
                        do
                        {
                            putdata();

                            ch1 = options(attempt);

                            putdata();
                        } while (ch1 == 'Y');
                        break;
                    }
                }
                else
                {
                    cout << "\n\n\t\t\t\t     X-X-X-XWrong PASSWORD X-X-X-X" << endl;
                    Sleep(1000);
                }
            }
        }
    } while (attempt < 3);
}
char bank ::options(int &a)
{
    char ch;

    switch (acc_type)
    {
    case 'S':

        cout << endl
             << "\t\t\t\t       -: Press 1 for Withdraw Money  :- " << endl;
        cout << "\t\t\t\t       -: Press 2 for Deposit  Money  :- " << endl;
        cout << "\t\t\t\t       -: Press 3 for Change Password :- " << endl;
        cout << "\t\t\t\t       -: Press 4 for Change PIN      :- " << endl;
        cout << "\t\t\t\t       -: Press 5 for Transfer Money  :- " << endl;
        cout << "\t\t\t\t       -: Press 6 for Fix_Deposit...  :- " << endl;
        cout << "\t\t\t\t       -: Press 7 for About Loan...   :- " << endl;
        cout << "\t\t\t\t       -: Press 8 to View an Intrest  :- " << endl;
        cout << "\t\t\t\t       -: Press 9 to Log Out          :- " << endl;
        cout << endl
             << "\t\t\t\t\t      Enter Your Choice :- ";

        ch = read_choice();
        _putch(ch);
        Sleep(1000);
        cout << endl;

        switch (ch)
        {
        case '1':
            withdraw();
            file_creation();
            return ('Y');
            break;

        case '2':
            deposit();
            file_creation();
            return ('Y');
            break;

        case '3':
            cout << endl;
            cout << "\t\t\t\t-----------------------------------------------" << endl;
            PASSWORd();
            cout << "\t\t\t\t-----------------------------------------------" << endl;
            file_creation();
            Sleep(1000);
            return ('Y');
            break;

        case '4':
            cout << endl;
            cout << "\t\t\t\t-----------------------------------------------" << endl;
            set_pin();
            cout << "\t\t\t\t-----------------------------------------------" << endl;
            file_creation();
            Sleep(1000);
            return ('Y');
            break;

        case '5':
            transfer();
            file_creation();
            return ('Y');
            break;

        case '6':
            fix_deposit();
            file_creation();
            return ('Y');
            break;

        case '7':
            loan();
            file_creation();
            return ('Y');
            break;

        case '8':
            intrest(5);
            file_creation();
            return ('Y');
            break;

        case '9':
            a = 3;
            return ('N');
            break;

        default:
            cout << endl
                 << "\t\t\t\t|             -: Invalid Choice :-            |";
            Sleep(2000);
            return ('Y');
        }
        break;

    case 'C':

        cout << endl
             << "\t\t\t\t       -: Press 1 for Withdraw Money  :- " << endl;
        cout << "\t\t\t\t       -: Press 2 for Deposit  Money  :- " << endl;
        cout << "\t\t\t\t       -: Press 3 for Change Password :- " << endl;
        cout << "\t\t\t\t       -: Press 4 for Change PIN      :- " << endl;
        cout << "\t\t\t\t       -: Press 5 for Transfer Money  :- " << endl;
        cout << "\t\t\t\t       -: Press 6 for About Loan...   :- " << endl;
        cout << "\t\t\t\t       -: Press 7 to Log Out          :- " << endl;
        cout << endl
             << "\t\t\t\t\t      Enter Your Choice :- ";

        ch = read_choice();
        _putch(ch);
        Sleep(1000);
        cout << endl;

        switch (ch)
        {
        case '1':
            withdraw();
            file_creation();
            return ('Y');
            break;

        case '2':
            deposit();
            file_creation();
            return ('Y');
            break;

        case '3':
            cout << endl;
            cout << "\t\t\t\t-----------------------------------------------" << endl;
            PASSWORd();
            cout << "\t\t\t\t-----------------------------------------------" << endl;
            file_creation();
            Sleep(1000);
            return ('Y');
            break;

        case '4':
            cout << endl;
            cout << "\t\t\t\t-----------------------------------------------" << endl;
            set_pin();
            cout << "\t\t\t\t-----------------------------------------------" << endl;
            file_creation();
            Sleep(1000);
            return ('Y');
            break;

        case '5':
            transfer();
            file_creation();
            return ('Y');
            break;

        case '6':
            loan();
            file_creation();
            return ('Y');
            break;

        case '7':
            a = 3;
            return ('N');
            break;

        default:
            cout << endl
                 << "\t\t\t\t|             -: Invalid Choice :-            |";
            Sleep(2000);
            return ('Y');
        }
        break;
    }

    return ('\0');
}

int bank ::account;

int run_bank()
{
    srand(static_cast<unsigned>(time(nullptr)));
    clear_screen();

    cout << fixed << setprecision(2);

    int ch, op, n, m, choice;
    char ch2 = 'Y';

    unique_ptr<bank[]> b;

    ifstream open_file("Accounts.txt");

    if (open_file.fail())
    {
        ofstream create_file("Accounts.txt");
        m = 0;
        create_file << m;
        // open_file >> m;
    }
    else
    {
        if (!(open_file >> m) || m < 0 || m > 100000)
        {
            cerr << "Invalid account count" << endl;
            return 1;
        }
    }

    cout << "\n\t\t\t\tChecking Data";
    Sleep(500);
    cout << ".";
    Sleep(500);
    cout << ".";
    Sleep(500);
    cout << "." << endl;
    Sleep(500);
    clear_screen();

    cout << "\n\t\t\t\t" << m << " Old Account Data Found ";

    cout << endl;
    cout << "\n\t\t\t\tPress 1 For Create new Account Data ";
    cout << "\n\t\t\t\tPress 2 For  Use  Old  Account Data ";
    cout << endl;
    cout << "\n\t\t\t\tIn which Data you want to open  :- ";
    if (!read_number(choice) || (choice != 1 && choice != 2)) return 1;

    switch (choice)
    {
    case 1:
        clear_screen();

        cout << "\n\t\t\t\tHow many new Account's want to Create :- ";
        if (!read_number(n) || n <= 0 || n > 1000) return 1;

        if (m > 0)
        {
            b.reset(new bank[n + m]);

            // for (int i = 0; i < m; i++)
            // {
            //     b[i].file_open();
            // }

            for (int i = m; i < m + n; i++)
            {
                clear_screen();
                b[i].getdata();
                b[i].file_creation();
            }
        }
        else
        {
            b.reset(new bank[n]);
            for (int i = 0; i < n; i++)
            {
                clear_screen();
                b[i].getdata();
                b[i].file_creation();
            }
        }

        break;

    case 2:
        if (m > 0)
        {
            clear_screen();

            b.reset(new bank[m]);

            // for (int i = 0; i < m; i++)
            // {
            //     b[i].file_open();
            // }

            do
            {
                for (int i = 0; i < m; i++)
                {
                    if (!b[i].file_open())
                    {
                        cerr << "Could not load account " << i + 1 << endl;
                        return 1;
                    }
                }

                clear_screen();

                cout << "\n\t\t\t\tTotal Bank Account's              :-    " << m << endl;

                cout << "\n\t\t\t\tEnter Account you want to Operate :-    ";
                if (!read_number(op)) continue;
                cout << endl;

                if (op < m + 1 && op > 0)
                {
                    b[op - 1].enter();
                }
                else
                {
                    cout << "\n\t\t\t\tNo Bank Account Detected " << endl;
                    Sleep(1500);
                }

                clear_screen();

                do
                {
                    cout << "\n\t\t\t\tChange Operating Account ? [Y/N]  :-    ";
                                ch2 = read_choice();
                    _putch(ch2);
                    Sleep(1000);
                } while (ch2 != 'Y' && ch2 != 'N');

            } while (ch2 == 'Y');
        }
        else
        {
            clear_screen();
            cout << "\n\t\t\t\tNo Old Account Data Found";
            Sleep(500);
            cout << ".";
            Sleep(500);
            cout << ".";
            Sleep(500);
            cout << "." << endl;
            Sleep(2000);
        }
        break;
    }
    return 0;
}

int main()
{
    try { return run_bank(); }
    catch (const exception &error)
    {
        cerr << error.what() << endl;
        return 1;
    }
}
