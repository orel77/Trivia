#pragma once
#include <vector>
#include <algorithm>
#include <string>
#include <iostream>

#include "IDatabase.h"
#include "LoggedUser.h"
#include "SqliteDataBase.h"

class LoginManager {
private:
	std::vector<LoggedUser> _LoggedUsers;
	std::shared_ptr <IDatabase> _database; // changed the type .
public:
	LoginManager() = default;
	LoginManager(const std::shared_ptr <IDatabase>& db);
	void signup(const std::string& user_name, const std::string& password, const std::string& email);
	void login(const std::string& user_name, const std::string& password);
	void logout(const std::string& user_name);
	LoggedUser getUser(const std::string& user_name);
	std::vector<LoggedUser>& getLoggedUsers();
};