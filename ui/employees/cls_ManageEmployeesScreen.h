#pragma once

#include <iostream>
#include <limits>
#include "../../core/cls_Employee.h"
#include "../../core/Global.h"
#include "cls_ShowEmployeesScreen.h"
#include "cls_AddEmployeeScreen.h"
#include "cls_DeleteEmployeeScreen.h"
#include "cls_UpdateEmployeeScreen.h"
#include "cls_FindEmployeeScreen.h"

using namespace std;

class cls_ManageEmployeesScreen {
private:
    cls_ManageEmployeesScreen() = default;

    static void _PrintMenu() {
        cout << "\n============================================================\n";
        cout << "                    Manage Employees                       \n";
        cout << "============================================================\n";
        cout << "  [1] Show Employees\n";
        cout << "  [2] Add New Employee\n";
        cout << "  [3] Delete Employee\n";
        cout << "  [4] Update Employee\n";
        cout << "  [5] Find Employee\n";
        cout << "  [6] Show Total Salaries\n";
        cout << "  [0] Back to Main Menu\n";
        cout << "============================================================\n";
    }

public:
    static void ShowManageEmployeesScreen() {
        if (!CurrentUser.HasPermission(cls_Employee::Permissions::Manage_Employees)) {
            cout << "\nAccess denied. Manage Employees permission is required.\n";
            return;
        }

        int choice;

        do {
            _PrintMenu();
            cout << "Choose an option: ";

            if (!(cin >> choice)) {
                cout << "Invalid input. Please enter a number.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            switch (choice) {
                case 1:
                    cls_ShowEmployeesScreen::ShowEmployeesListScreen();
                    break;

                case 2:
                    cls_AddEmployeeScreen::ShowAddEmployeeScreen();
                    break;

                case 3:
                    cls_DeleteEmployeeScreen::ShowDeleteEmployeeScreen();
                    break;

                case 4:
                    cls_UpdateEmployeeScreen::ShowUpdateEmployeeScreen();
                    break;

                case 5:
                    cls_FindEmployeeScreen::ShowFindEmployeeScreen();
                    break;

                case 6: {
                    cls_EmployeeManager manager;
                    cout << "\nTotal Employees: " << manager.GetAllEmployees().size() << '\n';
                    cout << "Total Salaries: " << manager.GetTotalSalaries() << " EGP\n";
                    break;
                }

                case 0:
                    cout << "Returning to Main Menu...\n";
                    break;

                default:
                    cout << "Invalid choice. Try again.\n";
                    break;
            }

            if (choice != 0) {
                cout << "\nPress Enter to continue...";
                cin.get();
            }

        } while (choice != 0);
    }
};
