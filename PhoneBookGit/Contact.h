#pragma once
#include <string>
#include <vector>
#include <iostream>

using namespace std;


struct PhoneNumber {
    string type;  
    string number;
};

class Contact {
public:
    string firstName;
    string lastName;
    string patronymic;
    string address;
    string birthDate; 
    string email;
    vector<PhoneNumber> phones;

    Contact();
    
    
    string serialize();
    
    void deserialize(string line);
    
    
    void print();
};