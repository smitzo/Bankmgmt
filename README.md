# Bank management

A C++ console project by Tirth Jasoliya and Smit Joshi. It uses a bank class to manage savings and current accounts stored in local text files.

## Features

- Create accounts and sign in with a PIN or password fallback.
- Deposit, withdraw and transfer money between accounts.
- Open and close fixed deposits and estimate savings interest.
- Take a personal, home or car loan and repay the balance.
- Change account passwords and PINs.
- Reject invalid amounts, missing transfer accounts and damaged records.

## Build and run

Use a C++11 compiler and CMake on Linux or Windows:

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
./build/bankmgmt
```

On Windows, run the executable from the build output directory. A direct Linux build also works:

```sh
g++ -std=c++11 -Wall -Wextra -Wpedantic bankmgmt.cpp -o bankmgmt
./bankmgmt
```

Run from the same directory each time to reuse saved accounts. Choose 1 to create accounts or 2 to load existing ones. Account selection uses the numeric file ID, starting at 1. Savings accounts use S and current accounts use C.

## Project limits

This is a learning project, not software for real banking. Credentials are stored in plain text. Transfers update separate files and are not crash-safe transactions. Money uses floating point, and interest is a simple estimate applied immediately rather than a dated financial ledger. Keep only fictional data in the program. Account files are ignored by Git.

Linux users can set BANKMGMT_NO_DELAY=1 to skip display pauses during testing.
