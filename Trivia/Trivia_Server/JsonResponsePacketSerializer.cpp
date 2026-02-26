#include "JsonResponsePacketSerializer.h"

// Serializes a generic error response
std::string JsonResponsePacketSerializer::serializeResponse(const std::shared_ptr<CryptoAlgorithm>& crypto)
{
    unsigned int code = ERROR_MSG; // Set response code 
    nlohmann::json jsonResponse;
    jsonResponse["message"] = "ERROR"; // Add error message to JSON

    return buildBuffer(crypto, jsonResponse, code); // Build and return the response buffer
}

// Serializes a specific error response with a detailed error message
std::string JsonResponsePacketSerializer::serializeResponse(const std::shared_ptr<CryptoAlgorithm>& crypto, const ErrorResponse& res)
{
    unsigned int code = ERROR_MSG;
    nlohmann::json jsonResponse;
    jsonResponse["message"] = "ERROR : " + res.error;

    return buildBuffer(crypto, jsonResponse, code);
}

// Serializes a login response
std::string JsonResponsePacketSerializer::serializeResponse(const std::shared_ptr<CryptoAlgorithm>& crypto, const LoginResponse& res)
{
    unsigned int code = LOGIN_RES; // Set response code for login
    nlohmann::json jsonResponse;
    jsonResponse["status"] = std::to_string(res.status);

    return buildBuffer(crypto, jsonResponse, code); // Build and return the response buffer
}

// Serializes a signup response
std::string JsonResponsePacketSerializer::serializeResponse(const std::shared_ptr<CryptoAlgorithm>& crypto, const SignupResponse& res)
{
    unsigned int code = SIGNUP_RES;
    nlohmann::json jsonResponse;
    jsonResponse["status"] = std::to_string(res.status);

    return buildBuffer(crypto, jsonResponse, code); // Build and return the response buffer
}

// Serializes a logout response
std::string JsonResponsePacketSerializer::serializeResponse(const std::shared_ptr<CryptoAlgorithm>& crypto, const LogoutResponse& res)
{
    unsigned int code = LOGOUT_RES;
    nlohmann::json jsonResponse;
    jsonResponse["status"] = std::to_string(res.status);

    return buildBuffer(crypto, jsonResponse, code);
}

// Serializes a response for getting available rooms
std::string JsonResponsePacketSerializer::serializeResponse(const std::shared_ptr<CryptoAlgorithm>& crypto, const GetRoomsResponse& res)
{
    unsigned int code = GET_ROOMS_RES; // Set response code for getting rooms
    nlohmann::json roomsJson = nlohmann::json::array(); // Create a JSON array for rooms
    std::for_each(res.rooms.begin(), res.rooms.end(), [&roomsJson](const RoomData& room) {
        nlohmann::json roomJson; // Create a JSON object for each room
        std::string roomName(room.name);
        std::replace(roomName.begin(), roomName.end(), '_', ' '); // Replace underscores with spaces in room name
        roomJson["name"] = roomName;
        roomJson["id"] = room.id;
        roomJson["maxPlayers"] = room.maxPlayers;
        roomJson["numOfQuestionsInGame"] = room.numOfQuestionsInGame;
        roomJson["timePerQuestion"] = room.timePerQuestion;
        roomJson["isActive"] = room.isActive;

        roomsJson.push_back(roomJson); // Add room JSON object to array
        });
    nlohmann::json jsonResponse; // Create a JSON object
    jsonResponse["rooms"] = roomsJson; // Add rooms array to JSON response
    return buildBuffer(crypto, jsonResponse, code); // Build and return the response buffer
}

// Serializes a response for starting a game
std::string JsonResponsePacketSerializer::serializeResponse(const std::shared_ptr<CryptoAlgorithm>& crypto, const StartGameResponse& res)
{
    unsigned int code = START_ROOM_RES;
    nlohmann::json jsonResponse;
    jsonResponse["status"] = std::to_string(res.status);

    return buildBuffer(crypto, jsonResponse, code);
}

// Serializes a response for closing a room
std::string JsonResponsePacketSerializer::serializeResponse(const std::shared_ptr<CryptoAlgorithm>& crypto, const CloseRoomResponse& res)
{
    unsigned int code = CLOSE_ROOM_RES;
    nlohmann::json jsonResponse;
    jsonResponse["status"] = std::to_string(res.status);

    return buildBuffer(crypto, jsonResponse, code);
}

std::string buildVectorString(const std::vector<std::string>& players) // don't want to copy and paste code, so a helper function : )
{
    std::string playersString;
    std::for_each(players.begin(), players.end(), [&playersString](const std::string& player) {playersString += player + ','; });
    if (!players.empty()) {
        playersString.pop_back(); // Remove the trailing comma.
    }
    return playersString;
}
// Serializes a response for getting players in a room
std::string JsonResponsePacketSerializer::serializeResponse(const std::shared_ptr<CryptoAlgorithm>& crypto, const GetPlayersInRoomResponse& res)
{
    unsigned int code = GET_ROOM_PLAYERS_RES;
    nlohmann::json jsonResponse;
    jsonResponse["PlayersInRoom"] = buildVectorString(res.players);

    return buildBuffer(crypto, jsonResponse, code);
}

// Serializes a response for getting the state of a room
std::string JsonResponsePacketSerializer::serializeResponse(const std::shared_ptr<CryptoAlgorithm>& crypto, const GetRoomStateResponse& res)
{
    unsigned int code = GET_ROOM_STATE_RES;

    nlohmann::json jsonResponse;
    jsonResponse["status"] = std::to_string(res.status);
    jsonResponse["hasGameBegun"] = std::to_string(res.hasGameBegun);
    jsonResponse["players"] = buildVectorString(res.players);
    jsonResponse["questionCount"] = std::to_string(res.questionCount);
    jsonResponse["answerTimeout"] = std::to_string(res.answerTimeout);

    return buildBuffer(crypto, jsonResponse, code);
}

// Serializes a response for leaving a room
std::string JsonResponsePacketSerializer::serializeResponse(const std::shared_ptr<CryptoAlgorithm>& crypto, const LeaveRoomResponse& res)
{
    unsigned int code = LEAVE_ROOM_RES;
    nlohmann::json jsonResponse;
    jsonResponse["status"] = std::to_string(res.status);

    return buildBuffer(crypto, jsonResponse, code);
}

// Serializes a response for joining a room
std::string JsonResponsePacketSerializer::serializeResponse(const std::shared_ptr<CryptoAlgorithm>& crypto, const JoinRoomResponse& res)
{
    unsigned int code = JOIN_ROOM_RES;
    nlohmann::json jsonResponse;
    jsonResponse["status"] = std::to_string(res.status);

    return buildBuffer(crypto, jsonResponse, code);
}

// Serializes a response for creating a room
std::string JsonResponsePacketSerializer::serializeResponse(const std::shared_ptr<CryptoAlgorithm>& crypto, const CreateRoomResponse& res)
{
    unsigned int code = CREATE_ROOM_RES;
    nlohmann::json jsonResponse;
    jsonResponse["status"] = std::to_string(res.status);

    return buildBuffer(crypto, jsonResponse, code);
}

// Serializes a response for getting high scores
std::string JsonResponsePacketSerializer::serializeResponse(const std::shared_ptr<CryptoAlgorithm>& crypto, const getHighScoreResponse& res)
{
    unsigned int code = GET_HIGH_SCORE_RES;
    nlohmann::json jsonResponse; // Create a JSON object
    nlohmann::json highScoresJson = nlohmann::json::array(); // Create a JSON array for high scores

    std::for_each(res.statistics.begin(), res.statistics.end(), [&highScoresJson](const std::string& statStr) {highScoresJson.push_back(nlohmann::json::parse(statStr)); });

    jsonResponse["HighScores"] = highScoresJson;
    return buildBuffer(crypto, jsonResponse, code);
}

// Serializes a response for getting personal stats
std::string JsonResponsePacketSerializer::serializeResponse(const std::shared_ptr<CryptoAlgorithm>& crypto, const getPersonalStatsResponse& res)
{
    unsigned int code = GET_PERSONAL_STATS_RES;
    nlohmann::json jsonResponse;

    // Add personal statistics to JSON response
    jsonResponse["AverageAnswerTime"] = res.statistics[0];
    jsonResponse["NumberOfCorrectAnswers"] = res.statistics[1];
    jsonResponse["NumberOfTotalAnswers"] = res.statistics[2];
    jsonResponse["NumberOfPlayersGames"] = res.statistics[3];

    return buildBuffer(crypto, jsonResponse, code);
}

// Serializes a response for getting a question.
std::string JsonResponsePacketSerializer::serializeResponse(const std::shared_ptr<CryptoAlgorithm>& crypto, const GetQuestionResponse& res)
{
    unsigned int code = GET_QUESTION_RES;
    nlohmann::json jsonResponse;
    nlohmann::json answersJson; // needed cuz i want it to be orgenized in a json format that is easy to unparse .
    jsonResponse["status"] = std::to_string(res.status);
    jsonResponse["question"] = res.question;

    for (int i = 1; i <= NUM_OF_ANSWERS; i++) // for each answer basicly.
    {
        answersJson[std::to_string(i)] = res.answers.at(i); // setting the actual answer inside of the answers json.
    }
    jsonResponse["answers"] = answersJson; // putting the json inside of the other json :).
    return buildBuffer(crypto, jsonResponse, code);
}

// Serializes a response for a submit answer reqest.
std::string JsonResponsePacketSerializer::serializeResponse(const std::shared_ptr<CryptoAlgorithm>& crypto, const SubmitAnswerResponse& res)
{
    unsigned int code = SUBMIT_ANSWER_RES;
    nlohmann::json jsonResponse;

    jsonResponse["status"] = std::to_string(res.status);
    return buildBuffer(crypto, jsonResponse, code);
}

std::string JsonResponsePacketSerializer::serializeResponse(const std::shared_ptr<CryptoAlgorithm>& crypto, const GetGameResultsResponse& res)
{
    unsigned int code = GET_GAME_RESULTS_RES;
    nlohmann::json jsonResponse;
    nlohmann::json resultsJson = nlohmann::json::array(); // Create a JSON array for the results

    jsonResponse["status"] = std::to_string(res.status);

    for (const auto& result : res.results)
    {
        nlohmann::json resultJson; // creating a nwe json for the actual data
        resultJson["averageAnswerTime"] = result.averageAnswerTime;
        resultJson["correctAnswerCount"] = result.correctAnswerCount;
        resultJson["username"] = result.username;
        resultJson["wrongAnswerCount"] = result.wrongAnswerCount;
        resultJson["finalScore"] = result.finalScore;
        resultsJson.push_back(resultJson); // putting the result's json in the results json array
    }
    jsonResponse["playerResults"] = resultsJson; // putting the json array as PlayerResults in the final response json(so jsons inside a json that is inside of a json...
    return buildBuffer(crypto, jsonResponse, code);

}

std::string JsonResponsePacketSerializer::serializeResponse(const std::shared_ptr<CryptoAlgorithm>& crypto, const LeaveGameResponse& res)
{
    unsigned int code = LEAVE_GAME_RES;
    nlohmann::json jsonResponse;

    jsonResponse["status"] = std::to_string(res.status);
    return buildBuffer(crypto, jsonResponse, code);

}

std::string JsonResponsePacketSerializer::serializeResponse(const std::shared_ptr<CryptoAlgorithm>& crypto, const JoinRoshResponse& res)
{
    unsigned int code = JOIN_ROSH_BEROSH_RES;
    nlohmann::json jsonResponse;

    jsonResponse["status"] = std::to_string(res.status);
    jsonResponse["hasGameBegun"] = std::to_string(res.hasGameBegun);
    jsonResponse["players"] = buildVectorString(res.players);
    jsonResponse["questionCount"] = std::to_string(res.questionCount);
    jsonResponse["answerTimeout"] = std::to_string(res.answerTimeout);
    return buildBuffer(crypto, jsonResponse, code);
}


std::string JsonResponsePacketSerializer::serializeResponse(const std::shared_ptr<CryptoAlgorithm>& crypto, const AddQuestionResponse& res)
{
    unsigned int code = ADD_QUESTION_RES;
    nlohmann::json jsonResponse;

    jsonResponse["status"] = std::to_string(res.status);
    return buildBuffer(crypto, jsonResponse, code); // maybe possible to do std::move(crypto)
}

// Serializes a response for getting a question.
std::string JsonResponsePacketSerializer::buildBuffer(const std::shared_ptr<CryptoAlgorithm>& crypto, nlohmann::json jsonResponse, unsigned int code)
{
    std::string jsonData(jsonResponse.dump());
    //std::cout << "The messege without encryption : " << jsonData << std::endl;
    //jsonData = crypto->encrypt(jsonData);
    unsigned int length = jsonData.size();

    std::string buffer(LEN_CODE_SIZE + length, '\0');
    buffer[0] = static_cast<unsigned char>(code);

    buffer[1] = (length >> 24) & 0xFF; // doing an operation to get only the wanted data inside the bit.
    buffer[2] = (length >> 16) & 0xFF; // FF is 000... and then 11111111 which is one byte.
    buffer[3] = (length >> 8) & 0xFF; // >> is just a bitwise to get the wanted byte.
    buffer[4] = length & 0xFF; // doing this and will result only the wanted 8 bits.

    std::copy(jsonData.begin(), jsonData.end(), buffer.begin() + LEN_CODE_SIZE);

    return buffer;
}
