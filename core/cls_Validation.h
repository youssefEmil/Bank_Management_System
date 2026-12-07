#pragma once
#include <cctype>
#include <limits>
#include <string>

using namespace std;

class cls_Validation {
private:
    cls_Validation() = default;

public:
    static bool IsLengthInRange(const string& text, size_t min, size_t max) {
        return (min <= text.size() && text.size() <= max);
    }

    static bool IsNumberInRange(double value, double min, double max = numeric_limits<double>::max()) {
        return (min <= value && value <= max);
    }

    static bool IsValidName(const string& name) {
        if (!IsLengthInRange(name, 5, 20)) return false;
        for (const auto ch : name) {
            if (!isalpha(static_cast<unsigned char>(ch)) && ch != ' ') {
                return false;
            }
        }
        return true;
    }

    static bool IsValidPassword(const string& password) {
        if (!IsLengthInRange(password, 8, 20)) return false;
        bool hasUpper = false, hasLower = false, hasDigit = false;
        for (const auto ch : password) {
            unsigned char uch = static_cast<unsigned char>(ch);
            if (isupper(uch)) hasUpper = true;
            if (islower(uch)) hasLower = true;
            if (isdigit(uch)) hasDigit = true;
        }
        return hasUpper && hasLower && hasDigit;
    }

    static bool IsValidBalance(double balance) {
        return IsNumberInRange(balance, 1500.0, 1000000000.0);
    }

    static bool IsValidSalary(double salary) {
        return IsNumberInRange(salary, 15000.0, 1000000000.0);
    }

    static bool IsValidPhone(const string& phone) {
        if (!IsLengthInRange(phone, 10, 15)) return false;
        for (char ch : phone) {
            if (!isdigit(static_cast<unsigned char>(ch)) && ch != '+') return false;
        }
        return true;
    }

    static bool IsValidAddress(const string& address) {
        return IsLengthInRange(address, 5, 100);
    }
};