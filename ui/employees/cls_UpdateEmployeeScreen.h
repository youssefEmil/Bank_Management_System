
#pragma once

#include <iostream>
#include <string>

#include "../../data/cls_EmployeeManager.h"
#include "cls_EmployeeScreenHelpers.h"
#include "../../core/Global.h"

using namespace std;

class cls_UpdateEmployeeScreen
{
private:
    cls_UpdateEmployeeScreen() = default;

public:
    static void ShowUpdateEmployeeScreen()
    {
        if (!CurrentUser.HasPermission(cls_Employee::Permissions::Manage_Employees))
        {
            cout << "\nAccess denied. Manage Employees permission is required.\n";
            return;
        }

        cout << "\n==================== Update Employee ====================\n";

        int id = cls_EmployeeScreenHelpers::ReadInt("Employee ID: ");

        cls_EmployeeManager manager;

        const cls_Employee* foundEmployee = manager.FindEmployee(id);

        if (foundEmployee == nullptr)
        {
            cout << "\nEmployee with ID " << id << " was not found.\n";
            return;
        }

        cls_Employee updatedEmployee = *foundEmployee;

        cout << "\nCurrent employee data:\n";

        cls_EmployeeScreenHelpers::DisplayEmployee(updatedEmployee);

        cout << "\nEnter the new employee data:\n";

        string name, password, phone, email, address;

        cls_EmployeeScreenHelpers::ReadValidName(name);
        cls_EmployeeScreenHelpers::ReadValidPassword(password);
        cls_EmployeeScreenHelpers::ReadValidPhone(phone);

        email = cls_EmployeeScreenHelpers::ReadLine("Email: ");

        cls_EmployeeScreenHelpers::ReadValidAddress(address);

        double salary = cls_EmployeeScreenHelpers::ReadValidSalary();

        int permissions = cls_EmployeeScreenHelpers::ReadPermissions();

        updatedEmployee.Set_Name(name);
        updatedEmployee.Set_Password(password);
        updatedEmployee.Set_Phone(phone);
        updatedEmployee.Set_Email(email);
        updatedEmployee.Set_Address(address);
        updatedEmployee.Set_Salary(salary);
        updatedEmployee.Set_Permissions(permissions);

        if (manager.UpdateEmployee(updatedEmployee))
        {
            cout << "\nEmployee updated successfully.\n";

            cls_EmployeeScreenHelpers::DisplayEmployee(updatedEmployee);
        }
        else
        {
            cout << "\nFailed to update employee. Check file access.\n";
        }
    }
};
