#include "Transaction.h"

Transaction::Transaction(
    int id,
    TransactionType type,
    double amount,
    int otherAccId,
    std::time_t timestamp
)
    : id(id),
      type(type),
      amount(amount),
      otherAccId(otherAccId),
      timestamp(timestamp) {}

int Transaction::getId() const { return id; }
TransactionType Transaction::getType() const { return type; }
double Transaction::getAmount() const { return amount; }
int Transaction::getOtherAccId() const { return otherAccId; }
std::time_t Transaction::getTimestamp() const { return timestamp; }
