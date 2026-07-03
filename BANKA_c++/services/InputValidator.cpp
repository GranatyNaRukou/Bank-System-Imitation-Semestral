#include "InputValidator.h"

#include <algorithm>
#include <regex>
#include <string>

namespace {
bool isBirthNumberDivisibleBy11(const std::string& value) {
    std::string digits = value;

    digits.erase(
        std::remove(digits.begin(), digits.end(), '/'),
        digits.end()
    );

    if (digits.size() != 10) {
        return false;
    }

    long long remainder = std::stoll(digits) % 11;

    return remainder == 0;
}
}

bool InputValidator::isValidName(const std::string& value) {
    static const std::regex pattern("^[A-Za-z][A-Za-z ]{1,49}$");
    return std::regex_match(value, pattern);
}

bool InputValidator::isValidBirthNumber(const std::string& value) {
    static const std::regex pattern("^\\d{6}/?\\d{4}$");
    return std::regex_match(value, pattern) && isBirthNumberDivisibleBy11(value);
}

bool InputValidator::isValidAddress(const std::string& value) {
    static const std::regex pattern("^[A-Za-z0-9 .,'/-]{5,80}$");
    return std::regex_match(value, pattern);
}

bool InputValidator::isValidPhone(const std::string& value) {
    static const std::regex pattern("^(\\+420 ?)?[0-9]{3} ?[0-9]{3} ?[0-9]{3}$");
    return std::regex_match(value, pattern);
}

bool InputValidator::isValidEmail(const std::string& value) {
    static const std::regex pattern("^[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\\.[A-Za-z]{2,}$");
    return std::regex_match(value, pattern);
}

bool InputValidator::isValidPassword(const std::string& value) {
    static const std::regex pattern("^.{6,}$");
    return std::regex_match(value, pattern);
}
