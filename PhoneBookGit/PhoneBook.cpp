#include "PhoneBook.h"
#include <QFile>
#include <QTextStream>
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>
#include <QDebug>





PhoneBook::PhoneBook(QString pathOrDbName, bool useDb) {
    this->isDbMode = useDb;
    if (isDbMode) {
        connectToDb(pathOrDbName);
    } else {
        filePath = pathOrDbName;
        loadFromFile();
    }
}








PhoneBook::~PhoneBook() {
    if (isDbMode) { if (db.isOpen()) db.close(); }
    else { saveToFile(); }
}






bool PhoneBook::connectToDb(QString dbName) {
    db = QSqlDatabase::addDatabase("QPSQL");
    db.setHostName("localhost");
    db.setDatabaseName(dbName);
    if (!db.open()) {
        qDebug() << "Ошибка БД:" << db.lastError().text();
        return false;
    }
    return true;
}








void PhoneBook::add(const Contact &c) {
    if (isDbMode) {
        QSqlQuery query;
        query.prepare("INSERT INTO contacts (first_name, last_name, patronymic, address, birth_date, email) VALUES (:fn, :ln, :pat, :addr, :bd, :em) RETURNING id");
        query.bindValue(":fn", c.firstName); query.bindValue(":ln", c.lastName); query.bindValue(":pat", c.patronymic);
        query.bindValue(":addr", c.address); query.bindValue(":bd", c.birthDate); query.bindValue(":em", c.email);

        if (query.exec() && query.next()) {
            int newId = query.value(0).toInt();
            for (const auto& phone : c.phones) {
                QSqlQuery qPhone;
                qPhone.prepare("INSERT INTO phones (contact_id, type, number) VALUES (:cid, :type, :num)");
                qPhone.bindValue(":cid", newId); qPhone.bindValue(":type", phone.type); qPhone.bindValue(":num", phone.number);
                qPhone.exec();
            }
        }
    } else {
        cache.append(c);
        saveToFile();
    }
}








void PhoneBook::edit(int id, const Contact &c) {
    if (isDbMode) {
        QSqlQuery query;
        query.prepare("UPDATE contacts SET first_name=:fn, last_name=:ln, patronymic=:pat, address=:addr, birth_date=:bd, email=:em WHERE id=:id");
        query.bindValue(":fn", c.firstName); query.bindValue(":ln", c.lastName); query.bindValue(":pat", c.patronymic);
        query.bindValue(":addr", c.address); query.bindValue(":bd", c.birthDate); query.bindValue(":em", c.email); query.bindValue(":id", id);
        query.exec();

        QSqlQuery delPh; delPh.prepare("DELETE FROM phones WHERE contact_id=:id");
        delPh.bindValue(":id", id); delPh.exec();

        for (const auto& phone : c.phones) {
            QSqlQuery qPh;
            qPh.prepare("INSERT INTO phones (contact_id, type, number) VALUES (:cid, :type, :num)");
            qPh.bindValue(":cid", id); qPh.bindValue(":type", phone.type); qPh.bindValue(":num", phone.number);
            qPh.exec();
        }
    } else {
        if (id >= 0 && id < cache.size()) { cache[id] = c; saveToFile(); }
    }
}










void PhoneBook::remove(int id) {
    if (isDbMode) {
        QSqlQuery query; query.prepare("DELETE FROM contacts WHERE id = :id");
        query.bindValue(":id", id); query.exec();
    } else {
        if (id >= 0 && id < cache.size()) { cache.removeAt(id); saveToFile(); }
    }
}








QList<int> PhoneBook::search(QString text) {
    QList<int> result;
    if (isDbMode) {
        QSqlQuery query;
        query.prepare("SELECT id FROM contacts WHERE first_name ILIKE :t OR last_name ILIKE :t");
        query.bindValue(":t", "%" + text + "%");
        if (query.exec()) { while (query.next()) result.append(query.value(0).toInt()); }
    } else {
        for(int i=0; i<cache.size(); i++) {
            if (cache[i].lastName.contains(text, Qt::CaseInsensitive) || cache[i].firstName.contains(text, Qt::CaseInsensitive))
                result.append(i);
        }
    }
    return result;
}












Contact PhoneBook::get(int id) {
    Contact c;
    if (isDbMode) {
        QSqlQuery query; query.prepare("SELECT * FROM contacts WHERE id = :id");
        query.bindValue(":id", id);
        if (query.exec() && query.next()) {
            c.firstName = query.value("first_name").toString();
            c.lastName = query.value("last_name").toString();
            c.patronymic = query.value("patronymic").toString();
            c.address = query.value("address").toString();
            c.birthDate = query.value("birth_date").toString();
            c.email = query.value("email").toString();
        }
        QSqlQuery qPh; qPh.prepare("SELECT type, number FROM phones WHERE contact_id = :id");
        qPh.bindValue(":id", id);
        if (qPh.exec()) {
            while(qPh.next()) {
                PhoneNumber pn; pn.type = qPh.value("type").toString(); pn.number = qPh.value("number").toString();
                c.phones.append(pn);
            }
        }
    } else {
        if (id >= 0 && id < cache.size()) c = cache[id];
    }
    return c;
}







void PhoneBook::loadFromFile() {
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return;
    QTextStream in(&file);
    cache.clear();

    while (!in.atEnd()) {
        QString line = in.readLine();
        if (line.trimmed().isEmpty()) continue;
        Contact c;
        c.loadFromFileString(line);
        if (!c.lastName.isEmpty() || !c.firstName.isEmpty()) {
            cache.append(c);
        }
    }
    file.close();
}





void PhoneBook::saveToFile() {
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) return;

    QTextStream out(&file);

    for (const Contact &c : cache) {

        out << c.formatForFile() << "\n";
    }

    file.close();
}
