#include <string>
#include <fstream>
#include <iostream>
#include "masterPassword.h"

bool masterPasswordExists(const std::string& filename){
    std::ifstream in(filename);
    if (!in){
        return false;
    }
    else{
        return true;
    }
}

void setMasterPassword(const std::string& filename){
    std::string pass;
    std::cout << "Please enter a new password";
    std::cin >> pass;
    size_t store = std::hash<std::string>{}(pass);
    std::ofstream out(filename);
    out << store;
}

bool verifyMasterPassword(const std::string& filename){
    std::string pass;
    std::cout << "Enter your master password: ";
    std::cin >> pass;
    size_t attempt = std::hash<std::string>{}(pass);

    //pull old master password
    std::ifstream in(filename);
    size_t stored;
    in >> stored;

    if(stored == attempt){
        return true;
    }
    else{
        return false;
    }

    return false;
}

