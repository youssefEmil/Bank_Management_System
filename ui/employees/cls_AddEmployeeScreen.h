
#pragma once

#include <iostream>
#include <string>

#include "../../data/cls_EmployeeManager.h"
#include "cls_EmployeeScreenHelpers.h"
#include "../../core/cls_Employee.h"
#include "../../core/Global.h"

using namespace std;

class cls_AddEmployeeScreen
{
private:
    cls_AddEmployeeScreen() = default;

public:
    static void ShowAddEmployeeScreen()
    {
        if (!CurrentUser.HasPermission(cls_Employee::Permissions::Manage_Employees))
        {
            cout << "\nAccess denied. Manage Employees permission is required.\n";
            return;
        }

        cout << "\n==================== Add New Employee ====================\n";

        cls_EmployeeManager manager;

        int id = cls_EmployeeScreenHelpers::ReadInt("Employee ID: ");

        if (id <= 0)
        {
            cout << "Employee ID must be greater than zero.\n";
            return;
        }

        if (manager.IsEmployeeExist(id))
        {
            cout << "An employee with this ID already exists.\n";
            return;
        }

        string name, password, phone, email, address;

        cls_EmployeeScreenHelpers::ReadValidName(name);
        cls_EmployeeScreenHelpers::ReadValidPassword(password);
        cls_EmployeeScreenHelpers::ReadValidPhone(phone);

        email = cls_EmployeeScreenHelpers::ReadLine("Email: ");

        cls_EmployeeScreenHelpers::ReadValidAddress(address);

        double salary = cls_EmployeeScreenHelpers::ReadValidSalary();

        int permissions = cls_EmployeeScreenHelpers::ReadPermissions();

        cls_Employee employee(
            id,
            name,
            password,
            phone,
            email,
            address,
            salary,
            permissions
        );

        if (manager.AddEmployee(employee))
        {
            cout << "\nEmployee added successfully.\n";

            cls_EmployeeScreenHelpers::DisplayEmployee(employee);
        }
        else
        {
            cout << "\nFailed to add employee. Check file access and duplicate ID.\n";
        }
    }
};
