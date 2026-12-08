# Student Expense Tracker (C++)

A beginner-friendly command-line application for recording and analysing daily expenses. It stores data locally so expenses remain available after the program closes.

## Features
- Add an expense with date, category, description and amount
- View all saved expenses
- Calculate total spending
- View a monthly summary (`YYYY-MM`)
- View category-wise totals
- Find the highest expense
- Delete an expense by its ID
- Persistent storage using a text file (`expenses.txt`)
- Basic validation for menu choices and amounts

## Requirements
- A C++ compiler that supports C++17 (GCC, Clang or MSVC)

## Compile and run

### Windows (MinGW / g++)
Open PowerShell in this folder:

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o expense_tracker.exe
.\expense_tracker.exe
```

### macOS / Linux

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o expense_tracker
./expense_tracker
```

The program creates `expenses.txt` in the current working directory when the first expense is saved. Keep this file if you want to retain your records.

## Date format
Enter dates as `YYYY-MM-DD`, for example `2026-12-08`. Monthly summaries use `YYYY-MM`, for example `2026-12`.

## Data and privacy
All expense data is stored locally in a plain text file. It is not uploaded anywhere. Do not commit your personal `expenses.txt` file to a public repository.

## Concepts demonstrated
- `struct` for grouping expense data
- `vector` for storing a flexible list of expenses
- Functions for separating program tasks
- Loops and conditionals for menu-driven interaction
- File streams for loading and saving records
- Searching and sorting with standard library algorithms
- Input validation and basic error handling

## Possible future improvements
- Validate calendar dates strictly
- Export summaries to CSV
- Add budgets and budget warnings
- Add unit tests
- Build a graphical interface
