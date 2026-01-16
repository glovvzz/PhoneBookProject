#include "Validator.h"
#include <regex>
#include <ctime>
#include <iostream>

string Validator::trim(const string& str) {
    size_t first = str.find_first_not_of(' ');
    if (string::npos == first) return str;
    size_t last = str.find_last_not_of(' ');
    return str.substr(first, (last - first + 1));
}

bool Validator::isValidName(string name) {
    if (name.empty()) return false;
    
    
    regex re("^[a-zA-Zа-яА-Я0-9][a-zA-Zа-яА-Я0-9\\s-]*$");
    
    if (!regex_match(name, re)) return false;
    if (name.back() == '-') return false; 
   
    if (!isalpha((unsigned char)name[0]) && !isdigit((unsigned char)name[0])) { 
         
         if (isdigit((unsigned char)name[0])) return false;
    }
    return true;
}

bool Validator::isValidPhone(string phone) {
    
    regex re(R"(^(\+7|8)[\s\(]*\d{3}[\s\)]*\d{3}[\s-]?\d{2}[\s-]?\d{2}$)");
    return regex_match(phone, re);
}

bool Validator::isValidEmail(string email) {
   
    regex re(R"(^[a-zA-Z0-9]+@[a-zA-Z0-9]+\.[a-zA-Z0-9]+$)");
    return regex_match(email, re);
}

bool Validator::isValidDate(string date) {
    if (date.length() != 10) return false;
    if (date[2] != '.' || date[5] != '.') return false;

    try {
        int d = stoi(date.substr(0, 2));
        int m = stoi(date.substr(3, 2));
        int y = stoi(date.substr(6, 4));

        if (m < 1 || m > 12) return false;

        int daysInMonth[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        
        
        bool isLeap = (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
        if (isLeap) daysInMonth[2] = 29;

        if (d < 1 || d > daysInMonth[m]) return false;

        
        time_t t = time(0);
        tm* now = localtime(&t);
        int curY = now->tm_year + 1900;
        int curM = now->tm_mon + 1;
        int curD = now->tm_mday;

        if (y > curY) return false;
        if (y == curY && m > curM) return false;
        if (y == curY && m == curM && d > curD) return false;

        return true;
    }
    catch (...) {
        return false;
    }
}