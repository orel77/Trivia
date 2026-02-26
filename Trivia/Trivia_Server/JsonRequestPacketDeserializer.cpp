#include "JsonRequestPacketDeserializer.h"

/*
This function creates a login request object using a given buffer in a json format.
The buffer itself contains a user name and a password.
*/
std::shared_ptr<LoginRequest> JsonRequestPacketDeserializer::deserializeLoginRequest(const std::string& buffer)
{
    nlohmann::json jsonLogReq = nlohmann::json::parse(buffer);

    std::shared_ptr<LoginRequest> logRequest(new LoginRequest);
    logRequest->username = jsonLogReq["username"];
    logRequest->password = jsonLogReq["password"];

    return logRequest;
}

/*
This function creates a signup request object using a given buffer in a json format.
The buffer itself contains a user name , a password and an email.
*/
std::shared_ptr<SignupRequest> JsonRequestPacketDeserializer::deserializeSignupRequest(const std::string& buffer)
{
    nlohmann::json jsonSuReq = nlohmann::json::parse(buffer);

    std::shared_ptr<SignupRequest> suRequest(new SignupRequest);
    suRequest->username = jsonSuReq.at("username").get<std::string>();
    suRequest->password = jsonSuReq.at("password").get<std::string>();
    suRequest->email = jsonSuReq.at("email").get<std::string>();

    return suRequest;
}

/*
This function creates a GetPlayersInRoom request object using a given buffer in a json format.
The buffer itself contains the room's id that the player want to get the players of.
*/
std::shared_ptr<GetPlayersInRoomRequest> JsonRequestPacketDeserializer::deserializeGetPlayersRequest(const std::string& buffer)
{
    nlohmann::json jsonGPRReq = nlohmann::json::parse(buffer);

    std::shared_ptr<GetPlayersInRoomRequest> getPRequest(new GetPlayersInRoomRequest);
    getPRequest->roomId = jsonGPRReq.at("roomId").get<unsigned int> ();

    return getPRequest;
}

/*
This function creates a JoinRoom request object using a given buffer in a json format.
The buffer itself contains the room's id that the player want to join.
*/
std::shared_ptr<JoinRoomRequest> JsonRequestPacketDeserializer::deserializeJoinRoomRequest(const std::string& buffer)
{
    nlohmann::json jsonJRReq = nlohmann::json::parse(buffer);
    std::shared_ptr<JoinRoomRequest> joinRRequest(new JoinRoomRequest);
    joinRRequest->roomId = jsonJRReq.at("roomId").get<unsigned int>();

    return joinRRequest;
}

/*
This function takes a bugger and cuts him open from a json format to get the player's answer id and put it in a submitAnswerRequest struct, which it also returns.
*/

std::shared_ptr<SubmitAnswerRequest> JsonRequestPacketDeserializer::deserializeSubmitAnswerRequest(const std::string& buffer)
{
    nlohmann::json jsonJRReq = nlohmann::json::parse(buffer);
    std::shared_ptr<SubmitAnswerRequest>  submitRequest(new SubmitAnswerRequest);
    submitRequest->answerId = jsonJRReq.at("answerId").get<unsigned int>();

    return submitRequest;
}


/*
This function creates a CreateRoom request object using a given buffer in a json format.
The buffer itself contains the user name of the player, the max users , the question count and the answer timeout.
*/
std::shared_ptr<CreateRoomRequest> JsonRequestPacketDeserializer::deserializeCreateRoomRequest(const std::string& buffer)
{
    nlohmann::json jsonCRReq = nlohmann::json::parse(buffer);

    std::shared_ptr<CreateRoomRequest>  createRRequest(new CreateRoomRequest);
    createRRequest->roomName = jsonCRReq.at("roomName").get<std::string>();
    createRRequest->maxUsers = jsonCRReq.at("maxUsers").get<unsigned int>();
    createRRequest->questionCount = jsonCRReq.at("questionCount").get<unsigned int>();
    createRRequest->answerTimeout = jsonCRReq.at("answerTimeout").get<unsigned int>();

    return createRRequest;
}


std::shared_ptr<Question> JsonRequestPacketDeserializer::deserializeAddQuestionRequest(const std::string& buffer)
{
    nlohmann::json jsonCRReq = nlohmann::json::parse(buffer);
    //Question(const std::string & question, const std::vector<std::string>&possibleAnswers, const unsigned int rightAnswer);

    std::shared_ptr<Question> addedQuestion(new Question(
        jsonCRReq.at("Question").get<std::string>(),
        { jsonCRReq.at("Op1").get<std::string>(),  jsonCRReq.at("Op2").get<std::string>(),  jsonCRReq.at("Op3").get<std::string>(),  jsonCRReq.at("Op4").get<std::string>() },
        jsonCRReq.at("correctAnsert").get<unsigned int>()));
    return addedQuestion;

}
