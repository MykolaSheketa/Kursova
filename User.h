#ifndef UNTITLED1_USER_H
#define UNTITLED1_USER_H

#include <string>
#include <utility>

struct User {
    int badgeId;
    std::string username;
    std::string password;
    std::string role;

    // Constructor for easy initialization
    User(int id, std::string uname, std::string pwd, std::string urole)
        : badgeId(id), username(std::move(uname)), password(std::move(pwd)), role(std::move(urole)) {}
};

#endif //UNTITLED1_USER_H
