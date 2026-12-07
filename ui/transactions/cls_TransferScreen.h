#pragma once
#include <iostream>
#include "cls_Screen.h"
#include "cls_ClientManager.h"
#include "cls_TransactionManager.h"

using namespace std;

class cls_TransferScreen : protected cls_Screen {
public:
    static void ShowTransferScreen(cls_ClientManager& clientManager, cls_TransactionManager& txManager) {
        _DrawScreenHeader("Transfer Screen");

        int senderId = 0, receiverId = 0;
        double amount = 0.0;

        cout << "  Enter Sender ID: ";
        cin >> senderId;
        const cls_Client* sender = clientManager.FindClient(senderId);
        if (sender == nullptr) {
            _PrintErrorColor();
            cout << "\n  Sender [" << senderId << "] was not found.\n";
            _ResetColor();
            return;
        }
        _PrintInfoColor();
        cout << "  Sender: " << sender->Get_Name() << " | Balance: " << sender->Get_Balance() << "\n\n";
        _ResetColor();

        cout << "  Enter Receiver ID: ";
        cin >> receiverId;
        const cls_Client* receiver = clientManager.FindClient(receiverId);
        if (receiver == nullptr) {
            _PrintErrorColor();
            cout << "\n  Receiver [" << receiverId << "] was not found.\n";
            _ResetColor();
            return;
        }
        _PrintInfoColor();
        cout << "  Receiver: " << receiver->Get_Name() << " | Balance: " << receiver->Get_Balance() << "\n\n";
        _ResetColor();

        cout << "  Enter Transfer Amount: ";
        cin >> amount;

        char confirm = 'n';
        _PrintWarnColor();
        cout << "  Confirm transfer? (y/n): ";
        _ResetColor();
        cin >> confirm;

        if (confirm == 'y' || confirm == 'Y') {
            if (txManager.Transfer(senderId, receiverId, amount)) {
                _PrintSuccessColor();
                cout << "\n  Transfer completed successfully!\n";
                _ResetColor();
            } else {
                _PrintErrorColor();
                cout << "\n  Transfer failed! Check IDs, balance limits, or same account.\n";
                _ResetColor();
            }
        } else {
            _PrintWarnColor();
            cout << "\n  Operation cancelled.\n";
            _ResetColor();
        }
    }
};