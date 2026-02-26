#pragma once

#include <iostream>
#include <vector>
#include <algorithm>
#include "RoomData.h"
#include "LoggedUser.h"
#include "RequestId.h"


class Room
{
private:
	RoomData _metadata;
	std::vector <LoggedUser> _users;
public:
	Room(const RoomData& metaData);
	Room() = default;
	~Room();
	void addUser(const LoggedUser& userToAdd);
	void removeUser(const LoggedUser& userToRemove);
	void removeUser(const std::string& userToRemove);
	void setIsActive(const int val);
	std::vector<std::string> getAllUsers() const;
	std::vector <LoggedUser> getUsersVec() const;
	unsigned int getId() const;
	unsigned int getMaxPlayers() const;
	unsigned int getNumOfQuestions() const;
	unsigned int getTimePerQuestion() const;
	unsigned int isActive() const;

	std::string getName() const;
	RoomData getMetaData() const;

	void setId(const unsigned int id);

};