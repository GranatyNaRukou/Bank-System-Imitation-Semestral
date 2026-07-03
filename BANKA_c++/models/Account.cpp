#include "Account.h"
#include "../utils/TimeUtils.h"

Account::Account(int id, double initialBalance)
    : id(id), balance(initialBalance), frozen(false) {}

int Account::getId() const { return id; }

double Account::getBalance() const { return balance; }

bool Account::isFrozen() const { return frozen; }

void Account::setFrozen(bool frozen) {
    this->frozen = frozen;
}

const std::vector<Transaction>& Account::getTransactions() const {
    return transactions;
}

bool Account::deposit(double amount) {
    return deposit(amount, -1);
}

bool Account::deposit(double amount, int otherAccId) {
    if (frozen) return false;
    if (amount <= 0) return false;

    balance += amount;
    transactions.push_back(
        Transaction(nextTransactionId(), TransactionType::Deposit, amount, otherAccId)
    );

    return true;
}

bool Account::withdraw(double amount) {
    return withdraw(amount, -1);
}

bool Account::withdraw(double amount, int otherAccId) {
    if (frozen) return false;
    if (amount <= 0) return false;
    if (balance < amount) return false;

    balance -= amount;
    transactions.push_back(
        Transaction(nextTransactionId(), TransactionType::Withdraw, amount, otherAccId)
    );

    return true;
}

void Account::addTransaction(const Transaction& transaction) {
    transactions.push_back(transaction);
}

void Account::printHistory() const {
    for (const auto& t : getTransactions()) {
        std::cout << "ID: " << t.getId() << " Amount: ";
        if (t.getType() == TransactionType::Withdraw) {
            std::cout << "-";
        }
        std::cout << t.getAmount()
                  << " Time: " << TimeUtils::formatTime(t.getTimestamp());
        if (t.getOtherAccId() != -1) {
            std::cout << " Other account: " << t.getOtherAccId();
        }
        std::cout << std::endl;
    }
}

int Account::nextTransactionId() const {
    return static_cast<int>(transactions.size()) + 1;
}
