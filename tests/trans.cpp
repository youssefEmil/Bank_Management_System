#include <iostream>
#include <string>
#include <unordered_map>
#include <cassert>

#include "../core/cls_Client.h"
#include "../data/cls_FileManager.h"
#include "../ui/cls_InputHelper.h"

using namespace std;

static bool Deposit(unordered_map<int, cls_Client>& clients, int clientId, double amount) {
    auto it = clients.find(clientId);
    if (it == clients.end() || amount <= 0.0) {
        return false;
    }
    it->second.Set_Balance(it->second.Get_Balance() + amount);
    return true;
}

static bool Withdraw(unordered_map<int, cls_Client>& clients, int clientId, double amount, double minBalance = 1500.0) {
    auto it = clients.find(clientId);
    if (it == clients.end() || amount <= 0.0) {
        return false;
    }
    double currentBalance = it->second.Get_Balance();
    if (amount > currentBalance || (currentBalance - amount) < minBalance) {
        return false;
    }
    it->second.Set_Balance(currentBalance - amount);
    return true;
}

static bool Transfer(unordered_map<int, cls_Client>& clients, int fromId, int toId, double amount, double minBalance = 1500.0) {
    if (fromId == toId) {
        return false;
    }
    auto fromIt = clients.find(fromId);
    auto toIt = clients.find(toId);
    if (fromIt == clients.end() || toIt == clients.end() || amount <= 0.0) {
        return false;
    }

    double senderBalance = fromIt->second.Get_Balance();
    if (amount > senderBalance || (senderBalance - amount) < minBalance) {
        return false;
    }

    fromIt->second.Set_Balance(senderBalance - amount);
    toIt->second.Set_Balance(toIt->second.Get_Balance() + amount);
    return true;
}

static void PrintClientBalances(const unordered_map<int, cls_Client>& clients, const string& title) {
    cout << "\n--- " << title << " ---\n";
    for (const auto& kv : clients) {
        cout << "  ID: " << kv.first
             << " | Name: " << kv.second.Get_Name()
             << " | Balance: " << kv.second.Get_Balance() << "\n";
    }
}

int main() {
    const string txClientFile = "Test_Transactions_Clients.txt";

    unordered_map<int, cls_Client> clients;
    cls_Client sender(1010, "Omar Hassan", "Omar1234", "01012345678",
                      "omar@mail.com", "New Cairo", 5000.0);
    cls_Client receiver(1011, "Sara Ahmed", "Sara1234", "01022334455",
                        "sara@mail.com", "Nasr City", 2000.0);

    clients[1010] = sender;
    clients[1011] = receiver;
    assert(cls_FileManager::SaveClients(clients, txClientFile));
    PrintClientBalances(clients, "Initial Balances");

    assert(Deposit(clients, 1010, 1500.0));
    assert(clients[1010].Get_Balance() == 6500.0);
    cout << "\n[Deposit] +1500.0 to ID 1010 -> Success (6500.0)\n";

    assert(Withdraw(clients, 1010, 1000.0, 1500.0));
    assert(clients[1010].Get_Balance() == 5500.0);
    cout << "[Withdraw] -1000.0 from ID 1010 -> Success (5500.0)\n";

    assert(!Withdraw(clients, 1010, 4500.0, 1500.0));
    cout << "[Withdraw Guard] Rejecting withdrawal breaking min balance -> Success\n";

    assert(Transfer(clients, 1010, 1011, 2000.0, 1500.0));
    assert(clients[1010].Get_Balance() == 3500.0);
    assert(clients[1011].Get_Balance() == 4000.0);
    cout << "[Transfer] 2000.0 from ID 1010 to ID 1011 -> Success\n";

    assert(cls_FileManager::SaveClients(clients, txClientFile));
    unordered_map<int, cls_Client> reloaded = cls_FileManager::LoadClients(txClientFile);
    assert(reloaded[1010].Get_Balance() == 3500.0);
    assert(reloaded[1011].Get_Balance() == 4000.0);

    PrintClientBalances(reloaded, "Final Balances After Persistence Reload");
    cout << "\nALL FINANCIAL TRANSACTION TESTS PASSED!\n";
    return 0;
}
