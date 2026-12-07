#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include "cls_Screen.h"

using namespace std;

class cls_LoginRegisterScreen : protected cls_Screen {
public:
    static void ShowLoginRegisterScreen(const string& fileName = "LoginRegister.txt") {
        if (!_CheckAccessRights(cls_Employee::Permissions::Show_Login_Register)) {
            return;
        }

        _DrawScreenHeader("Login Register Screen");

        ifstream file(fileName);
        if (!file.is_open()) {
            cout << "\nCould not open [" << fileName << "].\n";
            return;
        }

        string line;
        int count = 0;
        cout << "--------------------------------------------------------------------------------\n";
        while (getline(file, line)) {
            if (!line.empty()) {
                cout << line << "\n";
                count++;
            }
        }
        cout << "--------------------------------------------------------------------------------\n";
        cout << "Total Records: " << count << "\n";
        file.close();
    }
};