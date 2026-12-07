
#pragma once

#include <iostream>

#include "../../data/cls_EmployeeManager.h"
#include "cls_EmployeeScreenHelpers.h"
#include "../../core/Global.h"

using namespace std;

class cls_DeleteEmployeeScreen
{
private:
    cls_DeleteEmployeeScreen() = default;

public:
    static void ShowDeleteEmployeeScreen()
    {
        if (!CurrentUser.HasPermission(cls_Employee::Permissions::Manage_Employees))
        {
            cout << "\nAccess denied. Manage Employees permission is required.\n";
            return;
        }

        cout << "\n==================== Delete Employee ====================\n";

        int id = cls_EmployeeScreenHelpers::ReadInt("Employee ID: ");

        if (id == CurrentUser.Get_ID())
        {
            cout << "\nYou cannot delete the account currently logged in.\n";
            return;
        }

        cls_EmployeeManager manager;

        const cls_Employee* employee = manager.FindEmployee(id);

        if (employee == nullptr)
        {
            cout << "\nEmployee with ID " << id << " was not found.\n";
            return;
        }

        cout << "\nEmployee to delete:\n";

        cls_EmployeeScreenHelpers::DisplayEmployee(*employee);

        if (!cls_EmployeeScreenHelpers::ReadYesNo("Confirm deletion? (y/n): "))
        {
            cout << "Deletion cancelled.\n";
            return;
        }

        if (manager.DeleteEmployee(id))
        {
            cout << "\nEmployee deleted successfully.\n";
        }
        else
        {
            cout << "\nFailed to delete employee. The data file may not be writable.\n";
        }
    }
};
