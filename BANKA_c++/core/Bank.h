#ifndef BANK_H
#define BANK_H

#include <memory>
#include <string>
#include <vector>

#include "../models/Account.h"
#include "../models/CheckingAcc.h"
#include "../models/Client.h"
#include "../models/SavingsAcc.h"
#include "../utils/IdGenerator.h"

class Bank {
private:
    std::vector<Client> clients;
    std::vector<std::unique_ptr<Account>> accounts;

    void detachAccountFromClients(int accountId);
    CheckingAccount* createCheckingAccount(double initialBalance);
    SavingsAccount* createSavingsAccount(double initialBalance, double interestRate);

public:
    Bank() = default;
    ~Bank() = default;

    Bank(const Bank&) = delete;
    Bank& operator=(const Bank&) = delete;

    void addClient(const Client& client);
    Account* addAccount(std::unique_ptr<Account> account);
    void clear();

    const std::vector<Client>& getClients() const;
    const std::vector<std::unique_ptr<Account>>& getAccounts() const;

    Client* findClientById(int id);
    const Client* findClientById(int id) const;
    Client* findClientByEmail(const std::string& email);
    Client* authenticateClient(const std::string& email, const std::string& password);

    Account* findAccountById(int id);
    const Account* findAccountById(int id) const;

    Client* registerClient(
        const std::string& firstName,
        const std::string& lastName,
        const std::string& birthNumber,
        const std::string& address,
        const std::string& phone,
        const std::string& email,
        const std::string& password,
        const std::string& role = "client"
    );

    void ensureDefaultAdmin();

    CheckingAccount* createCheckingAccountForClient(int clientId, double initialBalance);
    SavingsAccount* createSavingsAccountForClient(int clientId, double initialBalance, double interestRate);

    bool transfer(int fromId, int toId, double amount);
    bool setAccountFrozen(int accountId, bool frozen);
    bool deleteAccount(int accountId);
    bool deleteClientAccount(int clientId, int accountId);
    bool depositToAccount(int accountId, double amount);
    bool withdrawFromAccount(int accountId, double amount);

    void printAccountHistory(int accountId);
};

#endif
