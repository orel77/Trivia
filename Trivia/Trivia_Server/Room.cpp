#include "Room.h"

// A constructor for room, setting the users vector to be empty.
Room::Room(const RoomData& metaData) : _metadata(metaData), _users(NULL) {}

// A distractor, that will remove all of the users from the room. 
Room::~Room()
{
    for (const auto& user : _users)
    {
        removeUser(user);
    }
}


//Pushing a given user to the logged users vector.
void Room::addUser(const LoggedUser& userToAdd)
{
    _users.push_back(userToAdd);
}

//Removing a given user from the room's logged users vector. 
void Room::removeUser(const LoggedUser& userToRemove)
{
    _users.erase(std::remove(_users.begin(), _users.end(), userToRemove), _users.end());
}

void Room::removeUser(const std::string& userToRemove)
{
    _users.erase(std::remove_if(_users.begin(), _users.end(), [&userToRemove](const LoggedUser& loggedUser) {return loggedUser == userToRemove; }), _users.end());
}

// a setter for isActive.
void Room::setIsActive(const int val) // 0 - not started, 1 - mid game, 2 - game ended.
{
    _metadata.isActive = val;
}

// a getter for all of the users logged into the room.
std::vector<std::string> Room::getAllUsers() const // getting all of the users using iterator.
{
    std::vector<std::string> usersStrVec;
    for (const auto& user : _users)
    {
        usersStrVec.push_back(user.getUser());
    }
    return usersStrVec;
}

std::vector<LoggedUser> Room::getUsersVec() const
{
    return _users;
}

// A bunch of getters.
unsigned int Room::getId() const
{
    return _metadata.id;
}

unsigned int Room::getMaxPlayers() const
{
    return _metadata.maxPlayers;
}

unsigned int Room::getNumOfQuestions() const
{
    return _metadata.numOfQuestionsInGame;
}

unsigned int Room::getTimePerQuestion() const
{
    return _metadata.timePerQuestion;
}

unsigned int Room::isActive() const
{
    return _metadata.isActive;
}

std::string Room::getName() const
{
    return _metadata.name;
}

RoomData Room::getMetaData() const
{
    return _metadata;
}

void Room::setId(const unsigned int id)
{
    _metadata.id = id;
}
