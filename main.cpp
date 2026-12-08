#include <algorithm>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>
#include <fstream>

using namespace std;

// Each expense is stored as one object.
struct Expense {
    int id{};
    string date;        // YYYY-MM-DD
    string category;
    string description;
    double amount{};
};

const string DATA_FILE = "expenses.txt";

// Read a whole line safely, including spaces.
string readLine(const string& prompt) {
    cout << prompt;
    string value;
    getline(cin, value);
    return value;
}

// Read a positive number and reject invalid input.
double readAmount() {
    while (true) {
        cout << "Amount (Rs): ";
        string line;
        getline(cin, line);
        stringstream ss(line);
        double amount;
        char extra;
        if (ss >> amount && !(ss >> extra) && amount > 0) {
            return amount;
        }
        cout << "Please enter a valid amount greater than 0.\n";
    }
}

// Convert a string to a number only if the entire input is valid.
int readMenuChoice() {
    while (true) {
        cout << "\nChoose an option: ";
        string line;
        getline(cin, line);
        stringstream ss(line);
        int choice;
        char extra;
        if (ss >> choice && !(ss >> extra)) return choice;
        cout << "Please enter a valid menu number.\n";
    }
}

// Keep the text-file format simple: replace the separator if a user types it.
string cleanField(string value) {
    replace(value.begin(), value.end(), '|', '/');
    return value;
}

vector<Expense> loadExpenses() {
    vector<Expense> expenses;
    ifstream file(DATA_FILE);
    if (!file) return expenses; // First run: no data file yet.

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string idText, date, category, description, amountText;
        if (!getline(ss, idText, '|') || !getline(ss, date, '|') ||
            !getline(ss, category, '|') || !getline(ss, description, '|') ||
            !getline(ss, amountText)) {
            continue; // Ignore an incomplete/corrupt line.
        }

        try {
            Expense e;
            e.id = stoi(idText);
            e.date = date;
            e.category = category;
            e.description = description;
            e.amount = stod(amountText);
            if (e.id > 0 && e.amount > 0) expenses.push_back(e);
        } catch (...) {
            // Ignore malformed records instead of crashing the application.
        }
    }
    return expenses;
}

bool saveExpenses(const vector<Expense>& expenses) {
    ofstream file(DATA_FILE);
    if (!file) {
        cerr << "Error: Could not save data. Check folder permissions.\n";
        return false;
    }

    file << fixed << setprecision(2);
    for (const Expense& e : expenses) {
        file << e.id << '|' << cleanField(e.date) << '|'
             << cleanField(e.category) << '|' << cleanField(e.description)
             << '|' << e.amount << '\n';
    }
    return static_cast<bool>(file);
}

int nextId(const vector<Expense>& expenses) {
    int largest = 0;
    for (const Expense& e : expenses) largest = max(largest, e.id);
    return largest + 1;
}

void addExpense(vector<Expense>& expenses) {
    cout << "\n--- Add an expense ---\n";
    string date = readLine("Date (YYYY-MM-DD): ");
    string category = readLine("Category (Food/Travel/Shopping/etc.): ");
    string description = readLine("Description: ");

    if (date.empty() || category.empty() || description.empty()) {
        cout << "Date, category and description cannot be empty. Expense not added.\n";
        return;
    }

    Expense e{nextId(expenses), cleanField(date), cleanField(category),
              cleanField(description), readAmount()};
    expenses.push_back(e);
    if (saveExpenses(expenses)) {
        cout << "Expense added successfully! (ID: " << e.id << ")\n";
    }
}

void showExpenses(const vector<Expense>& expenses) {
    cout << "\n--- All expenses ---\n";
    if (expenses.empty()) {
        cout << "No expenses recorded yet.\n";
        return;
    }

    cout << left << setw(6) << "ID" << setw(13) << "Date"
         << setw(16) << "Category" << setw(28) << "Description"
         << right << setw(12) << "Amount (Rs)" << '\n';
    cout << string(75, '-') << '\n';
    cout << fixed << setprecision(2);
    for (const Expense& e : expenses) {
        cout << left << setw(6) << e.id << setw(13) << e.date
             << setw(16) << e.category << setw(28) << e.description
             << right << setw(12) << e.amount << '\n';
    }
}

void showTotal(const vector<Expense>& expenses) {
    double total = 0;
    for (const Expense& e : expenses) total += e.amount;
    cout << fixed << setprecision(2)
         << "\nTotal spending: Rs " << total << '\n';
}

void monthlySummary(const vector<Expense>& expenses) {
    cout << "\n--- Monthly summary ---\n";
    string month = readLine("Enter month (YYYY-MM): ");
    if (month.size() != 7 || month[4] != '-') {
        cout << "Please use the YYYY-MM format, for example 2026-12.\n";
        return;
    }

    double total = 0;
    int count = 0;
    for (const Expense& e : expenses) {
        if (e.date.size() >= 7 && e.date.substr(0, 7) == month) {
            total += e.amount;
            ++count;
        }
    }
    cout << fixed << setprecision(2) << "Expenses found: " << count
         << "\nTotal for " << month << ": Rs " << total << '\n';
}

void categorySummary(const vector<Expense>& expenses) {
    cout << "\n--- Category-wise spending ---\n";
    if (expenses.empty()) {
        cout << "No expenses recorded yet.\n";
        return;
    }

    vector<pair<string, double>> totals;
    for (const Expense& e : expenses) {
        auto it = find_if(totals.begin(), totals.end(), [&](const auto& item) {
            return item.first == e.category;
        });
        if (it == totals.end()) totals.push_back({e.category, e.amount});
        else it->second += e.amount;
    }

    sort(totals.begin(), totals.end(), [](const auto& a, const auto& b) {
        return a.second > b.second;
    });
    cout << fixed << setprecision(2);
    for (const auto& item : totals)
        cout << left << setw(20) << item.first << "Rs " << item.second << '\n';
}

void highestExpense(const vector<Expense>& expenses) {
    cout << "\n--- Highest expense ---\n";
    if (expenses.empty()) {
        cout << "No expenses recorded yet.\n";
        return;
    }
    const Expense& e = *max_element(expenses.begin(), expenses.end(),
        [](const Expense& a, const Expense& b) { return a.amount < b.amount; });
    cout << fixed << setprecision(2) << "ID: " << e.id
         << " | " << e.date << " | " << e.category
         << " | " << e.description << " | Rs " << e.amount << '\n';
}

void deleteExpense(vector<Expense>& expenses) {
    cout << "\n--- Delete an expense ---\n";
    if (expenses.empty()) {
        cout << "There are no expenses to delete.\n";
        return;
    }
    int id;
    while (true) {
        cout << "Enter expense ID: ";
        string line;
        getline(cin, line);
        stringstream ss(line);
        char extra;
        if (ss >> id && !(ss >> extra)) break;
        cout << "Please enter a valid ID.\n";
    }

    auto it = find_if(expenses.begin(), expenses.end(),
                      [id](const Expense& e) { return e.id == id; });
    if (it == expenses.end()) {
        cout << "No expense found with that ID.\n";
        return;
    }
    expenses.erase(it);
    if (saveExpenses(expenses)) cout << "Expense deleted successfully.\n";
}

void printMenu() {
    cout << "\n========== STUDENT EXPENSE TRACKER ==========\n"
         << "1. Add an expense\n"
         << "2. View all expenses\n"
         << "3. Show total spending\n"
         << "4. Monthly summary\n"
         << "5. Category-wise summary\n"
         << "6. Find highest expense\n"
         << "7. Delete an expense\n"
         << "0. Exit\n"
         << "=============================================\n";
}

int main() {
    vector<Expense> expenses = loadExpenses();
    cout << "Welcome! Your saved expenses have been loaded.\n";

    while (true) {
        printMenu();
        int choice = readMenuChoice();
        switch (choice) {
            case 1: addExpense(expenses); break;
            case 2: showExpenses(expenses); break;
            case 3: showTotal(expenses); break;
            case 4: monthlySummary(expenses); break;
            case 5: categorySummary(expenses); break;
            case 6: highestExpense(expenses); break;
            case 7: deleteExpense(expenses); break;
            case 0:
                cout << "Your data is saved. Goodbye!\n";
                return 0;
            default:
                cout << "Choose a number from 0 to 7.\n";
        }
    }
}
