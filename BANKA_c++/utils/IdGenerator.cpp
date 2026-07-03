#include "IdGenerator.h"

int IdGenerator::clientId = 100000;
int IdGenerator::accountId = 100000000;

int IdGenerator::getNextClientId() {
    return clientId++;
}

int IdGenerator::getNextAccountId() {
    return accountId++;
}

void IdGenerator::ensureNextClientIdAfter(int id) {
    if (clientId <= id) {
        clientId = id + 1;
    }
}

void IdGenerator::ensureNextAccountIdAfter(int id) {
    if (accountId <= id) {
        accountId = id + 1;
    }
}
