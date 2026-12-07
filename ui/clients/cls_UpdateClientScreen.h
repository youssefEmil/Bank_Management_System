#pragma once
#include <iostream>
#include <string>
#include "cls_Screen.h"
#include "cls_ClientManager.h"
#include "cls_Client.h"

using namespace std;

class cls_UpdateClientScreen : protected cls_Screen {
public:
    static void ShowUpdateClientScreen() {
        if (!_CheckAccessRights(cls_Employee::Permissions::Update_Client)) {
            return;
        }

        _DrawScreenHeader("Update Client Screen");

        cls_ClientManager clientManager;
        int id = 0;
        cout << "  Enter Client ID to update: ";
        cin >> id;

        const cls_Client* client = clientManager.FindClient(id);
        if (client == nullptr) {
            _PrintErrorColor();
            cout << "\n  Client with ID [" << id << "] was not found.\n";
            _ResetColor();
            return;
        }

        _PrintInfoColor();
        cout << "\n  Current Name: " << client->Get_Name()
             << " | Current Balance: " << client->Get_Balance() << "\n\n";
        _ResetColor();

        cls_Client updatedClient = *client;
        string name, password, phone, email, address;
        double balance = 0.0;

        cout << "  Enter New Name: ";
        cin >> ws;
        getline(cin, name);
        updatedClient.Set_Name(name);

        cout << "  Enter New Password: ";
        cin >> password;
        updatedClient.Set_Password(password);

        cout << "  Enter New Phone: ";
        cin >> phone;
        updatedClient.Set_Phone(phone);

        cout << "  Enter New Email: ";
        cin >> email;
        updatedClient.Set_Email(email);

        cout << "  Enter New Address: ";
        cin >> ws;
        getline(cin, address);
        updatedClient.Set_Address(address);

        cout << "  Enter New Balance: ";
        cin >> balance;
        updatedClient.Set_Balance(balance);

        char answer = 'n';
        _PrintWarnColor();
        cout << "  Are you sure you want to update this client? (y/n): ";
        _ResetColor();
        cin >> answer;

        if (answer == 'y' || answer == 'Y') {
            if (clientManager.UpdateClient(updatedClient)) {
                _PrintSuccessColor();
                cout << "\n  Client Updated Successfully!\n";
                _ResetColor();
            } else {
                _PrintErrorColor();
                cout << "\n  Failed to update client.\n";
                _ResetColor();
            }
        } else {
            _PrintWarnColor();
            cout << "\n  Update operation cancelled.\n";
            _ResetColor();
        }
    }
};