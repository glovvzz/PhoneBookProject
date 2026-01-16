#ifndef PHONEBOOK_H
#define PHONEBOOK_H
#include "Contact.h"
#include <QList>
#include <QString>
#include <QSqlDatabase>




class PhoneBook {
public:
    PhoneBook(QString pathOrDbName, bool useDb = false);
    ~PhoneBook();
    void add(const Contact& contact);
    void edit(int id, const Contact& contact);
    void remove(int id);
    QList<int> search(QString query);
    Contact get(int id);

private:
    QString filePath;
    QList<Contact> cache;
    bool isDbMode;
    QSqlDatabase db;

    void loadFromFile();
    void saveToFile();
    bool connectToDb(QString dbName);
};
#endif
