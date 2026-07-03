#ifndef FILESERVICE_H
#define FILESERVICE_H

#include <string>

class Bank;

class FileService {
public:
    static bool saveBank(const Bank& bank, const std::string& filename);
    static bool loadBank(Bank& bank, const std::string& filename);
};

#endif
