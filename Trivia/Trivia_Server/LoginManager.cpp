#include "LoginManager.h"

// A basic constructor.
LoginManager::LoginManager(const std::shared_ptr <IDatabase>& db) : _database(db) {}

/*
A function that tries to signup a user based on if he already exists or not.
*/
void LoginManager::signup(const std::string& user_name, const std::string& password, const std::string& email)
{
    if (!_database->doesUserExist(user_name))
    {
        LoggedUser new_user = LoggedUser(user_name);
        _LoggedUsers.push_back(new_user);
        _database->addNewUser(user_name, password, email);
    }
    else
    {
        throw std::runtime_error("User name taken!!! try a different one, maybe even a better one :)");
    }
}

/*
A function that tries to log in a user based on if he exists, if he is already logged in, and if the password he entered even match.
*/
void LoginManager::login(const std::string& user_name, const std::string& password)
{
    if (!(_database->doesUserExist(user_name))) // in case he does not exist
    {
        throw  std::runtime_error("User does not exist !!!");
    }
    else if (!(_database->doesPasswordMatch(user_name, password))) //  in case he tries to enter the wrong password.
    {
        throw  std::runtime_error("Wrong password !!!");
    }
    else if (std::find(_LoggedUsers.begin(), _LoggedUsers.end(), user_name) != _LoggedUsers.end()) // in case he is currently already logged in.
    {
        throw  std::runtime_error("user already logged in !!!");
    }
    else
    {
        _LoggedUsers.push_back(LoggedUser(user_name)); // You wrote to me : "Use smart pointers", why ?
    }
}

/*
A function that take's a user name and logging him out of the system.
*/
void LoginManager::logout(const std::string& user_name)
{
    std::erase_if(_LoggedUsers, [&user_name](const LoggedUser& user) {return user.getUser() == user_name; }); // my code looks like something straight out of chat gpt
}

LoggedUser LoginManager::getUser(const std::string& user_name)
{
    auto userToFind = std::find_if(_LoggedUsers.begin(), _LoggedUsers.end(), [&user_name](const LoggedUser& user) {return user.getUser() == user_name; });
    if (userToFind == _LoggedUsers.end())
    {
        throw std::runtime_error("No such user to remove !");
    }
    return *userToFind;
}


// a getter to the logged users vector.
std::vector<LoggedUser>& LoginManager::getLoggedUsers()
{
    return _LoggedUsers;
}
