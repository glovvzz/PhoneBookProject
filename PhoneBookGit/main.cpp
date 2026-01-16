#include <iostream>
#include "PhoneBook.h"
#include "Validator.h"


Contact inputContact() {
    Contact c;
    string buf;

    do {
        cout << "Фамилия: ";
        getline(cin, buf);
        buf = Validator::trim(buf);
    } while (!Validator::isValidName(buf));
    c.lastName = buf;

    do {
        cout << "Имя: ";
        getline(cin, buf);
        buf = Validator::trim(buf);
    } while (!Validator::isValidName(buf));
    c.firstName = buf;

    
    cout << "Отчество (Enter чтобы пропустить): ";
    getline(cin, buf);
    c.patronymic = Validator::trim(buf);
    if (!c.patronymic.empty() && !Validator::isValidName(c.patronymic)) {
        cout << "Некорректное отчество, будет пустым.\n";
        c.patronymic = "";
    }

    cout << "Адрес: ";
    getline(cin, c.address);

    do {
        cout << "Дата рождения (ДД.ММ.ГГГГ): ";
        getline(cin, buf);
        buf = Validator::trim(buf);
    } while (!Validator::isValidDate(buf));
    c.birthDate = buf;

    do {
        cout << "Email: ";
        getline(cin, buf);
        buf = Validator::trim(buf); 
        
        string cleanEmail = ""; 
        for(char ch : buf) if(ch != ' ') cleanEmail += ch; 
        buf = cleanEmail;
    } while (!Validator::isValidEmail(buf));
    c.email = buf;

    
    while (true) {
        PhoneNumber pn;
        cout << "Тип телефона (раб/дом/моб): ";
        getline(cin, pn.type);
        
        do {
            cout << "Номер: ";
            getline(cin, buf);
            buf = Validator::trim(buf);
        } while (!Validator::isValidPhone(buf));
        pn.number = buf;
        
        c.phones.push_back(pn);

        cout << "Добавить еще номер? (1 - да, 0 - нет): ";
        getline(cin, buf);
        if (buf != "1") break;
    }

    return c;
}

int main() {
    setlocale(LC_ALL, "Russian"); 
    PhoneBook book("data.txt");
    
    while (true) {
        cout << "\n=== МЕНЮ ===\n";
        cout << "1. Добавить контакт\n";
        cout << "2. Показать все\n";
        cout << "3. Найти\n";
        cout << "4. Редактировать\n";
        cout << "5. Удалить\n";
        cout << "6. Сортировать (1-Фамилия, 2-Имя)\n";
        cout << "0. Выход\n";
        cout << "Выбор: ";
        
        string choiceStr;
        getline(cin, choiceStr);
        int choice = 0;
        try { choice = stoi(choiceStr); } catch(...) { choice = -1; }

        if (choice == 0) break;
        
        switch (choice) {
            case 1: {
                Contact c = inputContact();
                book.add(c);
                cout << "Сохранено!\n";
                break;
            }
            case 2:
                book.printAll();
                break;
            case 3: {
                cout << "Введите поисковый запрос: ";
                string q;
                getline(cin, q);
                vector<int> res = book.search(q);
                if (res.empty()) cout << "Ничего не найдено.\n";
                else {
                    for (int idx : res) {
                        cout << "Найдено ID: " << idx << endl;
                        book.get(idx).print();
                    }
                }
                break;
            }
            case 4: {
                cout << "Введите ID для редактирования: ";
                string idStr; getline(cin, idStr);
                try {
                    int id = stoi(idStr);
                    if (id >= 0 && id < book.size()) {
                        cout << "Введите новые данные:\n";
                        Contact newC = inputContact();
                        book.edit(id, newC);
                    } else cout << "Неверный ID\n";
                } catch(...) {}
                break;
            }
            case 5: {
                cout << "Введите ID для удаления: ";
                string idStr; getline(cin, idStr);
                try {
                    int id = stoi(idStr);
                    book.remove(id);
                    cout << "Удалено.\n";
                } catch(...) {}
                break;
            }
            case 6: {
                cout << "Поле (1-Фам, 2-Имя): ";
                string m; getline(cin, m);
                if (m == "1") book.sortData(1);
                if (m == "2") book.sortData(2);
                break;
            }
        }
    }
    return 0;
}