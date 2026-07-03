#include "FileService.h"
#include "../core/Bank.h"
#include "../models/CheckingAcc.h"
#include "../models/SavingsAcc.h"

#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
#include <vector>

namespace {
std::vector<std::string> split(const std::string& line, char delimiter) {
    std::vector<std::string> parts;
    std::stringstream ss(line);
    std::string part;

    while (std::getline(ss, part, delimiter)) {
        parts.push_back(part);
    }

    return parts;
}

std::string joinAccountIds(const std::vector<int>& accountIds) {
    std::ostringstream out;
    bool first = true;

    for (int accountId : accountIds) {
        if (!first) {
            out << ",";
        }
        out << accountId;
        first = false;
    }

    return out.str();
}

std::string transactionTypeToString(TransactionType type) {
    switch (type) {
        case TransactionType::Deposit:
            return "Deposit";
        case TransactionType::Withdraw:
            return "Withdraw";
        case TransactionType::Transfer:
            return "Transfer";
    }

    return "Unknown";
}

TransactionType transactionTypeFromString(const std::string& value) {
    if (value == "Withdraw") return TransactionType::Withdraw;
    if (value == "Transfer") return TransactionType::Transfer;
    return TransactionType::Deposit;
}
}

bool FileService::saveBank(const Bank& bank, const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    for (const auto& accountPtr : bank.getAccounts()) {
        const Account* acc = accountPtr.get();
        if (!acc) continue;

        file << "ACCOUNT;"
             << acc->getId() << ";"
             << acc->getType() << ";"
             << acc->getBalance() << ";"
             << (acc->isFrozen() ? "frozen" : "active");

        if (auto* sav = dynamic_cast<const SavingsAccount*>(acc)) {
            file << ";" << sav->getInterestRate();
        }

        file << "\n";

        for (const auto& transaction : acc->getTransactions()) {
            file << "TX;"
                 << acc->getId() << ";"
                 << transaction.getId() << ";"
                 << transactionTypeToString(transaction.getType()) << ";"
                 << transaction.getAmount() << ";"
                 << transaction.getOtherAccId() << ";"
                 << static_cast<long long>(transaction.getTimestamp())
                 << "\n";
        }
    }

    for (const auto& client : bank.getClients()) {
        file << "CLIENT;"
             << client.getId() << ";"
             << client.getFirstName() << ";"
             << client.getLastName() << ";"
             << client.getBirthNumber() << ";"
             << client.getAddress() << ";"
             << client.getPhone() << ";"
             << client.getEmail() << ";"
             << client.getPassword() << ";"
             << client.getRole() << ";"
             << joinAccountIds(client.getAccountIds())
             << "\n";
    }

    return true;
}

bool FileService::loadBank(Bank& bank, const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    bank.clear();

    struct ClientAccountLinks {
        int clientId;
        std::vector<int> accountIds;
    };

    std::vector<ClientAccountLinks> pendingLinks;
    std::string line;

    while (std::getline(file, line)) {
        if (line.empty()) continue;

        try {
            const auto parts = split(line, ';');

            if (parts.size() >= 4 && parts[0] == "ACCOUNT") {
                const int id = std::stoi(parts[1]);
                const std::string& type = parts[2];
                const double balance = std::stod(parts[3]);
                const bool frozen = parts.size() >= 5 && parts[4] == "frozen";
                std::unique_ptr<Account> account;

                if (type == "Checking") {
                    account = std::make_unique<CheckingAccount>(id, balance);
                } else if (type == "Savings") {
                    double rate = 0.0;
                    if (parts.size() >= 6) {
                        rate = std::stod(parts[5]);
                    } else if (parts.size() >= 5 && parts[4] != "active" && parts[4] != "frozen") {
                        rate = std::stod(parts[4]);
                    }
                    account = std::make_unique<SavingsAccount>(id, balance, rate);
                }

                if (account) {
                    account->setFrozen(frozen);
                    bank.addAccount(std::move(account));
                }
            } else if (parts.size() >= 7 && parts[0] == "TX") {
                Account* account = bank.findAccountById(std::stoi(parts[1]));
                if (!account) continue;

                account->addTransaction(
                    Transaction(
                        std::stoi(parts[2]),
                        transactionTypeFromString(parts[3]),
                        std::stod(parts[4]),
                        std::stoi(parts[5]),
                        static_cast<std::time_t>(std::stoll(parts[6]))
                    )
                );
            } else if (parts.size() >= 10 && parts[0] == "CLIENT") {
                Client client(
                    std::stoi(parts[1]),
                    parts[2],
                    parts[3],
                    parts[4],
                    parts[5],
                    parts[6],
                    parts[7],
                    parts[8],
                    parts[9]
                );

                ClientAccountLinks links{client.getId(), {}};
                if (parts.size() >= 11 && !parts[10].empty()) {
                    for (const auto& idPart : split(parts[10], ',')) {
                        if (!idPart.empty()) {
                            links.accountIds.push_back(std::stoi(idPart));
                        }
                    }
                }

                bank.addClient(client);
                pendingLinks.push_back(links);
            }
        } catch (const std::exception&) {
            std::cerr << "Skipping invalid line: " << line << std::endl;
        }
    }

    for (const auto& links : pendingLinks) {
        Client* client = bank.findClientById(links.clientId);
        if (!client) continue;

        for (int accountId : links.accountIds) {
            if (bank.findAccountById(accountId)) {
                client->addAccountId(accountId);
            }
        }
    }

    return true;
}
