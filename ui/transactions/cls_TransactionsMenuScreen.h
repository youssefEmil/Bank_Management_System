#pragma once
#include <iostream>
#include "cls_Screen.h"
#include "cls_ClientManager.h"
#include "cls_TransactionManager.h"
#include "cls_DepositScreen.h"
#include "cls_WithdrawScreen.h"
#include "cls_TransferScreen.h"
#include "cls_TotalBalancesScreen.h"

using namespace std;

class cls_TransactionsMenuScreen : protected cls_Screen {
private:
    enum _enTransactionsOptions {
        eDeposit = 1,
        eWithdraw = 2,
        eTransfer = 3,
        eTotalBalances = 4,
        eMainMenu = 5
    };

    static void _GoBackToTransactionsMenu() {
        _PrintInfoColor();
        cout << "\n  Press Enter to go back to Transactions Menu...";
        _ResetColor();
        cin.ignore();
        cin.get();
        ShowTransactionsMenuScreen();
    }

    static void _PerformTransactionsOption(_enTransactionsOptions option, cls_ClientManager& clientManager) {
        cls_TransactionManager txManager(&clientManager);

        switch (option) {
            case eDeposit:
                cls_DepositScreen::ShowDepositScreen(clientManager, txManager);
                _GoBackToTransactionsMenu();
                break;

            case eWithdraw:
                cls_WithdrawScreen::ShowWithdrawScreen(clientManager, txManager);
                _GoBackToTransactionsMenu();
                break;

            case eTransfer:
                cls_TransferScreen::ShowTransferScreen(clientManager, txManager);
                _GoBackToTransactionsMenu();
                break;

            case eTotalBalances:
                cls_TotalBalancesScreen::ShowTotalBalancesScreen(txManager);
                _GoBackToTransactionsMenu();
                break;

            case eMainMenu:
                break;
        }
    }

public:
    static void ShowTransactionsMenuScreen() {
        cls_ClientManager clientManager;
        _DrawScreenHeader("Transactions Menu Screen");

        _PrintInfoColor();
        cout << "  [1] Deposit\n";
        cout << "  [2] Withdraw\n";
        cout << "  [3] Transfer\n";
        cout << "  [4] Total Balances\n";
        _PrintWarnColor();
        cout << "  [5] Main Menu\n";
        _ResetColor();

        _PrintHeaderColor();
        cout << "============================================================\n";
        _ResetColor();

        int choice = 0;
        cout << "  Choose what do you want to do [1 to 5]? ";
        cin >> choice;

        while (choice < 1 || choice > 5) {
            _PrintErrorColor();
            cout << "  Invalid choice! Enter a number between 1 and 5: ";
            _ResetColor();
            cin >> choice;
        }

        _PerformTransactionsOption(static_cast<_enTransactionsOptions>(choice), clientManager);
    }
};