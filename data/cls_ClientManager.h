#pragma once
#include <unordered_map>
#include <vector>
#include "cls_Client.h"
#include "cls_FileManager.h"    

using namespace std;

class cls_ClientManager {
private:
    unordered_map<int, cls_Client> _clientsMap;

public:
    cls_ClientManager() {
        _clientsMap = cls_FileManager::LoadClients();
    }

    const cls_Client* FindClient(int id) const {
        auto it = _clientsMap.find(id);
        if (it != _clientsMap.end()) {
            return &(it->second);
        }
        return nullptr;
    }

    bool IsClientExist(int id) const {
        return FindClient(id) != nullptr;
    }

    bool AddClient(const cls_Client& client) {
        if (IsClientExist(client.Get_ID())) return false;

        _clientsMap[client.Get_ID()] = client;
        if (!cls_FileManager::AddClientToFile(client)) {
            _clientsMap.erase(client.Get_ID());
            return false;
        }
        return true;
    }

    bool UpdateClient(const cls_Client& updatedClient) {
        if (!IsClientExist(updatedClient.Get_ID())) return false;

        cls_Client oldClient = _clientsMap[updatedClient.Get_ID()];
        _clientsMap[updatedClient.Get_ID()] = updatedClient;

        if (!cls_FileManager::SaveClients(_clientsMap)) {
            _clientsMap[updatedClient.Get_ID()] = oldClient;
            return false;
        }
        return true;
    }

    bool DeleteClient(int id) {
        if (!IsClientExist(id)) return false;

        cls_Client oldClient = _clientsMap[id];
        _clientsMap.erase(id);

        if (!cls_FileManager::SaveClients(_clientsMap)) {
            _clientsMap[id] = oldClient;
            return false;
        }
        return true;
    }

    vector<cls_Client> GetAllClients() const {
        vector<cls_Client> clients;
        for (const auto& pair : _clientsMap) {
            clients.push_back(pair.second);
        }
        return clients;
    }

    double GetTotalBalances() const {
        double totalBalance = 0.0;
        for (const auto& pair : _clientsMap) {
            totalBalance += pair.second.Get_Balance();
        }
        return totalBalance;
    }
};