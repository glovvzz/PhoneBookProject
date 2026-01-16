#include "Contact.h"
#include <QStringList>






Contact::Contact() {}







QString Contact::formatForFile() const {
    QString result;

    result = lastName + ";" + firstName + ";" + patronymic + ";"
             + address + ";" + birthDate + ";" + email + ";";


    QStringList phoneStrings;
    for (const auto& pn : phones) {
        phoneStrings.append(pn.type + ":" + pn.number);
    }

    result += phoneStrings.join(",");

    return result;
}









void Contact::loadFromFileString(const QString& line) {
    phones.clear();

    QStringList parts = line.split(";", Qt::KeepEmptyParts);

    if (parts.size() < 6) return;

    lastName = parts[0];
    firstName = parts[1];
    patronymic = parts[2];
    address = parts[3];
    birthDate = parts[4];
    email = parts[5];


    if (parts.size() > 6 && !parts[6].isEmpty()) {
        QString phonesStr = parts[6];
        QStringList phonePairs = phonesStr.split(",");
        for (const QString& pair : phonePairs) {
            QStringList pnParts = pair.split(":");
            if (pnParts.size() == 2) {
                PhoneNumber pn;
                pn.type = pnParts[0];
                pn.number = pnParts[1];
                phones.append(pn);
            }
        }
    }
}













QString Contact::toString() const {
    QString str = lastName + " " + firstName;
    if (!patronymic.isEmpty()) str += " " + patronymic;

    str += "\nДата рожд: " + birthDate + " | Email: " + email;
    str += "\nАдрес: " + address;
    str += "\nТелефоны: ";

    for (const auto& pn : phones) {
        str += "[" + pn.type + ": " + pn.number + "] ";
    }
    return str;
}
