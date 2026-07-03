#include "Bank.h"

#include <iostream>

void Bank::detachAccountFromClients(int accountId) { // projizdi clienty a vola odstraneni podle id
    for (auto& client : clients) {
        client.removeAccountId(accountId);
    }
}

void Bank::addClient(const Client& client) { // v bance pribyva klient, prepisuje se static ID podle id clients
    clients.push_back(client);
    IdGenerator::ensureNextClientIdAfter(client.getId());
}

Account* Bank::addAccount(std::unique_ptr<Account> account) { // banka prevezme vlastnictvi accountu
    if (!account) return nullptr;

    Account* rawAccount = account.get();
    accounts.push_back(std::move(account));
    IdGenerator::ensureNextAccountIdAfter(rawAccount->getId());
    return rawAccount;
}

void Bank::clear() {    //maze obsah instance banky
    clients.clear();
    accounts.clear();
}

const std::vector<Client>& Bank::getClients() const {
    return clients;
}

const std::vector<std::unique_ptr<Account>>& Bank::getAccounts() const {
    return accounts;
}

Client* Bank::findClientById(int id) {// vraci odkaz na clienta
    for (auto& client : clients) {
        if (client.getId() == id) {
            return &client;
        }
    }

    return nullptr;
}

const Client* Bank::findClientById(int id) const { //vraci odkaz na klienta read only
    for (const auto& client : clients) {
        if (client.getId() == id) {
            return &client;
        }
    }

    return nullptr;
}

Client* Bank::findClientByEmail(const std::string& email) { //najde clienta podle mailu
    for (auto& client : clients) {
        if (client.getEmail() == email) {
            return &client;
        }
    }

    return nullptr;
}

Client* Bank::authenticateClient(const std::string& email, const std::string& password) {//najde klienta zkontroluje jestli sedi heslo a vrati klienta
    Client* client = findClientByEmail(email);
    if (!client || !client->checkPassword(password)) {
        return nullptr;
    }

    return client;
}

Account* Bank::findAccountById(int id) { //vraci account
    for (auto& acc : accounts) {
        if (acc && acc->getId() == id) {
            return acc.get();
        }
    }
    return nullptr;
}

const Account* Bank::findAccountById(int id) const { //vraci account read only
    for (const auto& acc : accounts) {
        if (acc && acc->getId() == id) {
            return acc.get();
        }
    }
    return nullptr;
}

Client* Bank::registerClient(
    const std::string& firstName,
    const std::string& lastName,
    const std::string& birthNumber,
    const std::string& address,
    const std::string& phone,
    const std::string& email,
    const std::string& password,
    const std::string& role
) {
    if (firstName.empty() || lastName.empty() || birthNumber.empty() ||
        address.empty() || phone.empty() || email.empty() || password.empty()) {
        return nullptr;
    }

    if (findClientByEmail(email)) {
        return nullptr;
    }

    clients.emplace_back( //rovnou vytvori clienta automaticky vola konstruktor
        IdGenerator::getNextClientId(),
        firstName,
        lastName,
        birthNumber,
        address,
        phone,
        email,
        password,
        role
    );

    return &clients.back(); // vrati posledniho klienta tedy toho prave ted vytvoreneho
}

void Bank::ensureDefaultAdmin() { //vytvori admin ucet
    if (!findClientByEmail("admin")) {
        clients.emplace_back(
            IdGenerator::getNextClientId(),
            "System",
            "Administrator",
            "admin",
            "Bank",
            "",
            "admin",
            "admin",
            "admin"
        );
    }
}

CheckingAccount* Bank::createCheckingAccount(double initialBalance) { //private helper
    auto account = std::make_unique<CheckingAccount>(
        IdGenerator::getNextAccountId(),
        initialBalance
    );
    return static_cast<CheckingAccount*>(addAccount(std::move(account)));
}

SavingsAccount* Bank::createSavingsAccount(double initialBalance, double interestRate) { //private helper
    auto account = std::make_unique<SavingsAccount>(
        IdGenerator::getNextAccountId(),
        initialBalance,
        interestRate
    );
    return static_cast<SavingsAccount*>(addAccount(std::move(account)));
}

CheckingAccount* Bank::createCheckingAccountForClient(int clientId, double initialBalance) { //uz se v podstate jen prirazuje ID
    Client* client = findClientById(clientId);
    if (!client) return nullptr;

    CheckingAccount* account = createCheckingAccount(initialBalance);
    if (account) {
        client->addAccountId(account->getId());
    }
    return account;
}

SavingsAccount* Bank::createSavingsAccountForClient(
    int clientId,
    double initialBalance,
    double interestRate
) {
    Client* client = findClientById(clientId);
    if (!client) return nullptr;

    SavingsAccount* account = createSavingsAccount(initialBalance, interestRate);
    if (account) {
        client->addAccountId(account->getId());
    }
    return account;
}

bool Bank::transfer(int fromId, int toId, double amount) { //posilani penez z uctu na ucet
    if (amount <= 0 || fromId == toId) return false;

    Account* from = findAccountById(fromId);
    Account* to = findAccountById(toId);

    if (!from || !to) return false;
    if (from->isFrozen() || to->isFrozen()) return false;
    if (!from->withdraw(amount, toId)) return false;

    return to->deposit(amount, fromId);
}

bool Bank::setAccountFrozen(int accountId, bool frozen) { //zmrazeni prostredku
    Account* account = findAccountById(accountId);
    if (!account) return false;

    account->setFrozen(frozen);
    return true;
}

bool Bank::deleteAccount(int accountId) { //!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
    for (auto it = accounts.begin(); it != accounts.end(); ++it) {
        if ((*it)->getId() == accountId) {
            detachAccountFromClients(accountId);
            accounts.erase(it);
            return true;
        }
    }

    return false;
}

bool Bank::deleteClientAccount(int clientId, int accountId) { //smaže acc u clienta
    Client* client = findClientById(clientId);
    if (!client || !client->hasAccountId(accountId)) {
        return false;
    }

    return deleteAccount(accountId);
}

bool Bank::depositToAccount(int accountId, double amount) { //vklad peněz
    Account* account = findAccountById(accountId);
    return account && account->deposit(amount);
}

bool Bank::withdrawFromAccount(int accountId, double amount) { //odběr peněz
    Account* account = findAccountById(accountId);
    return account && account->withdraw(amount);
}

void Bank::printAccountHistory(int accountId) {
    Account* account = findAccountById(accountId);
    if (!account) {
        std::cout << "Account not found" << std::endl;
        return;
    }

    account->printHistory();
}
