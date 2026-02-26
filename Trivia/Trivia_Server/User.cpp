#include "User.h"

// A constructor.
User::User(int id, const std::string& UserName, const std::string& Password) : _user_id(id), _user_name(UserName), _password(Password) {}

// bounch of getters :
int User::getId() const
{
    return _user_id;
}

std::string User::getUser() const
{
    return _user_name;
}

std::string User::getPassword() const
{
    return _password;
}