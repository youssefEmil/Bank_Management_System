#pragma once
#include <iostream>
#include <string>
#include "cls_Screen.h"
#include "cls_InputHelper.h"
#include "cls_Authentication.h"
#include "cls_LoginRegister.h"
#include "cls_MainMenuScreen.h"

using namespace std;

class cls_LoginScreen : protected cls_Screen {
public:
    static bool ShowLoginScreen() {
        int failedTrials = 0;

        while (true) {
            _DrawScreenHeader("Login Screen", "Sign in to continue");

            if (failedTrials > 0) {
                _PrintErrorColor();
                cout << "  Invalid ID or Password! Remaining trials: " << (3 - failedTrials) << "\n\n";
                _ResetColor();
            }

            int id = cls_InputHelper::ReadInt("  Enter ID: ");
            string password = cls_InputHelper::ReadPasswordMasked("  Enter Password: ");

            if (cls_Authentication::login(id, password)) {
                failedTrials = 0;
                _PrintSuccessColor();
                cout << "\n  Login successful!\n";
                _ResetColor();

                cls_LoginRegister::RecordLogin();
                cls_MainMenuScreen::ShowMainMenuScreen();
            } else {
                failedTrials++;
                if (failedTrials >= 3) {
                    _PrintErrorColor();
                    cout << "\n  Account locked after 3 failed login attempts.\n";
                    _ResetColor();
                    return false;
                }
            }
        }
    }
};