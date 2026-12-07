#pragma once
#include <iostream>
#include <iomanip>
#include <vector>
#include "cls_Screen.h"
#include "cls_ClientManager.h"
#include "cls_Client.h"

using namespace std;

class cls_ClientListScreen : protected cls_Screen {
private:
    static void _PrintClientRow(const cls_Client& client) {
        cout << "| " << left << setw(8)  << client.Get_ID()
             << "| " << left << setw(18) << client.Get_Name()
             << "| " << left << setw(14) << client.Get_Phone()
             << "| " << left << setw(22) << client.Get_Email()
             << "| " << left << setw(12) << client.Get_Balance() << "\n";
    }

public:
    static void ShowClientListScreen() {
        if (!_CheckAccessRights(cls_Employee::Permissions::List_Clients)) {
            return;
        }

        cls_ClientManager clientManager;
        vector<cls_Client> vClients = clientManager.GetAllClients();

        string subTitle = "(" + to_string(vClients.size()) + ") Client(s).";
        _DrawScreenHeader("Client List Screen", subTitle);

        _PrintHeaderColor();
        cout << "--------------------------------------------------------------------------------\n";
        cout << "| " << left << setw(8)  << "ID"
             << "| " << left << setw(18) << "Name"
             << "| " << left << setw(14) << "Phone"
             << "| " << left << setw(22) << "Email"
             << "| " << left << setw(12) << "Balance" << "\n";
        cout << "--------------------------------------------------------------------------------\n";
        _ResetColor();

        if (vClients.empty()) {
            _PrintWarnColor();
            cout << "  No Clients Available in the System!\n";
            _ResetColor();
        } else {
            for (const cls_Client& client : vClients) {
                _PrintClientRow(client);
            }
        }

        _PrintHeaderColor();
        cout << "--------------------------------------------------------------------------------\n";
        _ResetColor();
    }
};