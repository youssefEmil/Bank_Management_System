#pragma once
#include <string>
#include "cls_EmployeeManager.h"
#include "cls_Employee.h"
#include "cls_AdminManager.h"
#include "Global.h"
using namespace std;


class cls_Authentication{
    private:
        cls_Authentication() = default;
    public:
        
static bool login(int id, const string& password) {

    cls_EmployeeManager empManager;

    cout << "\nLoaded Employees: "
         << empManager.GetAllEmployees().size() << endl;

    const cls_Employee* empPtr = empManager.FindEmployee(id);

    cout << "Employee Found: "
         << (empPtr != nullptr ? "Yes" : "No") << endl;

    // Check Employee
    if (empPtr != nullptr && empPtr->Get_Password() == password) {
        CurrentUser = *empPtr;
        return true;
    }

    // Check Admin
    cls_AdminManager adminManager;
    const cls_Admin* adminPtr = adminManager.FindAdmin(id);

    if (adminPtr != nullptr && adminPtr->Get_Password() == password) {
        CurrentUser = *adminPtr;
        CurrentUser.Set_Permissions(cls_Employee::Permissions::All);
        return true;
    }

    return false;
}

        static void Logout(){
            CurrentUser = cls_Employee::GetEmptyEmployee();
        }
        static bool checkLogin(){
            return !CurrentUser.IsEmpty()  ;
        }
};