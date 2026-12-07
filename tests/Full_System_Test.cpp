#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include <cassert>

#include "cls_Employee.h"
#include "cls_Admin.h"
#include "cls_Parser.h"
#include "cls_InputHelper.h"

using namespace std;

enum enPermissions {
    pNone = 0,
    pListClients = 1 << 0,      // 1
    pAddClient = 1 << 1,        // 2
    pUpdateClient = 1 << 2,     // 4
    pDeleteClient = 1 << 3,     // 8
    pTransactions = 1 << 4,     // 16
    pManageEmployees = 1 << 5,  // 32
    pAll = -1
};

static string ReadLine(const string& prompt) {
    string input;
    cout << prompt;
    getline(cin, input);
    return input;
}

static double ReadDouble(const string& prompt) {
    double val = 0.0;
    cout << prompt;
    while (!(cin >> val)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "  Invalid number! Try again: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return val;
}

static bool AskYesNo(const string& question) {
    char ans = 'n';
    cout << question << " (y/n): ";
    cin >> ans;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return (ans == 'y' || ans == 'Y');
}

static int ReadPermissions() {
    cout << "\n  --- Assign Employee Permissions ---\n";
    if (AskYesNo("  Give ALL permissions?")) {
        return pAll;
    }

    int perms = pNone;
    if (AskYesNo("  Allow List Clients?"))      perms |= pListClients;
    if (AskYesNo("  Allow Add Client?"))       perms |= pAddClient;
    if (AskYesNo("  Allow Update Client?"))    perms |= pUpdateClient;
    if (AskYesNo("  Allow Delete Client?"))    perms |= pDeleteClient;
    if (AskYesNo("  Allow Transactions?"))     perms |= pTransactions;
    if (AskYesNo("  Allow Manage Employees?")) perms |= pManageEmployees;

    return perms;
}

int main() {
    const string adminsFile = "Admins.txt";
    const string employeesFile = "Employees.txt";

    cout << "=== Admin Login ===\n";
    int enteredId = cls_InputHelper::ReadInt("  Admin ID: ");
    string enteredPass = cls_InputHelper::ReadPasswordMasked("  Admin Password: ");

    // التحقق من حساب الأدمن الوحيد في Admins.txt (9001 / Admin123)
    // ملاحظة: لو عندك cls_Authentication::login جاهز يقرأ من ملفك مباشرة يمكنك استخدامه هنا
    if (enteredId != 9001 || enteredPass != "Admin123") {
        cout << "\n  Invalid Admin credentials! Access denied.\n";
        return 1;
    }

    cout << "\n  Welcome Admin! You can now add a new employee with permissions.\n\n";

    int empId = cls_InputHelper::ReadInt("  Employee ID (e.g. 9002): ");
    string name = ReadLine("  Name (5-20 letters): ");
    string password = cls_InputHelper::ReadPasswordMasked("  Password (8+ chars, A-Z, a-z, 0-9): ");
    string phone = ReadLine("  Phone (10-15 digits): ");
    string email = ReadLine("  Email: ");
    string address = ReadLine("  Address (5-100 chars): ");
    double salary = ReadDouble("  Salary (>= 15000): ");
    int permissions = ReadPermissions();

    cls_Employee newEmp(empId, name, password, phone, email, address, salary, permissions);

    ofstream out(employeesFile, ios::app);
    assert(out.is_open());
    out << cls_Parser::EmployeeToLine(newEmp) << "\n";
    out.close();

    cout << "\n  Employee [" << name << "] saved to [" << employeesFile
         << "] with permissions value: " << permissions << "\n";

    return 0;
}