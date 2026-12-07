#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include "cls_Screen.h"
#include "cls_InputHelper.h"
#include "cls_Admin.h"
#include "cls_Parser.h"

using namespace std;

class cls_RegisterScreen : protected cls_Screen {
private:
    static string _ReadLine(const string& prompt) {
        string input;
        cout << prompt;
        getline(cin, input);
        return input;
    }

    static double _ReadDouble(const string& prompt) {
        double val = 0.0;
        cout << prompt;
        while (!(cin >> val)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\033[1;31m  Invalid number! Try again: \033[0m";
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return val;
    }

public:
    static void ShowRegisterScreen(const string& fileName = "Employees.txt") {
        _DrawScreenHeader("Create Account", "Register a new staff/admin account");

        int id = cls_InputHelper::ReadInt("  Enter ID (e.g. 9001): ");
        string name = _ReadLine("  Enter Name (5-20 letters): ");
        string password = cls_InputHelper::ReadPasswordMasked("  Enter Password (8+ chars, A-Z, a-z, 0-9): ");
        string phone = _ReadLine("  Enter Phone (10-15 digits): ");
        string email = _ReadLine("  Enter Email: ");
        string address = _ReadLine("  Enter Address (5-100 chars): ");
        double salary = _ReadDouble("  Enter Salary (>= 15000): ");

        cls_Admin newAccount(id, name, password, phone, email, address, salary);

        // تحويل البيانات إلى سطر مفصول بـ #//# وحفظه فعلياً في الملف
        string line = cls_Parser::EmployeeToLine(newAccount);

        ofstream outFile(fileName, ios::app);
        if (outFile.is_open()) {
            outFile << line << "\n";
            outFile.close();

            _PrintSuccessColor();
            cout << "\n  Account saved to [" << fileName << "] successfully!\n";
            cout << "  You can now log in with ID: " << id << "\n\n";
            _ResetColor();
        } else {
            _PrintErrorColor();
            cout << "\n  Error: Could not open [" << fileName << "] for writing!\n\n";
            _ResetColor();
        }
    }
};