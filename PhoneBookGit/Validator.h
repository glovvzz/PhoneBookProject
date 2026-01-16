#pragma once
#include <string>

using namespace std;

class Validator {
public:
    
    static string trim(const string& str);
    
    static bool isValidName(string name);   
    static bool isValidPhone(string phone); 
    static bool isValidEmail(string email);
    static bool isValidDate(string date);  
};