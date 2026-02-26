#pragma once
#include "IDatabase.h"
#include "User.h"
#include "Question.h"
#include "sqlite3.h"
#include "UserStatistic.h"
#include "PlayerResults.h"

#include <fstream>
#include <iostream>
#include <vector>
#include <algorithm>

static constexpr char DATABASE_PATH[] = "TriviaDB.sqlite";
class SqliteDataBase :public IDatabase
{
public:
	//checks :
	virtual bool doesUserExist(const std::string& user_name) override;
	virtual bool doesUserExist(const unsigned int user_id) override;
	virtual bool doesPasswordMatch(const std::string& user_name, const std::string& password) override;
	virtual unsigned int getUser(const std::string& user_name) override;
	virtual std::string getUser(const unsigned int user_id) override;

	virtual std::vector<UserStatistic> getTopScores(unsigned int amount) override; // 0 in amount gives all of the games.
	virtual double getPlayerAverageAnswerTime(const std::string& user_name) override;
	virtual int getNumOfCorrectAnswers(const std::string& user_name) override;
	virtual int getNumOfTotalAnswers(const std::string& user_name) override;
	virtual int getNumOfPlayersGames(const std::string& user_name) override;
	virtual double getPlayerScore(const std::string& user_name) override;

	virtual std::vector<Question> getQuestions(const unsigned int limit, std::string&& user_name) override;
	//table altering :
	virtual void addNewUser(const std::string& user_name, const std::string& password, const std::string& email) override;
	virtual void submitGameData(const GameData& data, const unsigned int game_id, const std::string& user_name) override;
	virtual void addQuestions(const Question& question, const std::string&& user_name) override;

	//technical :
	SqliteDataBase();
	~SqliteDataBase() = default;
private:
	std::vector <User> _users;
	//callback functions .
	static int usersBuilder(void* data, int argc, char** argv, char** azColName);
	static int statisticsBuilder(void* data, int argc, char** argv, char** azColName);
	static int questionsBuilder(void* data, int argc, char** argv, char** azColName);
	static int getInt(void* data, int argc, char** argv, char** azColName);
	static int getDouble(void* data, int argc, char** argv, char** azColName);
	static int getStr(void* data, int argc, char** argv, char** azColName);

	static constexpr int UPRISING_RESULT_CONST = 1000;
	bool createTables() const;
	sqlite3* _dbPointer;
};