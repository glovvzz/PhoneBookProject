#include "Contact.h"
#include <sstream>

Contact::Contact() {}


string Contact::serialize() {
    stringstream ss;
    ss << lastName << ";" << firstName << ";" << patronymic << ";"
       << address << ";" << birthDate << ";" << email << ";";
    
    
    for (size_t i = 0; i < phones.size(); ++i) {
        ss << phones[i].type << ":" << phones[i].number;
        if (i < phones.size() - 1) ss << ",";
    }
    return ss.str();
}

void Contact::deserialize(string line) {
    phones.clear();
    stringstream ss(line);
    string segment;
    vector<string> data;

    
    while (getline(ss, segment, ';')) {
        data.push_back(segment);
    }

    if (data.size() < 6) return; 

    lastName = data[0];
    firstName = data[1];
    patronymic = data[2];
    address = data[3];
    birthDate = data[4];
    email = data[5];

    
    if (data.size() > 6 && !data[6].empty()) {
        stringstream phonesStream(data[6]);
        string phonePair;
        
        while (getline(phonesStream, phonePair, ',')) {
            size_t delimPos = phonePair.find(':');
            if (delimPos != string::npos) {
                PhoneNumber pn;
                pn.type = phonePair.substr(0, delimPos);
                pn.number = phonePair.substr(delimPos + 1);
                phones.push_back(pn);
            }
        }
    }
}

void Contact::print() {
    cout << lastName << " " << firstName << " " << patronymic << endl;
    cout << "Дата рожд: " << birthDate << " | Email: " << email << endl;
    cout << "Адрес: " << address << endl;
    cout << "Телефоны: ";
    for (auto& p : phones) {
        cout << "[" << p.type << ": " << p.number << "] ";
    }
    cout << "\n-----------------------------------\n";
}