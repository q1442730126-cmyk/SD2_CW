#include "AuthManager.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <iomanip>


AuthManager::AuthManager(const std::string& filename) : filename_(filename)
{
    std::ifstream in(filename_);
    if (!in.is_open()) {
        std::cerr << "Failed to open " << filename_ << '\n';
        return;
    }

    std::string line;
    while (std::getline(in, line)) {
        std::stringstream ss(line);
        std::string id, name, pwd, role;

        std::getline(ss, id,   ',');
        std::getline(ss, name, ',');
        std::getline(ss, pwd,  ',');
        std::getline(ss, role, ',');

    
        id  .erase(id  .find_last_not_of(" \r\n") + 1);
        name.erase(name.find_last_not_of(" \r\n") + 1);
        pwd .erase(pwd .find_last_not_of(" \r\n") + 1);
        role.erase(role.find_last_not_of(" \r\n") + 1);

        users_[id] = {id, name, pwd, role};
    }
}


UserInfo* AuthManager::login(const std::string& idOrName,
                             const std::string& password)
{
 
    auto it = users_.find(idOrName);
    if (it != users_.end() && it->second.password == password)
        return &it->second;


    for (auto& [id, user] : users_) {
        if (user.name == idOrName && user.password == password)
            return &user;
    }
    return nullptr;  
}


void AuthManager::registerStudent()
{
    std::string name, password;
    std::cout << "\033[1;36m>>> Enter new student name: \033[0m";
    std::cin  >> name;
    std::cout << "\033[1;36m>>> Enter password: \033[0m";
    std::cin  >> password;

   
    std::string id = "S" + std::to_string(users_.size() + 1001);

    users_[id] = {id, name, password, "student"};
    saveUsers();

    std::cout << "Student registered with ID: " << id << '\n';
}


void AuthManager::saveUsers()
{
    std::ofstream out(filename_);
    if (!out.is_open()) {
        std::cerr << "Cannot write " << filename_ << '\n';
        return;
    }
    for (auto& [id, user] : users_) {
        out << user.id << ','
            << user.name << ','
            << user.password << ','
            << user.role << '\n';
    }
}
