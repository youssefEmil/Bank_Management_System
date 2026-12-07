#pragma once
#include <iostream>
#include "cls_Screen.h"
#include "cls_TransactionManager.h"

using namespace std;

class cls_TotalBalancesScreen : protected cls_Screen {
public:
    static void ShowTotalBalancesScreen(const cls_TransactionManager& txManager) {
        _DrawScreenHeader("Total Balances Screen");
        _PrintSuccessColor();
        cout << "\n  Total Balances Across All Clients: " << txManager.GetTotalBalances() << "\n";
        _ResetColor();
    }
};