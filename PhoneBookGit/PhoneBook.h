#pragma once
#include "Contact.h"
#include <vector>
#include <string>

class PhoneBook {
private:
    vector<Contact> contacts;
    string fileName;

public:
    PhoneBook(string file);
    
    void add(Contact c);
    void remove(int index);
    void edit(int index, Contact c);
    
    
    void sortData(int mode);
    
    
    vector<int> search(string query);
    
    void save();
    void load();
    
    void printAll();
    int size();
    Contact get(int index);
};