#include "CheckingAcc.h"

CheckingAccount::CheckingAccount(int id, double initialBalance)
    : Account(id, initialBalance) {}

std::string CheckingAccount::getType() const {
    return "Checking";
}

bool CheckingAccount::withdraw(double amount) {
    return withdraw(amount, -1);
}

bool CheckingAccount::withdraw(double amount, int otherAccId) {
    if (isFrozen()) return false;
    if (amount <= 0) return false;
    if (balance - amount < -500) return false;

    balance -= amount;
    addTransaction(
        Transaction(nextTransactionId(), TransactionType::Withdraw, amount, otherAccId)
    );

    return true;
}
