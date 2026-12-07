#include <iostream>
#include <string>
#include <unordered_map>
#include <cassert>

#include "cls_Client.h"
#include "cls_FileManager.h"
#include "cls_InputHelper.h"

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

    // 1. تجهيز عميلين ببيانات مطابقة للشروط
    unordered_map<int, cls_Client> clients;
    cls_Client sender(1010, "Omar Hassan", "Omar1234", "01012345678",
                      "omar@mail.com", "New Cairo", 5000.0);
    cls_Client receiver(1011, "Sara Ahmed", "Sara1234", "01022334455",
                        "sara@mail.com", "Nasr City", 2000.0);

    clients[1010] = sender;
    clients[1011] = receiver;
    assert(cls_FileManager::SaveClients(clients, txClientFile));
    PrintClientBalances(clients, "Initial Balances");

    // 2. إيداع 1500 للعميل 1010 -> يصبح 6500.0
    assert(Deposit(clients, 1010, 1500.0));
    assert(clients[1010].Get_Balance() == 6500.0);
    cout << "\n[Deposit] +1500.0 to ID 1010 -> Success (6500.0)\n";

    // 3. سحب 1000 من العميل 1010 -> يصبح 5500.0 (أعلى من الحد الأدنى 1500.0)
    assert(Withdraw(clients, 1010, 1000.0, 1500.0));
    assert(clients[1010].Get_Balance() == 5500.0);
    cout << "[Withdraw] -1000.0 from ID 1010 -> Success (5500.0)\n";

    // محاولة سحب مبلغ يخل بالحد الأدنى (مثلاً 4500.0 يترك 1000.0 < 1500.0) -> يجب أن تُرفض
    assert(!Withdraw(clients, 1010, 4500.0, 1500.0));
    cout << "[Withdraw Guard] Rejecting withdrawal breaking min balance -> Success\n";

    // 4. تحويل 2000 من العميل 1010 إلى العميل 1011 -> يصبح 1010: 3500.0 و 1011: 4000.0
    assert(Transfer(clients, 1010, 1011, 2000.0, 1500.0));
    assert(clients[1010].Get_Balance() == 3500.0);
    assert(clients[1011].Get_Balance() == 4000.0);
    cout << "[Transfer] 2000.0 from ID 1010 to ID 1011 -> Success\n";

    // 5. حفظ التغييرات النهائية في الملف وإعادة قراءتها للتحقق
    assert(cls_FileManager::SaveClients(clients, txClientFile));
    unordered_map<int, cls_Client> reloaded = cls_FileManager::LoadClients(txClientFile);
    assert(reloaded[1010].Get_Balance() == 3500.0);
    assert(reloaded[1011].Get_Balance() == 4000.0);

    PrintClientBalances(reloaded, "Final Balances After Persistence Reload");
    cout << "\nALL FINANCIAL TRANSACTION TESTS PASSED!\n";
    return 0;
}