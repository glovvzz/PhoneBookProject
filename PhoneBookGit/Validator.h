#ifndef VALIDATOR_H
#define VALIDATOR_H

#include <QString>

class Validator {
public:
    static QString trim(const QString& str);

    static bool isValidName(const QString& name);
    static bool isValidPhone(const QString& phone);
    static bool isValidEmail(const QString& email);
    static bool isValidDate(const QString& date);
};

#endif
