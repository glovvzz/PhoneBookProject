#ifndef CONTACT_H
#define CONTACT_H

#include <QString>
#include <QList>

struct PhoneNumber {
    QString type;
    QString number;
};

class Contact {
public:
    QString firstName;
    QString lastName;
    QString patronymic;
    QString address;
    QString birthDate;
    QString email;
    QList<PhoneNumber> phones;

    Contact();

    QString formatForFile() const;


    void loadFromFileString(const QString& line);


    QString toString() const;
};

#endif
