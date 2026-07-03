#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <iostream>
#include <vector>
#include "Transaction.h"

class Account {
protected:
    int id;
    double balance;
    bool frozen;
    std::vector<Transaction> transactions;

    int nextTransactionId() const;

public:
    Account(int id, double initialBalance);
    virtual ~Account() = default;

    int getId() const;
    double getBalance() const;
    bool isFrozen() const;
    void setFrozen(bool frozen);
    virtual std::string getType() const = 0;
    const std::vector<Transaction>& getTransactions() const;

    virtual bool deposit(double amount);
    virtual bool deposit(double amount, int otherAccId);
    virtual bool withdraw(double amount);
    virtual bool withdraw(double amount, int otherAccId);

    void addTransaction(const Transaction& transaction);
    void printHistory() const;
};

#endif
