#pragma once

#include <iostream>
#include <iomanip>
#include "../../data/cls_EmployeeManager.h"
#include "cls_EmployeeScreenHelpers.h"
#include "../../core/Global.h"

using namespace std;

class cls_ShowEmployeesScreen {
private:
    cls_ShowEmployeesScreen() = default;

public:
    static void ShowEmployeesListScreen() {
        if (!CurrentUser.HasPermission(cls_Employee::Permissions::Manage_Employees)) {
            cout << "\nAccess denied. Manage Employees permission is required.\n";
            return;
        }

        cls_EmployeeManager manager;
        vector<cls_Employee> employees = manager.GetAllEmployees();

        cout << "\n================================================ EMPLOYEE LIST ================================================\n";

        if (employees.empty()) {
            cout << "No employees found.\n";
            return;
        }

        cout << left
             << setw(10) << "ID"
             << setw(24) << "Name"
             << setw(18) << "Phone"
             << setw(14) << "Salary"
             << "Permissions\n";
        cout << string(90, '-') << '\n';

        for (const cls_Employee& employee : employees) {
            cout << left
                 << setw(10) << employee.Get_ID()
                 << setw(24) << employee.Get_Name()
                 << setw(18) << employee.Get_Phone()
                 << setw(14) << fixed << setprecision(2) << employee.Get_Salary();
            cls_EmployeeScreenHelpers::PrintPermissions(employee.Get_Permissions());
            cout << '\n';
        }

        cout << string(90, '-') << '\n';
        cout << "Employees count: " << employees.size() << '\n';
        cout << "Total salaries: " << fixed << setprecision(2)
             << manager.GetTotalSalaries() << " EGP\n";
    }
};
