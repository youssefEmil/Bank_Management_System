#pragma once
#include <iostream>
#include "cls_Screen.h"
#include "cls_ClientManager.h"
#include "cls_Client.h"

using namespace std;

class cls_DeleteClientScreen : protected cls_Screen {
public:
    static void ShowDeleteClientScreen() {
        if (!_CheckAccessRights(cls_Employee::Permissions::Delete_Client)) {
            return;
        }

        _DrawScreenHeader("Delete Client Screen");

        cls_ClientManager clientManager;
        int id = 0;
        cout << "  Enter Client ID to delete: ";
        cin >> id;

        const cls_Client* client = clientManager.FindClient(id);
        if (client == nullptr) {
            _PrintErrorColor();
            cout << "\n  Client with ID [" << id << "] was not found.\n";
            _ResetColor();
            return;
        }

        _PrintInfoColor();
        cout << "\n  Client Found: " << client->Get_Name()
             << " | Balance: " << client->Get_Balance() << "\n";
        _ResetColor();

        char answer = 'n';
        _PrintWarnColor();
        cout << "  Are you sure you want to delete this client? (y/n): ";
        _ResetColor();
        cin >> answer;

        if (answer == 'y' || answer == 'Y') {
            if (clientManager.DeleteClient(id)) {
                _PrintSuccessColor();
                cout << "\n  Client Deleted Successfully!\n";
                _ResetColor();
            } else {
                _PrintErrorColor();
                cout << "\n  Failed to delete client.\n";
                _ResetColor();
            }
        } else {
            _PrintWarnColor();
            cout << "\n  Delete operation cancelled.\n";
            _ResetColor();
        }
    }
};