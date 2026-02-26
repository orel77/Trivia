#include "StatisticsManager.h"
#include "json.hpp"

// A basic constructor.
StatisticsManager::StatisticsManager(std::shared_ptr <IDatabase> db) : _database(db) {}

// A function that go through a user statistic vector, turn each stat into json, and then put it as a string on a string vector.
std::vector<std::string> StatisticsManager::strStatVector(const std::vector<UserStatistic>& statVector) const
{
    std::vector<std::string> strStatVec; // the ret vector.
    strStatVec.reserve(statVector.size()); // Won't lie, i chcked my lambda cuz i'm new to this with chat gpt to review it ( not write it ), and he suggested this, can get why.
    std::for_each(statVector.begin(), statVector.end(), [&strStatVec](const UserStatistic& stat) {
        nlohmann::json statJson = { // creating the json based on the data.
         {"user_name", stat.getUserName()},
         {"user_id", stat.getUserId()},
         {"game_id", stat.getGameId()},
         {"correct_answers", stat.getCorrectCount()},
         {"questions_count", stat.getTotalCount()},
         {"average_time_per_question", stat.getAverageTime()},
         {"final_score", stat.getFinalScore()}
        };

        strStatVec.push_back(statJson.dump()); // dump will turn it into a string, in a json format. });
        });
    return strStatVec;
}

/*
A function that gets the high score of a number of users and return it as a string vector.
*/
std::vector<std::string> StatisticsManager::getHighScore(const std::string& username) const
{
    std::vector<UserStatistic> users = _database->getTopScores(TOP_USERS_AMOUNT);
    return strStatVector(users);
}

/*
A function that takes a username and return his personal stats as a vector of strings.
*/
std::vector<std::string> StatisticsManager::getUserStatistics(const std::string& username) const // general stats of all of the games
{
    std::string AverageAnswerTime = std::to_string(_database->getPlayerAverageAnswerTime(username));
    std::string NumOfCorrectAnswers = std::to_string(_database->getNumOfCorrectAnswers(username));
    std::string NumOfTotalAnswers = std::to_string(_database->getNumOfTotalAnswers(username));
    std::string NumOfPlayersGames = std::to_string(_database->getNumOfPlayersGames(username));

    std::vector<std::string> stats;
    stats.push_back(AverageAnswerTime);
    stats.push_back(NumOfCorrectAnswers);
    stats.push_back(NumOfTotalAnswers);
    stats.push_back(NumOfPlayersGames);

    return (stats);
}