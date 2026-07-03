#include "SavingsAcc.h"

SavingsAccount::SavingsAccount(int id, double initialBalance, double interestRate)
    : Account(id, initialBalance), interestRate(interestRate) {}

void SavingsAccount::applyInterest() {
    const double interest = balance * interestRate;
    if (interest > 0) {
        deposit(interest);
    }
}

double SavingsAccount::getInterestRate() const {
    return interestRate;
}

std::string SavingsAccount::getType() const {
    return "Savings";
}
