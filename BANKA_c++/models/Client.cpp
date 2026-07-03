#include "Client.h"

#include <algorithm>

Client::Client(
    int id,
    const std::string& firstName,
    const std::string& lastName,
    const std::string& birthNumber,
    const std::string& address,
    const std::string& phone,
    const std::string& email,
    const std::string& password,
    const std::string& role
)
    : id(id),
      firstName(firstName),
      lastName(lastName),
      birthNumber(birthNumber),
      address(address),
      phone(phone),
      email(email),
      password(password),
      role(role) {}

int Client::getId() const { return id; }

const std::string& Client::getFirstName() const { return firstName; }
const std::string& Client::getLastName() const { return lastName; }
const std::string& Client::getBirthNumber() const { return birthNumber; }
const std::string& Client::getAddress() const { return address; }
const std::string& Client::getPhone() const { return phone; }
const std::string& Client::getEmail() const { return email; }
const std::string& Client::getPassword() const { return password; }
const std::string& Client::getRole() const { return role; }

bool Client::isAdmin() const {
    return role == "admin";
}

bool Client::checkPassword(const std::string& password) const { //konflikt argumentu, s p
    return this->password == password;
}

void Client::addAccountId(int accountId) {
    if (hasAccountId(accountId)) {
        return;
    }

    accountIds.push_back(accountId);
}

void Client::removeAccountId(int accountId) { //tohle je extrem---------------------------!
    accountIds.erase(
        std::remove(accountIds.begin(), accountIds.end(), accountId), //nemaze jen presklada ty co nechci na konec, a zacne mazani tim co nechci
        accountIds.end() //maze az do realneho konce //je to kvuli verzi c++ 17 nemam 20 std::erase(accountIds, accountId);
    );
}

bool Client::hasAccountId(int accountId) const {
    return std::find(accountIds.begin(), accountIds.end(), accountId) != accountIds.end(); //hleda kdyz dojde nakonec == acountsIds.end() vraci false
}

const std::vector<int>& Client::getAccountIds() const {
    return accountIds;
}
