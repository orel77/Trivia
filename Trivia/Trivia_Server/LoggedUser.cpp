#include "LoggedUser.h"

// a constructor for logged user.
LoggedUser::LoggedUser(std::string user_name)
{
	_username = user_name;
}

// a getter for the username.
std::string LoggedUser::getUser() const
{
	return _username;
}

// comparing 2 logged users using this two following operators.
bool LoggedUser::operator==(const LoggedUser& other) const
{
	return _username == other.getUser();
}

bool LoggedUser::operator==(const std::string& other) const
{
	return _username == other;
}

bool LoggedUser::operator<(const LoggedUser& other) const
{
	return _username < other.getUser();
}
