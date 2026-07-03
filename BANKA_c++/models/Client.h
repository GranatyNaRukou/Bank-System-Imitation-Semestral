#ifndef CLIENT_H
#define CLIENT_H

#include <string>
#include <vector>

class Client {
private:
    int id;

    std::string firstName;
    std::string lastName;
    std::string birthNumber;
    std::string address;
    std::string phone;
    std::string email;
    std::string password;
    std::string role;

    std::vector<int> accountIds;

public:
    Client(
        int id,
        const std::string& firstName,
        const std::string& lastName,
        const std::string& birthNumber,
        const std::string& address,
        const std::string& phone,
        const std::string& email,
        const std::string& password = "",
        const std::string& role = "client"
    );

    int getId() const;

    const std::string& getFirstName() const;
    const std::string& getLastName() const;
    const std::string& getBirthNumber() const;
    const std::string& getAddress() const;
    const std::string& getPhone() const;
    const std::string& getEmail() const;
    const std::string& getPassword() const;
    const std::string& getRole() const;

    bool isAdmin() const;
    bool checkPassword(const std::string& password) const;

    void addAccountId(int accountId);
    void removeAccountId(int accountId);
    bool hasAccountId(int accountId) const;

    const std::vector<int>& getAccountIds() const;
};

#endif
