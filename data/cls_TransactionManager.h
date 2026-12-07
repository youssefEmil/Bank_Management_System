#pragma once
#include <string>
#include "cls_ClientManager.h"
#include "cls_Client.h"
#include "cls_Validation.h"
#include "Global.h"
#include "cls_Date.h"
#include "cls_FileManager.h"

using namespace std;

class cls_TransactionManager {
private:
    cls_ClientManager* _ClientManager = nullptr;

    static string _PrepareTransferLogRecord(const cls_Client& Sender, const cls_Client& Receiver, double Amount, const string& delimiter = "#//#") {
        return cls_Date::GetSystemDateTimeString() + delimiter +
               to_string(Sender.Get_ID()) + delimiter +
               to_string(Receiver.Get_ID()) + delimiter +
               to_string(Amount) + delimiter +
               to_string(Sender.Get_Balance()) + delimiter +
               to_string(Receiver.Get_Balance()) + delimiter +
               CurrentUser.Get_Name();
    }

public:
    explicit cls_TransactionManager(cls_ClientManager* clientManager)
        : _ClientManager(clientManager) {}

    bool Deposit(int ID, double Amount) {
        if (_ClientManager == nullptr || Amount <= 0) return false;

        const cls_Client* clientPtr = _ClientManager->FindClient(ID);
        if (clientPtr == nullptr) return false;

        double newBalance = clientPtr->Get_Balance() + Amount;
        if (!cls_Validation::IsValidBalance(newBalance)) return false;

        cls_Client updatedClient = *clientPtr;
        updatedClient.Set_Balance(newBalance);

        return _ClientManager->UpdateClient(updatedClient);
    }

    bool Withdraw(int ID, double Amount) {
        if (_ClientManager == nullptr || Amount <= 0) return false;

        const cls_Client* clientPtr = _ClientManager->FindClient(ID);
        if (clientPtr == nullptr) return false;

        double newBalance = clientPtr->Get_Balance() - Amount;
        if (!cls_Validation::IsValidBalance(newBalance)) return false;

        cls_Client updatedClient = *clientPtr;
        updatedClient.Set_Balance(newBalance);

        return _ClientManager->UpdateClient(updatedClient);
    }

    bool Transfer(int SenderID, int ReceiverID, double Amount) {
        if (_ClientManager == nullptr || Amount <= 0 || SenderID == ReceiverID) return false;

        const cls_Client* senderPtr = _ClientManager->FindClient(SenderID);
        const cls_Client* receiverPtr = _ClientManager->FindClient(ReceiverID);

        if (senderPtr == nullptr || receiverPtr == nullptr) return false;

        double senderNewBalance = senderPtr->Get_Balance() - Amount;
        double receiverNewBalance = receiverPtr->Get_Balance() + Amount;

        if (!cls_Validation::IsValidBalance(senderNewBalance) || !cls_Validation::IsValidBalance(receiverNewBalance)) {
            return false;
        }

        cls_Client oldSender = *senderPtr;
        cls_Client updatedSender = *senderPtr;
        cls_Client updatedReceiver = *receiverPtr;

        updatedSender.Set_Balance(senderNewBalance);
        updatedReceiver.Set_Balance(receiverNewBalance);

        if (!_ClientManager->UpdateClient(updatedSender)) {
            return false;
        }

        if (!_ClientManager->UpdateClient(updatedReceiver)) {
            _ClientManager->UpdateClient(oldSender);
            return false;
        }

        string record = _PrepareTransferLogRecord(updatedSender, updatedReceiver, Amount);
        cls_FileManager::AddTransferLogLineToFile(record, "TransferLog.txt");

        return true;
    }

    double GetTotalBalances() const {
        if (_ClientManager == nullptr) return 0.0;
        return _ClientManager->GetTotalBalances();
    }
};