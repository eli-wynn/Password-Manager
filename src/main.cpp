#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include "masterPassword.h"

using namespace std;


struct Credential {
    int idnum;
    string service;
    string username;
    string password;

};

//prints the credential in a digestable format
void print(const Credential& cred){
    cout << "Service: " << cred.service << "| Username: " << cred.username << "| Password: " << cred.password <<"\n";
}

//adds a credential to the vault
void add(vector<Credential>& vault, string service, string user, string pass){
    Credential temp;
    temp.service = service;
    temp.username = user;
    temp.password = pass;
    vault.push_back(temp);
}

//displays the entire vault
void display(const vector<Credential>& vault){
    for (const auto& c : vault){
        print(c);
    }
}

//helper function for the search and remove functions - it returns the index of a credential
size_t findByService(const vector<Credential>& vault, const string& serv){
    for (size_t i=0; i<vault.size(); ++i){
        if(vault[i].service == serv){
            return i;
        }
    }
    return vault.size();
}

//searchs for a credential and returns true if it is there and false if it is not
bool search(const vector<Credential>& vault, const string& serv, Credential& outResult){
    size_t index = findByService(vault, serv);
    if(index == vault.size()){
        cout << "Credential Not Found\n";
        return false;
    }
    outResult = vault[index];
    return true;
}

//removes a credential from the vault
bool remove(vector<Credential>& vault, const string& serv){
    size_t index = findByService(vault, serv);
    if(index == vault.size()){
        cout << "Credential Not Found\n";
        return false;
    }
    vault.erase(vault.begin() + index);
    return true;
}


//saves the credential vault
void saveVault(const vector<Credential>& vault, const string& filename){
    ofstream out(filename);
    if (!out){
        cout << "file couldn't be opened";
    }
    else{
        for (const auto& c: vault){
            out << c.service << "," << c.username << "," << c.password << "\n";
        }
    }
    
}


//loads the password vault (the variables are separated by commas and the credentials by newline)
bool loadVault(vector<Credential>& vault, const string& filename){
    ifstream in(filename);
    if (!in){
        return false;
    }
    vault.clear();

    string line;
    while (getline(in, line)){     
        istringstream ss(line);
        string service, username, password;

        getline(ss, service, ',');
        getline(ss, username, ',');
        getline(ss, password, ',');
        add(vault, service, username, password);
    }

    return true;
}

int main(){
    int choice = 0;
    vector<Credential> vault;

    const string masterFile = "master.hash";

    if (!masterPasswordExists(masterFile)) {
        setMasterPassword(masterFile);
    }
    else {
        bool authenticated = false;
        while (!authenticated) {
            authenticated = verifyMasterPassword(masterFile);
            if (!authenticated) {
                cout << "Incorrect password, try again.\n";
            }
        }
    }


    while (choice != 7){
        cout << "1. Add \n 2. List \n 3. Search \n 4. Delete \n 5. Save \n 6. Load \n 7. Quit\n";
        cin >> choice;
        if(choice == 1){
            string storeS;
            string storeUser;
            string storePass;
            cout << "Enter the service: ";
            cin  >> storeS;
            cout << "Enter the username: ";
            cin  >> storeUser;
            cout << "Enter the password: ";
            cin  >> storePass;
            add(vault, storeS, storeUser, storePass);
            continue;
        }
        else if(choice == 2){
            display(vault);
        }
        else if(choice == 3){
            string storeS;
            Credential cred;
            cout << "Enter a service: ";
            cin >> storeS;
            if(search(vault, storeS, cred)){
                print(cred);
            }
        }
        else if(choice == 4){
            string storeS;
            cout << "Enter a service: ";
            cin >> storeS;
            if(remove(vault, storeS)){
                cout << storeS << " record has been removed\n";
            }
        }
        else if(choice == 5){
            saveVault(vault, "vault.txt");
            cout << "Vault saved\n";
        }
        else if(choice == 6){
            if(loadVault(vault, "vault.txt")){
                cout << "Vault loaded\n";
            }
            else{
                cout << "No saved vault found\n";
            }
        }
        else if(choice == 7){
            break;
        }
        else{
            continue;
        }
    }
    return 0;
}
