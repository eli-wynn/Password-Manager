#include <iostream>
#include <string>
#include <vector>
using namespace std;


struct Credential {
    int idnum;
    string service;
    string username;
    string password;

};


void print(const Credential& cred){
    cout << "Service: " << cred.service << "| Username: " << cred.username << "| Password: " << cred.password <<"\n";
}

void add(vector<Credential>& vault, string service, string user, string pass){
    Credential temp;
    temp.service = service;
    temp.username = user;
    temp.password = pass;
    vault.push_back(temp);
}

void display(const vector<Credential>& vault){
    for (const auto& c : vault){
        print(c);
    }
}

size_t findByService(const vector<Credential>& vault, const string& serv){
    for (size_t i=0; i<vault.size(); ++i){
        if(vault[i].service == serv){
            return i;
        }
    }
    return vault.size();
}

bool search(const vector<Credential>& vault, const string& serv, Credential& outResult){
    size_t index = findByService(vault, serv);
    if(index == vault.size()){
        cout << "Credential Not Found\n";
        return false;
    }
    outResult = vault[index];
    return true;
}

bool remove(vector<Credential>& vault, const string& serv){
    size_t index = findByService(vault, serv);
    if(index == vault.size()){
        cout << "Credential Not Found\n";
        return false;
    }
    vault.erase(vault.begin() + index);
    return true;
}

int main(){
    int choice = 0;
    vector<Credential> vault;
    while (choice != 5){
        cout << "1. Add \n 2. List \n 3. Search \n 4. Delete \n 5. Quit\n";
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
            break;
        }
        else{
            continue;
        }
    }
    return 0;
}
