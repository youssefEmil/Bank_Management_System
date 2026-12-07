
#pragma once

#include <iostream>
#include <limits>
#include <string>
#include <utility>

#include "../../core/cls_Validation.h"
#include "../../core/cls_Employee.h"

using namespace std;

class cls_EmployeeScreenHelpers
{
private:
    cls_EmployeeScreenHelpers() = default;

public:
    static void ClearInputLine()
    {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    static int ReadInt(const string& prompt)
    {
        int value;

        while (true)
        {
            cout << prompt;

            if (cin >> value)
            {
                ClearInputLine();
                return value;
            }

            cout << "Invalid number. Try again.\n";

            cin.clear();
            ClearInputLine();
        }
    }

    static double ReadDouble(const string& prompt)
    {
        double value;

        while (true)
        {
            cout << prompt;

            if (cin >> value)
            {
                ClearInputLine();
                return value;
            }

            cout << "Invalid number. Try again.\n";

            cin.clear();
            ClearInputLine();
        }
    }

    static string ReadLine(const string& prompt)
    {
        string value;

        cout << prompt;
        getline(cin, value);

        return value;
    }

    static bool ReadYesNo(const string& prompt)
    {
        char answer;

        while (true)
        {
            cout << prompt;

            if (cin >> answer)
            {
                ClearInputLine();

                if (answer == 'y' || answer == 'Y')
                    return true;

                if (answer == 'n' || answer == 'N')
                    return false;
            }
            else
            {
                cin.clear();
                ClearInputLine();
            }

            cout << "Please enter Y or N.\n";
        }
    }

    static bool ReadValidName(string& value)
    {
        while (true)
        {
            value = ReadLine("Name: ");

            if (cls_Validation::IsValidName(value))
                return true;

            cout << "Invalid name. Use 5-20 letters and spaces.\n";
        }
    }

    static bool ReadValidPassword(string& value)
    {
        while (true)
        {
            value = ReadLine("Password: ");

            if (cls_Validation::IsValidPassword(value))
                return true;

            cout << "Invalid password. Use 8-20 characters with uppercase, lowercase and a digit.\n";
        }
    }

    static bool ReadValidPhone(string& value)
    {
        while (true)
        {
            value = ReadLine("Phone: ");

            if (cls_Validation::IsValidPhone(value))
                return true;

            cout << "Invalid phone. Use 10-15 digits (optional +).\n";
        }
    }

    static bool ReadValidAddress(string& value)
    {
        while (true)
        {
            value = ReadLine("Address: ");

            if (cls_Validation::IsValidAddress(value))
                return true;

            cout << "Invalid address. Length must be 5-100 characters.\n";
        }
    }

    static double ReadValidSalary()
    {
        while (true)
        {
            double salary = ReadDouble("Salary (minimum 15000): ");

            if (cls_Validation::IsValidSalary(salary))
                return salary;

            cout << "Invalid salary. It must be at least 15000.\n";
        }
    }

    static int ReadPermissions()
    {
        cout << "\nChoose permissions (Y/N):\n";
        cout << "1. List Clients\n";
        cout << "2. Find Client\n";
        cout << "3. Add Client\n";
        cout << "4. Update Client\n";
        cout << "5. Delete Client\n";
        cout << "6. Transactions\n";
        cout << "7. Manage Employees\n";

        cout << "Note: Admin's All (-1) permission is not assignable to employees here.\n\n";

        const int permissionValues[] = { 1, 2, 4, 8, 16, 32, 64 };

        int permissions = 0;

        for (int i = 0; i < 7; ++i)
        {
            string prompt = "Grant " + to_string(i + 1) + "? (y/n): ";

            if (ReadYesNo(prompt))
                permissions |= permissionValues[i];
        }

        return permissions;
    }

    static void PrintPermissions(int permissions)
    {
        if (permissions == -1)
        {
            cout << "All";
            return;
        }

        bool first = true;

        const pair<int, string> names[] =
        {
            { 1, "List Clients" },
            { 2, "Find Client" },
            { 4, "Add Client" },
            { 8, "Update Client" },
            { 16, "Delete Client" },
            { 32, "Transactions" },
            { 64, "Manage Employees" }
        };

        for (const auto& item : names)
        {
            if ((permissions & item.first) == item.first)
            {
                if (!first)
                    cout << ", ";

                cout << item.second;
                first = false;
            }
        }

        if (first)
            cout << "No permissions";
    }

    static void DisplayEmployee(const cls_Employee& employee)
    {
        cout << "\n========== Employee Information ==========\n";

        cout << "ID: " << employee.Get_ID() << '\n';
        cout << "Name: " << employee.Get_Name() << '\n';
        cout << "Phone: " << employee.Get_Phone() << '\n';
        cout << "Email: " << employee.Get_Email() << '\n';
        cout << "Address: " << employee.Get_Address() << '\n';
        cout << "Salary: " << employee.Get_Salary() << '\n';

        cout << "Permissions: ";
        PrintPermissions(employee.Get_Permissions());

        cout << "\n==========================================\n";
    }
};
