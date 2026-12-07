#pragma once
#include <iostream>
#include "cls_Screen.h"
#include "cls_ClientManager.h"
#include "cls_TransactionManager.h"

using namespace std;

class cls_DepositScreen : protected cls_Screen {
public:
    static void ShowDepositScreen(cls_ClientManager& clientManager, cls_TransactionManager& txManager) {
        _DrawScreenHeader("Deposit Screen");

        int id = 0;
        double amount = 0.0;

        cout << "  Enter Client ID: ";
        cin >> id;

        const cls_Client* client = clientManager.FindClient(id);
        if (client == nullptr) {
            _PrintErrorColor();
            cout << "\n  Client with ID [" << id << "] was not found.\n";
            _ResetColor();
            return;
        }

        _PrintInfoColor();
        cout << "\n  Client Name    : " << client->Get_Name() << "\n";
        cout << "  Current Balance: " << client->Get_Balance() << "\n\n";
        _ResetColor();

        cout << "  Enter Deposit Amount: ";
        cin >> amount;

        char confirm = 'n';
        _PrintWarnColor();
        cout << "  Confirm deposit? (y/n): ";
        _ResetColor();
        cin >> confirm;

        if (confirm == 'y' || confirm == 'Y') {
            if (txManager.Deposit(id, amount)) {
                const cls_Client* updated = clientManager.FindClient(id);
                _PrintSuccessColor();
                cout << "\n  Deposit completed! New Balance: "
                     << (updated ? updated->Get_Balance() : 0.0) << "\n";
                _ResetColor();
            } else {
                _PrintErrorColor();
                cout << "\n  Deposit failed! Check amount or balance rules.\n";
                _ResetColor();
            }
        } else {
            _PrintWarnColor();
            cout << "\n  Operation cancelled.\n";
            _ResetColor();
        }
    }
};