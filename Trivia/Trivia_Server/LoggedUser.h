#pragma once
#include <string.h>
#include <iostream>
class LoggedUser {
private:
	std::string _username;
public:
	std::string getUser() const;
	LoggedUser(std::string user_name);
	LoggedUser() = default;
	bool operator==(const LoggedUser& other) const;
	bool operator==(const std::string& other) const;
	bool operator<(const LoggedUser& other) const;
};