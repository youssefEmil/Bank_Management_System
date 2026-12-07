
#pragma once
#include <iostream>
#include <vector>
#include "cls_ManageEmployeesScreen.h"
#include "cls_Screen.h"
#include "cls_Authentication.h"
#include "cls_LoginRegister.h"
#include "cls_Employee.h"
#include "cls_TransactionsMenuScreen.h"
#include "cls_ClientListScreen.h"
#include "cls_AddNewClientScreen.h"
#include "cls_DeleteClientScreen.h"
#include "cls_UpdateClientScreen.h"
#include "cls_FindClientScreen.h"

using namespace std;

class cls_MainMenuScreen : protected cls_Screen
{
private:

    enum _enMainMenuOptions
    {
        eShowClients,
        eAddClient,
        eDeleteClient,
        eUpdateClient,
        eFindClient,
        eTransactions,
        eManageEmployees,
        eLogout
    };

    static vector<_enMainMenuOptions> _GetAvailableOptions()
    {
        vector<_enMainMenuOptions> Options;

        if (CurrentUser.HasPermission(cls_Employee::Permissions::List_Clients))
            Options.push_back(eShowClients);

        if (CurrentUser.HasPermission(cls_Employee::Permissions::Add_Client))
            Options.push_back(eAddClient);

        if (CurrentUser.HasPermission(cls_Employee::Permissions::Delete_Client))
            Options.push_back(eDeleteClient);

        if (CurrentUser.HasPermission(cls_Employee::Permissions::Update_Client))
            Options.push_back(eUpdateClient);

        if (CurrentUser.HasPermission(cls_Employee::Permissions::Find_Client))
            Options.push_back(eFindClient);

        if (CurrentUser.HasPermission(cls_Employee::Permissions::Transactions))
            Options.push_back(eTransactions);

        if (CurrentUser.HasPermission(cls_Employee::Permissions::Manage_Employees))
            Options.push_back(eManageEmployees);

        // Logout is always available
        Options.push_back(eLogout);

        return Options;
    }

    static void _GoBackToMainMenu()
    {
        _PrintInfoColor();
        cls_ManageEmployeesScreen::ShowManageEmployeesScreen();
        _ResetColor();

        cin.ignore();
        cin.get();

        ShowMainMenuScreen();
    }

    static void _PerformMainMenuOption(_enMainMenuOptions option)
    {
        switch (option)
        {
        case eShowClients:
            cls_ClientListScreen::ShowClientListScreen();
            _GoBackToMainMenu();
            break;

        case eAddClient:
            cls_AddNewClientScreen::ShowAddNewClientScreen();
            _GoBackToMainMenu();
            break;

        case eDeleteClient:
            cls_DeleteClientScreen::ShowDeleteClientScreen();
            _GoBackToMainMenu();
            break;

        case eUpdateClient:
            cls_UpdateClientScreen::ShowUpdateClientScreen();
            _GoBackToMainMenu();
            break;

        case eFindClient:
            cls_FindClientScreen::ShowFindClientScreen();
            _GoBackToMainMenu();
            break;

        case eTransactions:
            cls_TransactionsMenuScreen::ShowTransactionsMenuScreen();
            ShowMainMenuScreen();
            break;

        case eManageEmployees:
            _PrintWarnColor();
            cout << "\n  [Manage Employees Screen - Ready to connect]\n";
            _ResetColor();

            _GoBackToMainMenu();
            break;

        case eLogout:
            cls_LoginRegister::RecordLogout();
            cls_Authentication::Logout();

            _PrintSuccessColor();
            cout << "\n  Logged out safely.\n";
            _ResetColor();
            break;
        }
    }

    static void _PrintMenuOptions(const vector<_enMainMenuOptions>& Options)
    {
        int Number = 1;

        for (const auto& Option : Options)
        {
            _PrintInfoColor();

            cout << "  [" << Number << "] ";

            switch (Option)
            {
            case eShowClients:
                cout << "Show Client List";
                break;

            case eAddClient:
                cout << "Add New Client";
                break;

            case eDeleteClient:
                cout << "Delete Client";
                break;

            case eUpdateClient:
                cout << "Update Client Info";
                break;

            case eFindClient:
                cout << "Find Client";
                break;

            case eTransactions:
                cout << "Transactions";
                break;

            case eManageEmployees:
                cout << "Manage Employees";
                break;

            case eLogout:
                _PrintWarnColor();
                cout << "Logout";
                break;
            }

            cout << endl;
            _ResetColor();

            Number++;
        }
    }

public:

    static void ShowMainMenuScreen()
    {
        _DrawScreenHeader("Main Menu Screen", "Select an operation");

        vector<_enMainMenuOptions> Options = _GetAvailableOptions();

        _PrintMenuOptions(Options);

        _PrintHeaderColor();
        cout << "============================================================\n";
        _ResetColor();

        int choice = 0;

        cout << "  Choose what do you want to do [1 to "
             << Options.size() << "]? ";

        cin >> choice;

        while (cin.fail() || choice < 1 || choice > (int)Options.size())
        {
            cin.clear();
            cin.ignore(10000, '\n');

            _PrintErrorColor();

            cout << "  Invalid choice! Enter a number between 1 and "
                 << Options.size() << ": ";

            _ResetColor();

            cin >> choice;
        }

        _PerformMainMenuOption(Options[choice - 1]);
    }
};
