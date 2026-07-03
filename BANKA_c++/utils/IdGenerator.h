#ifndef IDGENERATOR_H
#define IDGENERATOR_H

class IdGenerator {
private:
    static int clientId;
    static int accountId;

public:
    static int getNextClientId();
    static int getNextAccountId();
    static void ensureNextClientIdAfter(int id);
    static void ensureNextAccountIdAfter(int id);
};

#endif
