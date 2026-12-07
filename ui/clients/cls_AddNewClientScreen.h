#pragma once
#include <iostream>
#include <string>
#include "cls_Screen.h"
#include "cls_ClientManager.h"
#include "cls_Client.h"
#include "cls_Validation.h"

using namespace std;

class cls_AddNewClientScreen : protected cls_Screen {
private:
    static void _PrintClientCard(const cls_Client& client) {
        _PrintInfoColor();
        cout << "\n  Client Card:\n";
        cout << "  ----------------------------------------\n";
        cout << "  ID      : " << client.Get_ID() << "\n";
        cout << "  Name    : " << client.Get_Name() << "\n";
        cout << "  Phone   : " << client.Get_Phone() << "\n";
        cout << "  Email   : " << client.Get_Email() << "\n";
        cout << "  Address : " << client.Get_Address() << "\n";
        cout << "  Balance : " << client.Get_Balance() << "\n";
        cout << "  ----------------------------------------\n";
        _ResetColor();
    }

public:
    static void ShowAddNewClientScreen() {
        if (!_CheckAccessRights(cls_Employee::Permissions::Add_Client)) {
            return;
        }

        _DrawScreenHeader("Add New Client Screen");

        cls_ClientManager clientManager;
        int id = 0;
        cout << "  Enter Client ID: ";
        cin >> id;

        while (clientManager.FindClient(id) != nullptr) {
            _PrintErrorColor();
            cout << "  ID already exists! Enter another ID: ";
            _ResetColor();
            cin >> id;
        }

        string name, password, phone, email, address;
        double balance = 0.0;

        cout << "  Enter Name: ";
        cin >> ws;
        getline(cin, name);

        cout << "  Enter Password: ";
        cin >> password;

        cout << "  Enter Phone: ";
        cin >> phone;

        cout << "  Enter Email: ";
        cin >> email;

        cout << "  Enter Address: ";
        cin >> ws;
        getline(cin, address);

        cout << "  Enter Balance: ";
        cin >> balance;

        if (!cls_Validation::IsValidBalance(balance)) {
            _PrintErrorColor();
            cout << "\n  Failed: Invalid balance amount.\n";
            _ResetColor();
            return;
        }

        cls_Client newClient(id, name, password, phone, email, address, balance);
        if (clientManager.AddClient(newClient)) {
            _PrintSuccessColor();
            cout << "\n  Client Added Successfully!\n";
            _ResetColor();
            _PrintClientCard(newClient);
        } else {
            _PrintErrorColor();
            cout << "\n  Error: Failed to add client.\n";
            _ResetColor();
        }
    }
};