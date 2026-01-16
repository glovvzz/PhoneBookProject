#include "Validator.h"
#include <QRegularExpression>
#include <QDate>






QString Validator::trim(const QString& str) {
    QString res = str.trimmed();

    res.remove(";");
    return res;
}









bool Validator::isValidName(const QString& name) {
    if (name.isEmpty()) return false;

    QRegularExpression re("^[a-zA-Zа-яА-ЯёЁ][a-zA-Zа-яА-ЯёЁ]*$");

    if (!re.match(name).hasMatch()) return false;
    if (name.endsWith("-")) return false;


    if (name[0].isDigit()) return false;

    return true;
}





bool Validator::isValidPhone(const QString& phone) {

    QRegularExpression re(R"(^(\+7|8)[\s\(]?\d{3}[\s\)]?\d{3}[\s-]?\d{2}[\s-]?\d{2}$)");
    return re.match(phone).hasMatch();
}







bool Validator::isValidEmail(const QString& email) {

    QRegularExpression re(R"(^[a-zA-Z][a-zA-Z0-9._-]+@[a-zA-Z]+\.[a-zA-Z]+$)");
    return re.match(email).hasMatch();
}




bool Validator::isValidDate(const QString& date) {

    QDate d = QDate::fromString(date, "dd.MM.yyyy");
    if (!d.isValid()) return false;


    if (d >= QDate::currentDate()) return false;

    return true;
}
