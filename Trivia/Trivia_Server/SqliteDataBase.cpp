#include "SqliteDataBase.h"

/*
The function goes through all of the users loaded using the user name
it returns if the user exist or not
*/
bool SqliteDataBase::doesUserExist(const std::string& user_name)
{
    return  std::find_if(_users.begin(), _users.end(), [&user_name](const User& user) {return user.getUser() == user_name; }) != _users.end();
}

/*
The function goes through all of the users loaded using the user id
it returns if the user exist or not
*/
bool SqliteDataBase::doesUserExist(const unsigned int user_id)
{
    return std::find_if(_users.begin(), _users.end(), [&user_id](const User& user) {return user.getId() == user_id; }) != _users.end();
}


/*
The function goes through all of the users loaded using the user name
it returns if the password is the same as the one given
*/
bool SqliteDataBase::doesPasswordMatch(const std::string& user_name, const std::string& password)
{
    auto user = std::find_if(_users.begin(), _users.end(), [&user_name](const User& user) {return user.getUser() == user_name; });
    if (user != _users.end())
    {
        return password == user->getPassword();
    }
    return false;
}


/*
This functions created a new user with the needed given data.
*/
void SqliteDataBase::addNewUser(const std::string& user_name, const std::string& password, const std::string& email)
{
    std::string sqlStatement = "INSERT INTO users (user_name, password, email) VALUES (\"" +
        user_name + "\", \"" +
        password + "\", \"" +
        email + "\");"; // sql query
    char* errMessage = nullptr;

    int res = sqlite3_exec(_dbPointer, sqlStatement.c_str(), nullptr, nullptr, &errMessage); // sending the sql query
    if (res != SQLITE_OK) { // checking if the response is ok
        std::cout << errMessage << std::endl;
    }
    else {
        std::string selectIdStatement = "SELECT id FROM users WHERE user_name = \"" + user_name + "\";"; // the id in the sql table is setted automaticly, so getting the id using this query.
        int userId = -1; // Default value in case no user is found

        // sending the sql query :
        res = sqlite3_exec(_dbPointer, selectIdStatement.c_str(), [](void* data, int argc, char** argv, char** azColName) -> int {
            int* userIdPtr = static_cast<int*>(data);
            if (argc == 1) {
                *userIdPtr = std::atoi(argv[0]);
            }
            return 0;
            }, &userId, &errMessage);

        if (res != SQLITE_OK) { // checking if the response is ok
            std::cout << errMessage << std::endl;
        }
        else {
            if (userId != -1) { // if the user id was found
                User newUser(userId, user_name, password); // creating the user on the server side.
                _users.push_back(newUser);

                std::string statisticsStatement = "INSERT INTO statistics (game_id, user_id, average_time, correct_count, total_count, final_score) VALUES (0, " // inserting default values to the sql database
                    + std::to_string(userId) + ", 0.0, 0, 0, 0);";

                res = sqlite3_exec(_dbPointer, statisticsStatement.c_str(), nullptr, nullptr, &errMessage); // sending the sql query 
                if (res != SQLITE_OK) { // checking if the response is ok
                    std::cout << errMessage << std::endl;
                }
                else {
                    std::cout << "Statistics created for the new user!" << std::endl;
                }
            }
            else {
                std::cout << "Error: User ID not found." << std::endl;
            }
        }
    }
}

void SqliteDataBase::submitGameData(const GameData& data, const unsigned int game_id, const std::string& user_name)
{
    unsigned int userid(getUser(user_name));
    std::string sqlStatement = "INSERT INTO statistics (game_id, user_id, average_time, correct_count, total_count, final_score) VALUES (\"" +
        std::to_string(game_id) + "\", \"" +
        std::to_string(userid) + "\", \"" +
        std::to_string(data.averageAnswerTime) + "\", \"" +
        std::to_string(data.correctAnswerCount) + "\", \"" +
        std::to_string(data.correctAnswerCount + data.wrongAnswerCount) + "\", \"" +
        std::to_string(data.finalScore) + "\");";
    char* errMessage = nullptr;
    int res = sqlite3_exec(_dbPointer, sqlStatement.c_str(), nullptr, nullptr, &errMessage);  // sending the query.
    if (res != SQLITE_OK) {  // checking if the response is ok.
        std::cout << errMessage << std::endl;
        throw std::runtime_error("Error getting information from table : statistics");
    }
}

void SqliteDataBase::addQuestions(const Question& question, const std::string&& user_name)
{
    unsigned int userid(getUser(user_name));
    std::string sqlStatement = "INSERT INTO questions (question, option1 ,option2 ,option3 ,option4 ,answer ,ownerId) VALUES (\"" +
        question.getQuestion() + "\", \"" +
        question.getPossibleAnswers()[0] + "\", \"" +
        question.getPossibleAnswers()[1] + "\", \"" +
        question.getPossibleAnswers()[2] + "\", \"" +
        question.getPossibleAnswers()[3] + "\", \"" +
        std::to_string(question.getCorrectAnswerId()) + "\", \"" +
        std::to_string(userid) + "\");";
    char* errMessage = nullptr;
    int res = sqlite3_exec(_dbPointer, sqlStatement.c_str(), nullptr, nullptr, &errMessage);  // sending the query.
    if (res != SQLITE_OK) {  // checking if the response is ok.
        std::cout << errMessage << std::endl;
        throw std::runtime_error("Error getting information from table : statistics");
    }
}


// a constructor for the sql database
SqliteDataBase::SqliteDataBase()
{

    std::string dbFileName = DATABASE_PATH;

    bool dbExists = false;
    std::ifstream file(dbFileName);
    dbExists = file.good(); // checking if the file does exist.


    int res = sqlite3_open(dbFileName.c_str(), &_dbPointer); // sending the sql query 
    if (res != SQLITE_OK) // checking if the response is ok
    {
        _dbPointer = nullptr;
        std::cout << "Failed to open DB" << std::endl;
        return;
        //throw std::runtime_error("Error opening the dataBase !!!"); // possible to throw instead.
    }

    // If the database doesn't exist, create it
    if (!dbExists && !createTables()) { // possible to do due to the order of operations.
        throw std::runtime_error("Error opening the dataBase !!!");
    }

    std::string sqlStatement = "select * from users"; // sql query to get all of the users.
    char* errMessage = nullptr;

    res = sqlite3_exec(_dbPointer, sqlStatement.c_str(), usersBuilder, &_users, &errMessage); // sending the sql query and calling a callback function for the users vector. 
    if (res != SQLITE_OK) { // checking if the response is ok.
        std::cout << errMessage << std::endl;
    }

}

/*
This is a callback function to build the users vector while sending an sql query.
*/
int SqliteDataBase::usersBuilder(void* data, int argc, char** argv, char** azColName)
{
    if (argc == 7) { // 4 petameters to pass to the user.
        std::vector<User>* users = static_cast<std::vector<User>*>(data);
        int userId = std::atoi(argv[0]);
        std::string user_name = argv[1];
        std::string password = argv[2];
        users->emplace_back(userId, user_name, password);
    }
    return 0;
}

/*
Getting a user's id using an sql query by his name.
*/
unsigned int SqliteDataBase::getUser(const std::string& user_name)
{
    if (!doesUserExist(user_name)) // checking if the user even exists.
    {
        throw std::runtime_error("No such user !");
    }
    std::string sqlStatement("SELECT id FROM users WHERE user_name LIKE \"" + user_name + "\" LIMIT 1;"); // the sql query to send.
    char* errMsg = nullptr;
    unsigned int id;
    int res = sqlite3_exec(_dbPointer, sqlStatement.c_str(), getInt, &id, &errMsg); // sending the sql query.
    if (res != SQLITE_OK) { // checking if the response is ok.
        std::cout << errMsg << std::endl;
        throw std::runtime_error("Error getting information from table : users");
    }

    return id;
}

/*
Getting a user's id using an sql query by his id.
*/
std::string SqliteDataBase::getUser(const unsigned int user_id)
{
    if (!doesUserExist(user_id)) // checking if the user even exists.
    {
        throw std::runtime_error("No such user !");
    }

    std::string sqlStatement("SELECT user_name FROM users WHERE id = " + std::to_string(user_id) + " LIMIT 1;"); // the sql query to send.
    char* errMsg(nullptr);
    std::string user_name;
    bool found(false);

    int res = sqlite3_exec(_dbPointer, sqlStatement.c_str(), getStr, &user_name, &errMsg); // sending the sql query.
    if (res != SQLITE_OK) { // checking if the response is ok.
        std::cout << errMsg << std::endl;
        throw std::runtime_error("Error getting information from table : users");
    }

    return user_name;
}

/*
Getting the top scores by an amount given.
*/
std::vector<UserStatistic> SqliteDataBase::getTopScores(unsigned int amount)
{
    std::vector<UserStatistic> users;
    char* errMessage = nullptr;

    try
    {
        std::string sqlStatement("SELECT s.* FROM statistics s JOIN (SELECT user_id, MAX(final_score) as max_score FROM statistics GROUP BY user_id) subquery ON s.user_id = subquery.user_id AND s.final_score = subquery.max_score ORDER BY s.final_score DESC LIMIT " + std::to_string(amount) + ";");
        int res = sqlite3_exec(_dbPointer, sqlStatement.c_str(), statisticsBuilder, &users, &errMessage);

        if (res != SQLITE_OK) { // checking if the response is ok .
            std::cerr << "SQL error: " << errMessage << std::endl;
            sqlite3_free(errMessage);
            throw std::runtime_error("Error getting information from table : statistics");
        }

        if (users.empty()) { // checking if there are users at all.
            std::cout << "No users found." << std::endl;
        }
        else {
            std::for_each(users.begin(), users.end(), [this](UserStatistic& user) {user.setUserName(getUser(user.getUserId())); });
        }

        return users;
    }
    catch (const std::exception& e) // catching any error.
    {
        std::cerr << "Exception caught: " << e.what() << std::endl;
        throw;
    }
}

/*
This is a callback function to build the UserStatistics vector while sending an sql query.
*/
int SqliteDataBase::statisticsBuilder(void* data, int argc, char** argv, char** azColName)
{
    if (argc == 6) {
        auto* users = static_cast<std::vector<UserStatistic>*>(data);

        unsigned int gameId = std::atoi(argv[0]);
        unsigned int userId = std::atoi(argv[1]);
        double averageTime = std::atof(argv[2]);
        int correctCount = std::atoi(argv[3]);
        int totalCount = std::atoi(argv[4]);
        unsigned short finalScore = static_cast<unsigned short>(std::atoi(argv[5]));

        users->emplace_back(gameId, userId, averageTime, correctCount, totalCount, finalScore, "");
    }
    return 0;
}

int SqliteDataBase::questionsBuilder(void* data, int argc, char** argv, char** azColName)
{
    if (argc == 8)
    {
        auto* questions = static_cast<std::vector<Question>*>(data);
        std::string question = argv[1];
        std::vector<std::string> options = { argv[2], argv[3], argv[4], argv[5] };
        unsigned int answer = std::atoi(argv[6]);
        questions->emplace_back(question, options, answer);
    }
    return 0;
}

int SqliteDataBase::getInt(void* data, int argc, char** argv, char** azColName)
{
    int* num = static_cast<int*>(data);
    if (argc == 1) {
        *num = std::atoi(argv[0]);
    }
    return 0;
}

int SqliteDataBase::getDouble(void* data, int argc, char** argv, char** azColName)
{
    double* num = static_cast<double*>(data);
    if (argc == 1) {
        *num = std::stod(argv[0]);
    }
    return 0;
}

int SqliteDataBase::getStr(void* data, int argc, char** argv, char** azColName)
{
    if (argc == 1) {
        std::string* userNamePtr = static_cast<std::string*>(data);
        *userNamePtr = argv[0];
    }
    return 0;
}

/*
a function that returns the average time for a user using a formula by his name.
*/
double SqliteDataBase::getPlayerAverageAnswerTime(const std::string& user_name)
{
    double totalTime = 0;
    int questionsCount = 0;
    char* errMessage = nullptr;
    try
    {
        unsigned int userId(getUser(user_name));
        // the current formula : count( average_time * total_count ) / count(total_count)
        std::string sqlStatement("select sum(average_time * total_count) from statistics where user_id like " + std::to_string(userId) + ";");

        int res = sqlite3_exec(_dbPointer, sqlStatement.c_str(), getDouble, &totalTime, &errMessage); // sending the query.
        if (res != SQLITE_OK) {  // checking if the response is ok.
            std::cout << errMessage << std::endl;
            throw std::runtime_error("Error getting information from table : statistics");
        }

        sqlStatement = "select sum(total_count) from statistics where user_id like " + std::to_string(userId) + ";";

        res = sqlite3_exec(_dbPointer, sqlStatement.c_str(), getInt, &questionsCount, &errMessage); // sending the query.
        if (res != SQLITE_OK) {  // checking if the response is ok.
            std::cout << errMessage << std::endl;
            throw std::runtime_error("Error getting information from table : statistics");
        }
    }
    catch (const std::exception& e) // catching any error.
    {
        throw (e);
    }
    if (questionsCount == 0)
    {
        return 0;
    }
    return totalTime / questionsCount;
}

/*
Function to get the amount of correct answers of a user.
*/
int SqliteDataBase::getNumOfCorrectAnswers(const std::string& user_name)
{
    int result = 0;
    char* errMessage = nullptr;
    try
    {
        unsigned int userId(getUser(user_name)); // getting the user's id by his name
        std::string sqlStatement("select sum(correct_count) as numOfAnswers " // the sql query.
            "from statistics "
            "where user_id like " + std::to_string(userId) + ";");
        int res = sqlite3_exec(_dbPointer, sqlStatement.c_str(), getInt, &result, &errMessage);  // sending the query.
        if (res != SQLITE_OK) {  // checking if the response is ok.
            std::cout << errMessage << std::endl;
            throw std::runtime_error("Error getting information from table : statistics");
        }
    }
    catch (const std::exception& e) // catching any error.
    {
        throw (e);
    }
    return result;
}

/*
Function to get the amount of answers of a user.
*/
int SqliteDataBase::getNumOfTotalAnswers(const std::string& user_name)
{
    int result = 0;
    char* errMessage = nullptr;
    try
    {
        unsigned int userId(getUser(user_name)); // getting the user's id by his name
        std::string sqlStatement("select sum(total_count) as numOfAnswers " // the sql query.
            "from statistics "
            "where user_id like " + std::to_string(userId) + ";");
        int res = sqlite3_exec(_dbPointer, sqlStatement.c_str(), getInt, &result, &errMessage);  // sending the query.
        if (res != SQLITE_OK) {  // checking if the response is ok.
            std::cout << errMessage << std::endl;
            throw std::runtime_error("Error getting information from table : statistics");
        }
    }
    catch (const std::exception& e) // catching any error.
    {
        throw (e);
    }
    return result;
}

/*
Function to get the number of games that a user have played.
*/
int SqliteDataBase::getNumOfPlayersGames(const std::string& user_name)
{
    int result = 0;
    char* errMessage = nullptr;
    try
    {
        unsigned int userId(getUser(user_name)); // getting the user's id by his name
        std::string sqlStatement("select count(user_id) as numGames from statistics where user_id like " + std::to_string(userId) + ";"); // group by user wont do shit.

        int res = sqlite3_exec(_dbPointer, sqlStatement.c_str(), getInt, &result, &errMessage);  // sending the query.
        if (res != SQLITE_OK) {  // checking if the response is ok.
            std::cout << errMessage << std::endl;
            throw std::runtime_error("Error getting information from table : statistics");
        }
    }
    catch (const std::exception& e) // catching any error.
    {
        throw (e);
    }
    return result;
}


double SqliteDataBase::getPlayerScore(const std::string& user_name)
{
    double result = 0;
    char* errMessage = nullptr;
    try
    {
        unsigned int userId(getUser(user_name)); // getting the user's id by his name
        std::string sqlStatement("select final_score from statistics where user_id like " + std::to_string(userId) + ";");

        int res = sqlite3_exec(_dbPointer, sqlStatement.c_str(), getDouble, &result, &errMessage);  // sending the query.
        if (res != SQLITE_OK) {  // checking if the response is ok.
            std::cout << errMessage << std::endl;
            throw std::runtime_error("Error getting information from table : statistics");
        }
    }
    catch (const std::exception& e) // catching any error.
    {
        throw (e);
    }
    return result;
}

std::vector<Question> SqliteDataBase::getQuestions(const unsigned int limit, std::string&& user_name)
{
    std::vector<Question> questions;
    char* errMessage = nullptr;
    unsigned int userId = 0;
    try
    {
        userId = getUser(user_name); // getting the user's id by his name
    }
    catch (const std::exception& e)
    {
        userId = -1;
    }
    std::string sqlStatement = "SELECT * FROM Questions WHERE ownerId LIKE '" + std::to_string(userId) + "' OR ownerId = -1 ORDER BY ownerId DESC LIMIT " + std::to_string(limit) + ";";
    int res = sqlite3_exec(_dbPointer, sqlStatement.c_str(), questionsBuilder, &questions, &errMessage);  // sending the query.
    if (res != SQLITE_OK) { // checking if the response is ok.
        std::cout << errMessage << std::endl;
        throw std::runtime_error("Error getting information from table : statistics");
    }
    return questions;
}

/*
A functions that create all of the needed tables instead of putting it all on the constructor.
*/
bool SqliteDataBase::createTables() const
{
    std::string createTableQuery("CREATE TABLE IF NOT EXISTS users (" // an sql query to create the users table just in case it isn't already at the sql database.
        "id INTEGER PRIMARY KEY,"
        "user_name TEXT UNIQUE,"
        "password TEXT NOT NULL,"
        "email TEXT NOT NULL"
        ");");
    char* errMsg = nullptr;
    int res = sqlite3_exec(_dbPointer, createTableQuery.c_str(), nullptr, nullptr, &errMsg);  // sending the query.
    if (res != SQLITE_OK) {  // checking if the response is ok.
        std::cout << "Error creating table: " << errMsg << std::endl;
        sqlite3_free(errMsg);
        return false;
    }

    createTableQuery = "CREATE TABLE IF NOT EXISTS Questions (" // an sql query to create the questions table just in case it isn't already at the sql database.
        "id INTEGER PRIMARY KEY,"
        "question TEXT NOT NULL,"
        "option1 TEXT NOT NULL,"
        "option2 TEXT NOT NULL,"
        "option3 TEXT NOT NULL,"
        "option4 TEXT NOT NULL,"
        "answer INTEGER NOT NULL"
        ");";
    errMsg = nullptr;
    res = sqlite3_exec(_dbPointer, createTableQuery.c_str(), nullptr, nullptr, &errMsg);  // sending the query.
    if (res != SQLITE_OK) {  // checking if the response is ok.
        std::cout << "Error creating table: " << errMsg << std::endl;
        sqlite3_free(errMsg);
        return false;
    }

    createTableQuery = "CREATE TABLE IF NOT EXISTS statistics (" // an sql query to create the statistics table just in case it isn't already at the sql database.
        "game_id INTEGER NOT NULL,"
        "user_id INTEGER NOT NULL,"
        "average_time DOUBLE NOT NULL,"
        "correct_count INTEGER NOT NULL,"
        "total_count INTEGER NOT NULL,"
        "final_score INTEGER NOT NULL"
        ");";
    res = sqlite3_exec(_dbPointer, createTableQuery.c_str(), nullptr, nullptr, &errMsg);  // sending the query.
    if (res != SQLITE_OK) {  // checking if the response is ok.
        std::cout << "Error creating table: " << errMsg << std::endl;
        sqlite3_free(errMsg);
        return false;
    }
    return true; // returning true to send that everything went alright .
}

