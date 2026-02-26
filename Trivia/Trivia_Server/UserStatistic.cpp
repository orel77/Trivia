#include "UserStatistic.h"


bool UserStatistic::operator==(const UserStatistic& other) const
{
	return _finalScore == other.getFinalScore();
}

bool UserStatistic::operator<(const UserStatistic& other) const // for algorithemitic reasons .
{
	return _finalScore < other.getFinalScore();
}

// a constructor for the user statistic.
UserStatistic::UserStatistic(const unsigned int gameId, const unsigned int userId, const double averageTime, const unsigned char correctCount, const unsigned char totalCount, const unsigned short finalScore, const std::string& user_name) :
	_gameId(gameId),
	_userId(userId),
	_averageTime(averageTime),
	_correctCount(correctCount),
	_totalCount(totalCount),
	_finalScore(finalScore),
	_user_name(user_name)
{}

// A bunch of getters.
unsigned int UserStatistic::getGameId() const
{
	return _gameId;
}

unsigned int UserStatistic::getUserId() const
{
	return _userId;
}

double UserStatistic::getAverageTime() const
{
	return _averageTime;
}

unsigned char UserStatistic::getCorrectCount() const
{
	return _correctCount;
}

unsigned char UserStatistic::getTotalCount() const
{
	return _totalCount;
}

unsigned short UserStatistic::getFinalScore() const
{
	return _finalScore;
}

std::string UserStatistic::getUserName() const
{
	return _user_name;
}

// a setter for the user name.
void UserStatistic::setUserName(const std::string& userName)
{
	_user_name = userName;
}

