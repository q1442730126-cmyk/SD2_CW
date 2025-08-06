#ifndef AUTH_MANAGER_H
#define AUTH_MANAGER_H
#include <string>
#include <unordered_map>

struct UserInfo {
    std::string id;
    std::string name;
    std::string password;
    std::string role; // "student" or "admin"
};

class AuthManager {
public:
    explicit AuthManager(const std::string& filename);
    UserInfo* login(const std::string& idOrName, const std::string& password);
    void registerStudent();
    void saveUsers();
    const std::unordered_map<std::string, UserInfo>& getUsers() const { return users_; }
private:
    std::string filename_;
    std::unordered_map<std::string, UserInfo> users_;
};

#endif