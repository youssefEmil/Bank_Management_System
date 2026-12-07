#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include "cls_Client.h"
#include "cls_Employee.h"
#include "cls_Admin.h"
#include "cls_Parser.h"


using namespace std;

class cls_FileManager {
private:
    cls_FileManager() = default;

public:
    // ================= Clients =================
    static bool AddClientToFile(const cls_Client& client, const string& fileName = "Clients.txt") {
        fstream file;
        file.open(fileName, ios::out | ios::app);
        if (file.is_open()) {
            file << cls_Parser::ClientToLine(client) << "\n";
            file.close();
            return true;
        }
        return false;
    }

    static unordered_map<int, cls_Client> LoadClients(const string& fileName = "Clients.txt") {
        unordered_map<int, cls_Client> clientsMap;
        fstream file;
        file.open(fileName, ios::in);
        if (file.is_open()) {
            string line;
            while (getline(file, line)) {
                if (!line.empty()) {
                    cls_Client c = cls_Parser::ParseClient(line);
                    clientsMap[c.Get_ID()] = c;
                }
            }
            file.close();
        }
        return clientsMap;
    }

    static bool SaveClients(const unordered_map<int, cls_Client>& clientsMap, const string& fileName = "Clients.txt") {
        fstream file;
        file.open(fileName, ios::out);
        if (file.is_open()) {
            for (const auto& pair : clientsMap) {
                file << cls_Parser::ClientToLine(pair.second) << "\n";
            }
            file.close();
            return true;
        }
        return false;
    }

    // ================= Employees =================
    static bool AddEmployeeToFile(const cls_Employee& employee, const string& fileName = "Employees.txt") {
        fstream file;
        file.open(fileName, ios::out | ios::app);
        if (file.is_open()) {
            file << cls_Parser::EmployeeToLine(employee) << "\n";
            file.close();
            return true;
        }
        return false;
    }

    
static unordered_map<int, cls_Employee> LoadEmployees(
    const string& fileName = "Employees.txt")
{
    unordered_map<int, cls_Employee> employeesMap;

    fstream file;
    file.open(fileName, ios::in);

    cout << "\n========== Employee File Debug ==========\n";
    cout << "File Name: " << fileName << endl;
    cout << "File Opened: "
         << (file.is_open() ? "YES" : "NO") << endl;

    if (file.is_open())
    {
        string line;
        int lineNumber = 0;

        while (getline(file, line))
        {
            lineNumber++;

            cout << "\nReading Line " << lineNumber << ": "
                 << line << endl;

            if (!line.empty())
            {
                cls_Employee employee =
                    cls_Parser::ParseEmployee(line);

                cout << "Parsed Employee ID: "
                     << employee.Get_ID() << endl;

                if (employee.Get_ID() != 0)
                {
                    employeesMap[employee.Get_ID()] = employee;
                }
                else
                {
                    cout << "Warning: Invalid Employee Data!"
                         << endl;
                }
            }
        }

        file.close();
    }
    else
    {
        cout << "ERROR: Could not open Employees.txt!" << endl;
    }

    cout << "\nTotal Employees Loaded: "
         << employeesMap.size() << endl;

    cout << "=========================================\n";

    return employeesMap;
}


    static bool SaveEmployees(const unordered_map<int, cls_Employee>& employeesMap, const string& fileName = "Employees.txt") {
        fstream file;
        file.open(fileName, ios::out);
        if (file.is_open()) {
            for (const auto& pair : employeesMap) {
                file << cls_Parser::EmployeeToLine(pair.second) << "\n";
            }
            file.close();
            return true;
        }
        return false;
    }

    // ================= Admins =================
    static bool AddAdminToFile(const cls_Admin& admin, const string& fileName = "Admins.txt") {
        fstream file;
        file.open(fileName, ios::out | ios::app);
        if (file.is_open()) {
            file << cls_Parser::AdminToLine(admin) << "\n";
            file.close();
            return true;
        }
        return false;
    }

    static unordered_map<int, cls_Admin> LoadAdmins(const string& fileName = "Admins.txt") {
        unordered_map<int, cls_Admin> adminsMap;
        fstream file;
        file.open(fileName, ios::in);
        if (file.is_open()) {
            string line;
            while (getline(file, line)) {
                if (!line.empty()) {
                    cls_Admin admin = cls_Parser::ParseAdmin(line);
                    adminsMap[admin.Get_ID()] = admin;
                }
            }
            file.close();
        }
        return adminsMap;
    }

    static bool SaveAdmins(const unordered_map<int, cls_Admin>& adminsMap, const string& fileName = "Admins.txt") {
        fstream file;
        file.open(fileName, ios::out);
        if (file.is_open()) {
            for (const auto& pair : adminsMap) {
                file << cls_Parser::AdminToLine(pair.second) << "\n";
            }
            file.close();
            return true;
        }
        return false;
    }

    // ================= Logs =================
    static bool AddLoginRegisterLineToFile(const string& line, const string& fileName = "LoginRegister.txt") {
        fstream file;
        file.open(fileName, ios::out | ios::app);
        if (file.is_open()) {
            file << line << "\n";
            file.close();
            return true;
        }
        return false;
    }

    static bool AddTransferLogLineToFile(const string& line, const string& fileName = "TransferLog.txt") {
        fstream file;
        file.open(fileName, ios::out | ios::app);
        if (file.is_open()) {
            file << line << "\n";
            file.close();
            return true;
        }
        return false;
    }

    
};