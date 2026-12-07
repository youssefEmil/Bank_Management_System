
#pragma once

#include <iostream>

#include "../../data/cls_EmployeeManager.h"
#include "cls_EmployeeScreenHelpers.h"
#include "../../core/Global.h"

using namespace std;

class cls_FindEmployeeScreen
{
private:
    cls_FindEmployeeScreen() = default;

public:
    static void ShowFindEmployeeScreen()
    {
        if (!CurrentUser.HasPermission(cls_Employee::Permissions::Manage_Employees))
        {
            cout << "\nAccess denied. Manage Employees permission is required.\n";
            return;
        }

        cout << "\n==================== Find Employee ====================\n";

        int id = cls_EmployeeScreenHelpers::ReadInt("Employee ID: ");

        cls_EmployeeManager manager;

        const cls_Employee* employee = manager.FindEmployee(id);

        if (employee == nullptr)
        {
            cout << "\nEmployee with ID " << id << " was not found.\n";
            return;
        }

        cls_EmployeeScreenHelpers::DisplayEmployee(*employee);
    }
};
