#ifndef CHECKING_ACCOUNT_H
#define CHECKING_ACCOUNT_H

#include "Account.h"

class CheckingAccount : public Account {
public:
    CheckingAccount(int id, double initialBalance);

    bool withdraw(double amount) override;
    bool withdraw(double amount, int otherAccId) override;

    std::string getType() const override;
};

#endif
