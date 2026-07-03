#ifndef SAVINGS_ACCOUNT_H
#define SAVINGS_ACCOUNT_H

#include "Account.h"

class SavingsAccount : public Account {
private:
    double interestRate;

public:
    SavingsAccount(int id, double initialBalance, double interestRate);

    void applyInterest();
    double getInterestRate() const;

    std::string getType() const override;
};

#endif
