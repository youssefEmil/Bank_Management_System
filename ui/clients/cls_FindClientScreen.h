#pragma once
#include <iostream>
#include "cls_Screen.h"
#include "cls_ClientManager.h"
#include "cls_Client.h"

using namespace std;

class cls_FindClientScreen : protected cls_Screen {
public:
    static void ShowFindClientScreen() {
        if (!_CheckAccessRights(cls_Employee::Permissions::Find_Client)) {
            return;
        }

        _DrawScreenHeader("Find Client Screen");

        cls_ClientManager clientManager;
        int id = 0;
        cout << "  Enter Client ID to search: ";
        cin >> id;

        const cls_Client* client = clientManager.FindClient(id);
        if (client != nullptr) {
            _PrintSuccessColor();
            cout << "\n  Client Found!\n";
            _ResetColor();
            _PrintInfoColor();
            cout << "  ----------------------------------------\n";
            cout << "  ID      : " << client->Get_ID() << "\n";
            cout << "  Name    : " << client->Get_Name() << "\n";
            cout << "  Phone   : " << client->Get_Phone() << "\n";
            cout << "  Email   : " << client->Get_Email() << "\n";
            cout << "  Address : " << client->Get_Address() << "\n";
            cout << "  Balance : " << client->Get_Balance() << "\n";
            cout << "  ----------------------------------------\n";
            _ResetColor();
        } else {
            _PrintErrorColor();
            cout << "\n  Client with ID [" << id << "] was not found!\n";
            _ResetColor();
        }
    }
};