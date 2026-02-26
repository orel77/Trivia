#pragma once
#include <iostream>
#include <string>
class User
{
public:
	int getId() const;
	std::string getUser() const;
	std::string getPassword() const;
	User(int id, const std::string& UserName, const std::string& Password);
	~User() = default;

private:
	int _user_id; // can be a short int.
	std::string _user_name;
	std::string _password;
};