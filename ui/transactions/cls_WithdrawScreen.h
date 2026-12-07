#pragma once
#include <iostream>
#include "cls_Screen.h"
#include "cls_ClientManager.h"
#include "cls_TransactionManager.h"

using namespace std;

class cls_WithdrawScreen : protected cls_Screen {
public:
    static void ShowWithdrawScreen(cls_ClientManager& clientManager, cls_TransactionManager& txManager) {
        _DrawScreenHeader("Withdraw Screen");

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

        cout << "  Enter Withdraw Amount: ";
        cin >> amount;

        char confirm = 'n';
        _PrintWarnColor();
        cout << "  Confirm withdrawal? (y/n): ";
        _ResetColor();
        cin >> confirm;

        if (confirm == 'y' || confirm == 'Y') {
            if (txManager.Withdraw(id, amount)) {
                const cls_Client* updated = clientManager.FindClient(id);
                _PrintSuccessColor();
                cout << "\n  Withdrawal completed! New Balance: "
                     << (updated ? updated->Get_Balance() : 0.0) << "\n";
                _ResetColor();
            } else {
                _PrintErrorColor();
                cout << "\n  Withdrawal failed! Check amount or available balance.\n";
                _ResetColor();
            }
        } else {
            _PrintWarnColor();
            cout << "\n  Operation cancelled.\n";
            _ResetColor();
        }
    }
};