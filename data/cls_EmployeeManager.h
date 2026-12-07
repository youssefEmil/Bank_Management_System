#pragma once
#include <iostream>
#include <unordered_map>
#include <vector>
#include "cls_Employee.h"
#include "cls_FileManager.h"

using namespace std;

class cls_EmployeeManager {
private:
    unordered_map<int, cls_Employee> _employeesMap;

public:
    cls_EmployeeManager() {
    cout << "\n>>> EMPLOYEE MANAGER CONSTRUCTOR CALLED <<<\n";

    _employeesMap = cls_FileManager::LoadEmployees();

    cout << ">>> EMPLOYEES LOADED: "
         << _employeesMap.size() << " <<<\n";
}

    const cls_Employee* FindEmployee(int id) const {
        auto it = _employeesMap.find(id);
        if (it != _employeesMap.end()) {
            return &(it->second);
        }
        return nullptr;
    }

    bool IsEmployeeExist(int id) const {
        return FindEmployee(id) != nullptr;
    }

    bool AddEmployee(const cls_Employee& employee) {
        if (IsEmployeeExist(employee.Get_ID())) return false;

        _employeesMap[employee.Get_ID()] = employee;
        if (!cls_FileManager::AddEmployeeToFile(employee)) {
            _employeesMap.erase(employee.Get_ID());
            return false;
        }
        return true;
    }

    bool UpdateEmployee(const cls_Employee& updatedEmployee) {
        if (!IsEmployeeExist(updatedEmployee.Get_ID())) return false;

        cls_Employee oldEmployee = _employeesMap[updatedEmployee.Get_ID()];
        _employeesMap[updatedEmployee.Get_ID()] = updatedEmployee;

        if (!cls_FileManager::SaveEmployees(_employeesMap)) {
            _employeesMap[updatedEmployee.Get_ID()] = oldEmployee;
            return false;
        }
        return true;
    }

    bool DeleteEmployee(int id) {
        if (!IsEmployeeExist(id)) return false;

        cls_Employee oldEmployee = _employeesMap[id];
        _employeesMap.erase(id);

        if (!cls_FileManager::SaveEmployees(_employeesMap)) {
            _employeesMap[id] = oldEmployee;
            return false;
        }
        return true;
    }

    vector<cls_Employee> GetAllEmployees() const {
        vector<cls_Employee> employees;
        for (const auto& pair : _employeesMap) {
            employees.push_back(pair.second);
        }
        return employees;
    }

    double GetTotalSalaries() const {
        double totalSalaries = 0.0;
        for (const auto& pair : _employeesMap) {
            totalSalaries += pair.second.Get_Salary();
        }
        return totalSalaries;
    }
};