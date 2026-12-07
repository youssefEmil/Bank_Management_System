#pragma once
#include "cls_Employee.h"
#include "Global.h"
#include "cls_Authentication.h"
using namespace std;

class cls_Authorization{
    private:
        cls_Authorization() = default;
    public:
        static bool is_authorized(cls_Employee::Permissions requiredPermission) {
            if (!cls_Authentication::checkLogin() || CurrentUser.IsEmpty()) {
                return false;
            }
            return CurrentUser.HasPermission(requiredPermission);
        }
};