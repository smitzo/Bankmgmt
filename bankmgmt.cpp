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
#include <conio.h>
#include <string>
#include <windows.h>
#include <fstream>

using namespace std;



class bank
{
private:
    string first, middle, last, usr_name;
    string acc_number;
    string OPASS;
    string OPIN;

    ofstream data;
    ifstream DATA;

    char acc_type;
    float s_balance = 0, c_balance = 0, loan_ammount = 0, FD = 0;
    short age, acc;

    void acc_num_generator()
    {
        srand(time(0));

        const string range = "0123456789";
        string number;
        char temp;

