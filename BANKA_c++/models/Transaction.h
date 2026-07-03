#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <ctime>
#include <string>

enum class TransactionType {
    Deposit,
    Withdraw,
    Transfer
};

class Transaction {
private:
    int id;
    TransactionType type;
    double amount;
    int otherAccId;
    std::time_t timestamp;

public:
    Transaction(
        int id,
        TransactionType type,
        double amount,
        int otherAccId = -1,
        std::time_t timestamp = std::time(nullptr)
    );

    int getId() const;
    TransactionType getType() const;
    double getAmount() const;
    int getOtherAccId() const;
    std::time_t getTimestamp() const;
};

#endif
