#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include <unordered_map>
#include <cassert>

#include "cls_Client.h"
#include "cls_Employee.h"
#include "cls_Admin.h"
#include "cls_Parser.h"
#include "cls_FileManager.h"
#include "cls_InputHelper.h"

using namespace std;

enum enPermissions {
    pNone = 0,
    pListClients = 1 << 0,      // 1
    pAddClient = 1 << 1,        // 2
    pUpdateClient = 1 << 2,     // 4
    pDeleteClient = 1 << 3,     // 8
    pTransactions = 1 << 4,     // 16
    pManageEmployees = 1 << 5,  // 32
    pAll = -1
};

static bool HasPermission(int userPermissions, int requiredPermission) {
    if (userPermissions == pAll) return true;
    return (userPermissions & requiredPermission) == requiredPermission;
}

static string ReadLine(const string& prompt) {
    string input;
    cout << prompt;
    getline(cin, input);
    return input;
}

static double ReadDouble(const string& prompt) {
    double val = 0.0;
    cout << prompt;
    while (!(cin >> val)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "  Invalid number! Try again: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return val;
}

static bool AskYesNo(const string& question) {
    char ans = 'n';
    cout << question << " (y/n): ";
    cin >> ans;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return (ans == 'y' || ans == 'Y');
}

static int AssignPermissionsInteractive() {
    cout << "\n  --- Assign Permissions ---\n";
    if (AskYesNo("  Give ALL permissions?")) {
        return pAll;
    }

    int perms = pNone;
    if (AskYesNo("  Allow List Clients?"))      perms |= pListClients;
    if (AskYesNo("  Allow Add Client?"))       perms |= pAddClient;
    if (AskYesNo("  Allow Update Client?"))    perms |= pUpdateClient;
    if (AskYesNo("  Allow Delete Client?"))    perms |= pDeleteClient;
    if (AskYesNo("  Allow Transactions?"))     perms |= pTransactions;
    if (AskYesNo("  Allow Manage Employees?")) perms |= pManageEmployees;
    return perms;
}

static void SeedSingleAdmin(const string& adminFile) {
    cls_Admin admin(9001, "Super Admin", "Admin123", "01012345678",
                    "admin@bank.com", "New Cairo", 25000.0);
    ofstream out(adminFile, ios::trunc);
    assert(out.is_open());
    out << cls_Parser::EmployeeToLine(admin) << "\n";
    out.close();
}

static int AddEmployeeFlow(const string& empFile) {
    cout << "\n=== [Step 2] Add Employee With Permissions ===\n";
    int empId = cls_InputHelper::ReadInt("  Employee ID (e.g. 9002): ");
    string name = ReadLine("  Name (5-20 letters): ");
    string password = cls_InputHelper::ReadPasswordMasked("  Password (8+ chars, A-Z, a-z, 0-9): ");
    string phone = ReadLine("  Phone (10-15 digits): ");
    string email = ReadLine("  Email: ");
    string address = ReadLine("  Address (5-100 chars): ");
    double salary = ReadDouble("  Salary (>= 15000): ");
    int perms = AssignPermissionsInteractive();

    cls_Employee emp(empId, name, password, phone, email, address, salary, perms);

    ofstream out(empFile, ios::app);
    assert(out.is_open());
    out << cls_Parser::EmployeeToLine(emp) << "\n";
    out.close();

    cout << "  -> Employee [" << name << "] saved to [" << empFile << "] with permissions = " << perms << "\n";
    return perms;
}

static void ClientsAndTransactionsFlow(const string& clientFile, int activePermissions) {
    cout << "\n=== [Step 3] Clients & Transactions Test ===\n";

    unordered_map<int, cls_Client> emptyMap;
    assert(cls_FileManager::SaveClients(emptyMap, clientFile));

    if (!HasPermission(activePermissions, pAddClient)) {
        cout << "  -> Access Denied: Missing Add Client permission.\n";
        return;
    }

    cls_Client c1(1010, "Omar Hassan", "Omar1234", "01012345678",
                  "omar@mail.com", "New Cairo", 2000.0);
    assert(cls_FileManager::AddClientToFile(c1, clientFile));
    cout << "  -> Added client ID 1010 with initial balance: 2000.0\n";

    unordered_map<int, cls_Client> clients = cls_FileManager::LoadClients(clientFile);
    assert(clients.find(1010) != clients.end());

    if (HasPermission(activePermissions, pUpdateClient)) {
        clients[1010].Set_Address("Maadi");
        cout << "  -> Updated client ID 1010 address to: Maadi\n";
    }

    if (HasPermission(activePermissions, pTransactions)) {
        // إيداع 1500 ليصبح الرصيد 3500.0
        double currentBalance = clients[1010].Get_Balance();
        clients[1010].Set_Balance(currentBalance + 1500.0);
        cout << "  -> Deposit +1500.0 executed. New balance: " << clients[1010].Get_Balance() << "\n";
    }

    assert(cls_FileManager::SaveClients(clients, clientFile));

    // إعادة التحميل من الملف للتحقق النهائي
    unordered_map<int, cls_Client> reloaded = cls_FileManager::LoadClients(clientFile);
    assert(reloaded[1010].Get_Address() == "Maadi");
    assert(reloaded[1010].Get_Balance() == 3500.0);
    cout << "  -> Verified persistence in [" << clientFile << "] successfully!\n";
}

int main() {
    const string adminFile = "Test_All_Admins.txt";
    const string empFile = "Test_All_Employees.txt";
    const string clientFile = "Test_All_Clients.txt";

    // تجهيز ملف الأدمن بحساب واحد فقط (9001 / Admin123)
    SeedSingleAdmin(adminFile);

    cout << "=== [Step 1] Admin Login ===\n";
    int id = cls_InputHelper::ReadInt("  Enter Admin ID (9001): ");
    string pass = cls_InputHelper::ReadPasswordMasked("  Enter Admin Password (Admin123): ");

    if (id != 9001 || pass != "Admin123") {
        cout << "\n  Invalid login credentials!\n";
        return 1;
    }

    cout << "  -> Logged in as Super Admin (Full Permissions).\n";

    int assignedPerms = AddEmployeeFlow(empFile);
    ClientsAndTransactionsFlow(clientFile, assignedPerms);

    cout << "\n========================================\n";
    cout << "  ALL END-TO-END SYSTEM TESTS COMPLETED!\n";
    cout << "========================================\n";
    return 0;
}