#pragma once
#include <string>

using namespace std;

class cls_Person {
protected:
    int _ID;
    string _Name;
    string _Password;
    string _Phone;
    string _Email;
    string _Address;

public:
    cls_Person()
        : _ID(0), _Name(""), _Password(""), _Phone(""), _Email(""), _Address("") {}

    cls_Person(int ID, const string& Name, const string& Password,
               const string& Phone, const string& Email, const string& Address)
        : _ID(ID), _Name(Name), _Password(Password),
          _Phone(Phone), _Email(Email), _Address(Address) {}

    // Setters
    void Set_ID(int ID) { _ID = ID; }
    void Set_Name(const string& Name) { _Name = Name; }
    void Set_Password(const string& Password) { _Password = Password; }
    void Set_Phone(const string& Phone) { _Phone = Phone; }
    void Set_Email(const string& Email) { _Email = Email; }
    void Set_Address(const string& Address) { _Address = Address; }

    // Getters
    int Get_ID() const { return _ID; }
    string Get_Name() const { return _Name; }
    string Get_Password() const { return _Password; }
    string Get_Phone() const { return _Phone; }
    string Get_Email() const { return _Email; }
    string Get_Address() const { return _Address; }

    virtual ~cls_Person() = default;
};