#ifndef INPUTVALIDATOR_H
#define INPUTVALIDATOR_H

#include <string>

class InputValidator {
public:
    
    static bool isValidName(const std::string& value);
    static bool isValidBirthNumber(const std::string& value);
    static bool isValidAddress(const std::string& value);
    static bool isValidPhone(const std::string& value);
    static bool isValidEmail(const std::string& value);
    static bool isValidPassword(const std::string& value);
};

#endif
