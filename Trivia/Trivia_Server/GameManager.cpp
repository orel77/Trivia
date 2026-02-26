#include "GameManager.h"

GameManager::GameManager(const std::shared_ptr <IDatabase>& db) : _database(db), _games({})
{
}

void GameManager::createGame(const Room& room, std::string&& user_name)
{
	Game game(room, _database->getQuestions(room.getNumOfQuestions(), std::move(user_name)), room.getTimePerQuestion());
	_games.push_back(game);
}


Game& GameManager::getGame(const unsigned int gameId)
{
	return *std::find_if(_games.begin(), _games.end(), [&gameId](const Game& game) {return game == gameId; });;
}

std::shared_ptr<IDatabase> GameManager::getDb() const
{
	return _database;
}


void GameManager::deleteGame(const unsigned int gameId)
{
	_games.erase(std::remove_if(_games.begin(), _games.end(), [&gameId, this](const Game& game) {
		if(game == gameId){
			return true;
		}
		return false;
		; }));
	
}
