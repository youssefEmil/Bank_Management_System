#pragma once
#include <string>
#include "cls_Employee.h"
#include "cls_FileManager.h"
#include "Global.h"
#include "cls_Date.h"

using namespace std;

class cls_LoginRegister {
private:
    cls_LoginRegister() = default;

    static string _PrepareLoginRegisterLine(const string& actionType, const string& delimiter = "#//#") {
        return cls_Date::GetSystemDateTimeString() + delimiter +
               actionType + delimiter +
               to_string(CurrentUser.Get_ID()) + delimiter +
               CurrentUser.Get_Name() + delimiter +
               to_string(CurrentUser.Get_Permissions());
    }

public:
    static bool RecordLogin() {
        if (!CurrentUser.IsEmpty()) {
            return cls_FileManager::AddLoginRegisterLineToFile(_PrepareLoginRegisterLine("Login"));
        }
        return false;
    }

    static bool RecordLogout() {
        if (!CurrentUser.IsEmpty()) {
            return cls_FileManager::AddLoginRegisterLineToFile(_PrepareLoginRegisterLine("Logout"));
        }
        return false;
    }
};