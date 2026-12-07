#pragma once
#include <string>
#include "cls_Employee.h"

using namespace std;

class cls_Admin : public cls_Employee {
public:
    cls_Admin() : cls_Employee() {
        Set_Permissions(cls_Employee::Permissions::All);
    }

    cls_Admin(int id, const string& name, const string& password,
              const string& phone, const string& email, const string& address,
              double salary)
        : cls_Employee(id, name, password, phone, email, address, salary, cls_Employee::Permissions::All) {}
};