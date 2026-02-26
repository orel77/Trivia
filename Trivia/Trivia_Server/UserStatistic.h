#pragma once
#include <iostream>
class UserStatistic			 // a class pure for help, also this is a suggestion on how we can be more memory efficient.
{
private:
	unsigned int _gameId;		 // same for games.
	unsigned int _userId;		 // we dont know how many users there will be at the end.
	double _averageTime;			 // needs to be double, no need to go any further .
	unsigned char _correctCount;  // honestly i cant see it surpassing 255 per game...
	unsigned char _totalCount;	 // There wont be a game with 255 questions lets be real, max 50.
	unsigned short _finalScore;   // 1000 max per round, 50 rounds , it wont be more than 65,535 believe me. 
	std::string _user_name;

public:
	UserStatistic(const unsigned int gameId, const unsigned int userId, const double averageTime, const unsigned char correctCount, const unsigned char totalCount, const unsigned short finalScore, const std::string& user_name);

	//// needed for sort.
	bool operator==(const UserStatistic& other) const; 
	bool operator<(const UserStatistic& other) const;
	
	// getters
	unsigned int getGameId() const;
	unsigned int getUserId() const;
	double getAverageTime() const;
	unsigned char getCorrectCount() const;
	unsigned char getTotalCount() const;
	unsigned short getFinalScore() const;
	std::string getUserName() const;
	void setUserName(const std::string& userName);
};
