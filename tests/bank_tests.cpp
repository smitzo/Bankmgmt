#include <functional>
#define BANKMGMT_TEST
#define main bank_program_main
#include "../bankmgmt.cpp"
#undef main
#include <cassert>
#include <sstream>
#include <cstdio>

struct bank_tests
{
    static void input(const string &text, const function<void()> &action)
    {
        istringstream stream(text);
        auto *previous = cin.rdbuf(stream.rdbuf());
        cin.clear();
        action();
        cin.rdbuf(previous);
        cin.clear();
    }

    static bank *make(char type, int number, double balance)
    {
        bank *value = new bank(false);
        value->first = "Test";
        value->middle = "M";
        value->last = "User";
        value->age = 30;
        value->OPASS = "example";
        value->OPIN = "1234";
        value->acc_type = type;
        value->acc = number;
        value->acc_number = "TEST" + to_string(number);
        if (type == 'S') value->s_balance = balance;
        else value->c_balance = balance;
        return value;
    }

    static void run()
    {
        unique_ptr<bank> savings(make('S', 1, 1000));
        unique_ptr<bank> current(make('C', 2, 500));
        input("50", [&] { savings->deposit(); });
        assert(savings->s_balance == 1050);
        input("-10", [&] { savings->deposit(); });
        input("wrong", [&] { savings->deposit(); });
        assert(savings->s_balance == 1050);
        input("50", [&] { savings->withdraw(); });
        input("2000", [&] { savings->withdraw(); });
        input("-10", [&] { savings->withdraw(); });
        assert(savings->s_balance == 1000);
        input("50", [&] { current->deposit(); });
        input("25", [&] { current->withdraw(); });
        assert(current->c_balance == 525);
        assert(current->file_creation());
        const int counter = bank::account;
        input("2\n100", [&] { savings->transfer(); });
        assert(savings->s_balance == 900);
        assert(current->file_open());
        assert(current->c_balance == 625);
        assert(bank::account == counter);
        input("1\n100", [&] { savings->transfer(); });
        input("999\n100", [&] { savings->transfer(); });
        input("2\n-100", [&] { savings->transfer(); });
        assert(savings->s_balance == 900);
        assert(savings->file_creation());
        input("1\n25", [&] { current->transfer(); });
        assert(current->c_balance == 600);
        assert(savings->file_open());
        assert(savings->s_balance == 925);

        input("1\n100\n6", [&] { savings->fix_deposit(); });
        assert(savings->FD == 0 && savings->s_balance == 925);
        input("1\n100\n12", [&] { savings->fix_deposit(); });
        assert(savings->FD == 105 && savings->s_balance == 825);
        input("1\n100\n12", [&] { savings->fix_deposit(); });
        assert(savings->FD == 210 && savings->s_balance == 725);
        input("2", [&] { savings->fix_deposit(); });
        assert(savings->FD == 0 && savings->s_balance == 935);
        savings->age = 60;
        input("1\n100\n12", [&] { savings->fix_deposit(); });
        assert(savings->FD == 105.5);

        input("1\n1\n100\n12", [&] { current->loan(); });
        assert(current->c_balance == 700 && current->loan_amount == 112);
        input("1\n9\n100\n12", [&] { current->loan(); });
        input("1\n1\n-100", [&] { current->loan(); });
        input("1\n1\n100\n-12", [&] { current->loan(); });
        assert(current->c_balance == 700 && current->loan_amount == 112);
        input("2", [&] { current->loan(); });
        assert(current->c_balance == 588 && current->loan_amount == 0);
        input("2", [&] { current->loan(); });
        assert(current->c_balance == 588);

        assert(current->file_creation());
        current->c_balance = 0;
        assert(current->file_open());
        assert(current->c_balance == 588);
        { ofstream damaged("Account_2.txt"); damaged << "broken"; }
        assert(!current->file_open());
        assert(current->c_balance == 588);
        current->c_balance = -5;
        assert(current->file_creation());
        current->c_balance = 588;
        assert(!current->file_open());
        assert(current->c_balance == 588);
        string name = "tEsT";
        current->correction(name);
        assert(name == "Test");
        input("abc\n12\n1234", [&] { current->set_pin(); });
        assert(current->OPIN == "1234");
        input("12\b34\n", [&] { assert(read_secret() == "134"); });
        bool ended = false;
        input("", [&] { try { read_choice(); } catch (const runtime_error &) { ended = true; } });
        assert(ended);
        remove("Account_1.txt");
        remove("Account_2.txt");
    }
};

int main()
{
    bank_tests::run();
    cout << "Bank checks passed" << endl;
}
