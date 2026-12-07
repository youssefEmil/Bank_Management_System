#pragma once
#include <string>
#include "cls_Person.h"
#include "cls_Validation.h"

using namespace std;

class cls_Employee : public cls_Person {
private:
    double _Salary;
    int _Permissions;

public:
    enum Permissions {
        List_Clients     = 1,
        Find_Client      = 2,
        Add_Client       = 4,
        Update_Client    = 8,
        Delete_Client    = 16,
        Transactions     = 32,
        Manage_Employees = 64,
        All              = -1
    };

    cls_Employee()
        : cls_Person(), _Salary(0.0), _Permissions(0) {}

    cls_Employee(int id, const string& name, const string& password,
                 const string& phone, const string& email, const string& address,
                 double salary, int permissions)
        : cls_Person(id, name, password, phone, email, address),
          _Salary(0.0), _Permissions(permissions) {
        Set_Salary(salary);
    }

    void Set_Salary(double salary) {
        if (cls_Validation::IsValidSalary(salary)) {
            _Salary = salary;
        }
    }

    double Get_Salary() const { return _Salary; }

    void Set_Permissions(int permissions) {
        _Permissions = permissions;
    }

    int Get_Permissions() const {
        return _Permissions;
    }

    bool HasPermission(Permissions permission) const {
        if (_Permissions == Permissions::All) {
            return true;
        }
        return (_Permissions & permission) == permission;
    }

    static cls_Employee GetEmptyEmployee() {
        return cls_Employee();
    }

    bool IsEmpty() const {
        return Get_ID() == 0;
    }
};