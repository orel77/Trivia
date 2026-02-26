#pragma once
#include <iostream>
#include <vector>

#include "IDatabase.h"
#include "Game.h"
#include "Room.h"
class GameManager
{
private:
	std::shared_ptr <IDatabase> _database;
	std::vector<Game> _games;
public:
	GameManager(const std::shared_ptr <IDatabase>& db);
	void createGame(const Room& room, std::string&& user_name);
	void deleteGame(const unsigned int gameId);
	//getters
	Game& getGame(const unsigned int gameId);
	std::shared_ptr <IDatabase> getDb() const;
};

