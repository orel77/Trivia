#pragma once
#include <iostream>
#include <vector>
#include <algorithm>

#include "IDatabase.h"
#include "UserStatistic.h"
#include "SqliteDataBase.h"

class StatisticsManager
{
private:
	static constexpr int TOP_USERS_AMOUNT = 3;
	std::shared_ptr <IDatabase> _database;
	std::vector<std::string> strStatVector(const std::vector<UserStatistic>& statVector) const;
public:
	StatisticsManager(std::shared_ptr <IDatabase> db);
	std::vector<std::string> getHighScore(const std::string& usernam) const;
	std::vector<std::string> getUserStatistics(const std::string& username) const;
};