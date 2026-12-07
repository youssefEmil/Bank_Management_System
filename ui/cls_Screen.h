#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include "cls_Authorization.h"
#include "cls_Employee.h"
#include "Global.h"

using namespace std;

class cls_Screen {
protected:
    static void _SetColor(const string& code) {
        cout << code;
    }

    static void _ResetColor() {
        cout << "\033[0m";
    }

    static void _PrintHeaderColor() { _SetColor("\033[1;36m"); } // سماوي عريض للترويسة
    static void _PrintSuccessColor() { _SetColor("\033[1;32m"); } // أخضر للنجاح
    static void _PrintErrorColor() { _SetColor("\033[1;31m"); } // أحمر للخطأ/الرفض
    static void _PrintWarnColor() { _SetColor("\033[1;33m"); } // أصفر للتنبيه/التأكيد
    static void _PrintInfoColor() { _SetColor("\033[1;34m"); } // أزرق للمعلومات

    static void _DrawScreenHeader(const string& title, const string& subTitle = "") {
        _PrintHeaderColor();
        cout << "\n============================================================\n";
        cout << left << setw(60) << ("  " + title) << "\n";
        if (!subTitle.empty()) {
            _PrintInfoColor();
            cout << left << setw(60) << ("  " + subTitle) << "\n";
            _PrintHeaderColor();
        }
        cout << "============================================================\n";
        _ResetColor();

        if (!CurrentUser.IsEmpty()) {
            _PrintInfoColor();
            cout << "  User: " << CurrentUser.Get_Name()
                 << " | ID: " << CurrentUser.Get_ID() << "\n";
            _ResetColor();
        }
        cout << "------------------------------------------------------------\n";
    }

    static bool _CheckAccessRights(cls_Employee::Permissions requiredPermission) {
        if (!cls_Authorization::is_authorized(requiredPermission)) {
            _PrintErrorColor();
            cout << "\n============================================================\n";
            cout << "  Access Denied! You do not have permission for this action.\n";
            cout << "============================================================\n";
            _ResetColor();
            return false;
        }
        return true;
    }
};