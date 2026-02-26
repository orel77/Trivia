#pragma once
#include <iostream>
#include <chrono>
#include <vector>
#include <map>
#include "Question.h"
#include "LoggedUser.h"
#include "Room.h"
#include "gamedata.h"
#include "RequestId.h"
#include "IDatabase.h"
#include "GetQuestionResponse.h"
#include "GetGameResultsResponse.h"
#include "PlayerResults.h"
class Game
{
private:
	static constexpr unsigned int UPRISING_RESULT_CONST = 1000;
	std::vector<Question> _questions;
	std::map<LoggedUser, GameData> _players;
	//std::mutex _playersLock;
	unsigned int _gameId;
	unsigned int _timePerQuestion;
public:
	Game(const Room& room, std::vector<Question>&& questions, const unsigned int timePerQuestion);
	Game() = default;
	void submitGameStatsToDB(std::shared_ptr<IDatabase>&& dataBase, const LoggedUser& user);
	GetQuestionResponse getQuestionForUser(const LoggedUser& user);
	GetGameResultsResponse getResults();
	void submitAnswer(const LoggedUser& user, const unsigned int answerId);
	unsigned int getId() const;
	bool operator==(const unsigned int id) const;
};

