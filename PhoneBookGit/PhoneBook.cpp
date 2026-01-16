#include "PhoneBook.h"
#include <fstream>
#include <algorithm>
#include <iostream>

PhoneBook::PhoneBook(string file) {
    fileName = file;
    load(); 
}

void PhoneBook::add(Contact c) {
    contacts.push_back(c);
    save(); 
}

void PhoneBook::remove(int index) {
    if (index >= 0 && index < contacts.size()) {
        contacts.erase(contacts.begin() + index);
        save();
    }
}

void PhoneBook::edit(int index, Contact c) {
    if (index >= 0 && index < contacts.size()) {
        contacts[index] = c;
        save();
    }
}

void PhoneBook::sortData(int mode) {
    sort(contacts.begin(), contacts.end(), [mode](const Contact& a, const Contact& b) {
        if (mode == 1) return a.lastName < b.lastName;
        return a.firstName < b.firstName;
    });
}

vector<int> PhoneBook::search(string query) {
    vector<int> resultIndices;
    for (size_t i = 0; i < contacts.size(); ++i) {
        
        bool found = false;
        if (contacts[i].lastName.find(query) != string::npos) found = true;
        else if (contacts[i].firstName.find(query) != string::npos) found = true;
        else if (contacts[i].email.find(query) != string::npos) found = true;
        else {
            for (auto& p : contacts[i].phones) {
                if (p.number.find(query) != string::npos) {
                    found = true; 
                    break; 
                }
            }
        }
        
        if (found) resultIndices.push_back(i);
    }
    return resultIndices;
}

void PhoneBook::save() {
    ofstream out(fileName);
    if (out.is_open()) {
        for (auto& c : contacts) {
            out << c.serialize() << endl;
        }
        out.close();
    } else {
        cerr << "Ошибка записи в файл!" << endl;
    }
}

void PhoneBook::load() {
    contacts.clear();
    ifstream in(fileName);
    if (!in.is_open()) return; 
    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        Contact c;
        c.deserialize(line);
        contacts.push_back(c);
    }
    in.close();
}

void PhoneBook::printAll() {
    if (contacts.empty()) {
        cout << "Справочник пуст.\n";
        return;
    }
    for (size_t i = 0; i < contacts.size(); ++i) {
        cout << "ID: " << i << " | ";
        contacts[i].print();
    }
}

int PhoneBook::size() { return contacts.size(); }
Contact PhoneBook::get(int index) { return contacts[index]; }