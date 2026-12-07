#pragma once
#include <string>
#include <vector>
#include "cls_Admin.h"
#include "cls_Employee.h"
#include "cls_Client.h"

using namespace std;

class cls_Parser {
private:
    cls_Parser() = default;

public:
    static vector<string> Split(const string& line, const string& delimiter = "#//#") {
        vector<string> vTokens;
        if (line.empty()) return vTokens;

        size_t start = 0;
        size_t pos = line.find(delimiter, start);

        while (pos != string::npos) {
            vTokens.push_back(line.substr(start, pos - start));
            start = pos + delimiter.length();
            pos = line.find(delimiter, start);
        }
        vTokens.push_back(line.substr(start));

        return vTokens;
    }

    // ================= Client =================
    static cls_Client ParseClient(const string& line, const string& delimiter = "#//#") {
        vector<string> Tokens = Split(line, delimiter);
        if (Tokens.size() < 7) return cls_Client();

        try {
            cls_Client c;
            c.Set_ID(stoi(Tokens[0]));
            c.Set_Name(Tokens[1]);
            c.Set_Password(Tokens[2]);
            c.Set_Phone(Tokens[3]);
            c.Set_Email(Tokens[4]);
            c.Set_Address(Tokens[5]);
            c.Set_Balance(stod(Tokens[6]));
            return c;
        } catch (...) {
            return cls_Client();
        }
    }

    static string ClientToLine(const cls_Client& client, const string& delimiter = "#//#") {
        return to_string(client.Get_ID()) + delimiter +
               client.Get_Name() + delimiter +
               client.Get_Password() + delimiter +
               client.Get_Phone() + delimiter +
               client.Get_Email() + delimiter +
               client.Get_Address() + delimiter +
               to_string(client.Get_Balance());
    }

    // ================= Employee =================
    static cls_Employee ParseEmployee(const string& line, const string& delimiter = "#//#") {
        vector<string> Tokens = Split(line, delimiter);
        if (Tokens.size() < 8) return cls_Employee();

        try {
            cls_Employee e;
            e.Set_ID(stoi(Tokens[0]));
            e.Set_Name(Tokens[1]);
            e.Set_Password(Tokens[2]);
            e.Set_Phone(Tokens[3]);
            e.Set_Email(Tokens[4]);
            e.Set_Address(Tokens[5]);
            e.Set_Salary(stod(Tokens[6]));
            e.Set_Permissions(stoi(Tokens[7]));
            return e;
        } catch (...) {
            return cls_Employee();
        }
    }

    static string EmployeeToLine(const cls_Employee& employee, const string& delimiter = "#//#") {
        return to_string(employee.Get_ID()) + delimiter +
               employee.Get_Name() + delimiter +
               employee.Get_Password() + delimiter +
               employee.Get_Phone() + delimiter +
               employee.Get_Email() + delimiter +
               employee.Get_Address() + delimiter +
               to_string(employee.Get_Salary()) + delimiter +
               to_string(employee.Get_Permissions());
    }

    // ================= Admin =================
    static cls_Admin ParseAdmin(const string& line, const string& delimiter = "#//#") {
        vector<string> Tokens = Split(line, delimiter);
        if (Tokens.size() < 7) return cls_Admin();

        try {
            cls_Admin a;
            a.Set_ID(stoi(Tokens[0]));
            a.Set_Name(Tokens[1]);
            a.Set_Password(Tokens[2]);
            a.Set_Phone(Tokens[3]);
            a.Set_Email(Tokens[4]);
            a.Set_Address(Tokens[5]);
            a.Set_Salary(stod(Tokens[6]));
            a.Set_Permissions(cls_Employee::Permissions::All);
            return a;
        } catch (...) {
            return cls_Admin();
        }
    }

    static string AdminToLine(const cls_Admin& admin, const string& delimiter = "#//#") {
        return to_string(admin.Get_ID()) + delimiter +
               admin.Get_Name() + delimiter +
               admin.Get_Password() + delimiter +
               admin.Get_Phone() + delimiter +
               admin.Get_Email() + delimiter +
               admin.Get_Address() + delimiter +
               to_string(admin.Get_Salary());
    }
};