#include "IRequestHandler.h"

std::string IRequestHandler::getUser() const
{
    return _userName;
}

void IRequestHandler::setUser(std::string&& userName)
{
    _userName = std::move(userName);
}

void IRequestHandler::setUser(const std::string& userName)
{
    _userName = userName;
}


