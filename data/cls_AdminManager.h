#pragma once
#include <unordered_map>
#include <vector>
#include "cls_Admin.h"
#include "cls_FileManager.h"

using namespace std;

class cls_AdminManager {
private:
    unordered_map<int, cls_Admin> _adminsMap;

public:
    cls_AdminManager() {
        _adminsMap = cls_FileManager::LoadAdmins();
    }

    const cls_Admin* FindAdmin(int id) const {
        auto it = _adminsMap.find(id);
        if (it != _adminsMap.end()) {
            return &(it->second);
        }
        return nullptr;
    }

    bool IsAdminExist(int id) const {
        return FindAdmin(id) != nullptr;
    }

    bool AddAdmin(const cls_Admin& admin) {
        if (IsAdminExist(admin.Get_ID())) return false;

        _adminsMap[admin.Get_ID()] = admin;
        if (!cls_FileManager::AddAdminToFile(admin)) {
            _adminsMap.erase(admin.Get_ID());
            return false;
        }
        return true;
    }

    bool UpdateAdmin(const cls_Admin& updatedAdmin) {
        if (!IsAdminExist(updatedAdmin.Get_ID())) return false;

        cls_Admin oldAdmin = _adminsMap[updatedAdmin.Get_ID()];
        _adminsMap[updatedAdmin.Get_ID()] = updatedAdmin;

        if (!cls_FileManager::SaveAdmins(_adminsMap)) {
            _adminsMap[updatedAdmin.Get_ID()] = oldAdmin;
            return false;
        }
        return true;
    }

    bool DeleteAdmin(int id) {
        if (!IsAdminExist(id)) return false;

        cls_Admin oldAdmin = _adminsMap[id];
        _adminsMap.erase(id);

        if (!cls_FileManager::SaveAdmins(_adminsMap)) {
            _adminsMap[id] = oldAdmin;
            return false;
        }
        return true;
    }

    vector<cls_Admin> GetAllAdmins() const {
        vector<cls_Admin> admins;
        for (const auto& pair : _adminsMap) {
            admins.push_back(pair.second);
        }
        return admins;
    }

    double GetTotalSalaries() const {
        double totalSalaries = 0.0;
        for (const auto& pair : _adminsMap) {
            totalSalaries += pair.second.Get_Salary();
        }
        return totalSalaries;
    }
};