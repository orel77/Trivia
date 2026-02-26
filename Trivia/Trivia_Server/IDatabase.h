#pragma once
#include <iostream>
#include <string>
#include "UserStatistic.h"
#include "GameData.h"
#include <vector>
#include "Question.h"
class IDatabase {
public:
	//version 1
	virtual bool doesUserExist(const std::string& user_name) = 0;
	virtual bool doesUserExist(const unsigned int user_id) = 0;
	virtual bool doesPasswordMatch(const std::string& user_name, const std::string& password) = 0;
	virtual void addNewUser(const std::string& user_name, const std::string& password, const std::string& email) = 0;
	//version 2
	virtual unsigned int getUser(const std::string& user_name) = 0;
	virtual std::string getUser(const unsigned int user_id) = 0;

	virtual std::vector<UserStatistic> getTopScores(unsigned int amount) = 0; //amount = 0 gives full game history.

	virtual double getPlayerAverageAnswerTime(const std::string& user_name) = 0;
	virtual int getNumOfCorrectAnswers(const std::string& user_name) = 0;
	virtual int getNumOfTotalAnswers(const std::string& user_name) = 0;
	virtual int getNumOfPlayersGames(const std::string& user_name) = 0;
	virtual double getPlayerScore(const std::string& user_name) = 0;

	// version 4
	virtual std::vector<Question> getQuestions(unsigned int limit, std::string&& user_name) = 0;
	virtual void addQuestions(const Question& question, const std::string&& user_name) = 0;
	virtual void submitGameData(const GameData& data, const unsigned int game_id, const std::string& user_name) = 0;
};