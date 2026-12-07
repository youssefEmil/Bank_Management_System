#pragma once
#include <string>
#include "cls_Person.h"
#include "cls_Validation.h"

using namespace std;

class cls_Client : public cls_Person {
private:
    double _Balance;

public:
    cls_Client()
        : cls_Person(), _Balance(0.0) {}

    cls_Client(int id, const string& name, const string& password,
               const string& phone, const string& email, const string& address,
               double balance)
        : cls_Person(id, name, password, phone, email, address), _Balance(0.0) {
        Set_Balance(balance);
    }

    double Get_Balance() const {
        return _Balance;
    }

    void Set_Balance(double balance) {
        if (cls_Validation::IsValidBalance(balance)) {
            _Balance = balance;
        }
    }
};