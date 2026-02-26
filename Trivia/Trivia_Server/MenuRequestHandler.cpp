#include "MenuRequestHandler.h"
#include "LoginRequestHandler.h"
#include "RoomMemberRequestHandler.h"
#include "RoomAdminRequestHandler.h"
#include "GameRequestHandler.h"
#include "RoshBeroshHandler.h"
//A basic constructor .
MenuRequestHandler::MenuRequestHandler(RequestHandlerFactory& handlerFactory, const LoggedUser& user)
    : _user(user), _handlerFactory(handlerFactory) {
}

/*
A function that is checking if the request is even relevant to the handler based in the code.
*/
bool MenuRequestHandler::isRequestRelevant(const RequestInfo& reqInfo)
{
    return reqInfo.id == GET_ROOMS_REQ
        || reqInfo.id == GET_ROOM_PLAYERS_REQ
        || reqInfo.id == GET_PERSONAL_STATS_REQ
        || reqInfo.id == GET_HIGH_SCORE_REQ
        || reqInfo.id == JOIN_ROOM_REQ
        || reqInfo.id == CREATE_ROOM_REQ
        || reqInfo.id == SIGNOUT_REQ
        || reqInfo.id == ADD_QUESTION_REQ
        || reqInfo.id == JOIN_ROSH_BEROSH_REQ;
}

/*
The function handle the request depending on the reqInfo code.
*/
RequestResult MenuRequestHandler::handleRequest(const RequestInfo& reqInfo)
{
    RequestResult rqResult;
    try
    {
        if (reqInfo.id == GET_ROOMS_REQ) { // case get rooms.
            rqResult = getRooms(reqInfo);
        }
        else if (reqInfo.id == GET_ROOM_PLAYERS_REQ) { // case get room's players.
            rqResult = getPlayersInRoom(reqInfo);
        }
        else if (reqInfo.id == GET_PERSONAL_STATS_REQ) { // case get personal stats.
            rqResult = getPersonalStats(reqInfo);
        }
        else if (reqInfo.id == GET_HIGH_SCORE_REQ) { // case get top scores.
            rqResult = getHighScore(reqInfo);
        }
        else if (reqInfo.id == JOIN_ROOM_REQ) { // case join room.
            rqResult = joinRoom(reqInfo);
        }
        else if (reqInfo.id == CREATE_ROOM_REQ) { // case create room.
            rqResult = createRoom(reqInfo);
        }
        else if (reqInfo.id == JOIN_ROSH_BEROSH_REQ) {
          rqResult = joinRosh(reqInfo);
        }
        else if (reqInfo.id == ADD_QUESTION_REQ) {
            rqResult = addQuestion(reqInfo);
        }
        else { // only case left : sign out : ( .
            rqResult = signout(reqInfo);
        }
    }
    catch (const std::exception& e) // case error 0()0.
    {
        rqResult = error(reqInfo, e);
    }
    return rqResult;
}

/*
A function to sign out a user from the system.
*/
RequestResult MenuRequestHandler::signout(const RequestInfo& reqInfo)
{
    RequestResult rqResult;
    LogoutResponse res;
    _handlerFactory.getLoginManager().logout(_user.getUser()); // signing the user out of the manager.
    res.status = STATUS_OK;
    rqResult.response = JsonResponsePacketSerializer::serializeResponse(_handlerFactory.getCrypto(), res);
    rqResult.newHandler = _handlerFactory.createLoginRequestHandler(); // the new handler will be a login one.
    return rqResult;
}

/*
A fuction that get all of the rooms.
*/
RequestResult MenuRequestHandler::getRooms(const RequestInfo& reqInfo)
{
    RequestResult rqResult;

    GetRoomsResponse res;
    res.rooms = _handlerFactory.getRoomManager().getRooms(); // getting the rooms.
    res.status = STATUS_OK;
    rqResult.response = JsonResponsePacketSerializer::serializeResponse(_handlerFactory.getCrypto(), res);
    rqResult.newHandler = shared_from_this(); // keeping the current handler.
    return rqResult;
}

/*
A function that gets the list of players in a room.
*/
RequestResult MenuRequestHandler::getPlayersInRoom(const RequestInfo& reqInfo)
{
    RequestResult rqResult;
    std::string data = reqInfo.message;
    std::shared_ptr<GetPlayersInRoomRequest> playersInRoomRequest = JsonRequestPacketDeserializer::deserializeGetPlayersRequest(data);
    GetPlayersInRoomResponse res;
    Room room = _handlerFactory.getRoomManager().getRoom(playersInRoomRequest->roomId); //getting the wanted room.
    res.players = room.getAllUsers();
    rqResult.response = JsonResponsePacketSerializer::serializeResponse(_handlerFactory.getCrypto(), res);
    rqResult.newHandler = shared_from_this(); // keeping the handler.
    return rqResult;
}

/*
A function that gets all of the personal stats of a user.
*/
RequestResult MenuRequestHandler::getPersonalStats(const RequestInfo& reqInfo)
{
    RequestResult rqResult;
    getPersonalStatsResponse res;
    res.statistics = _handlerFactory.getStatisticsManager().getUserStatistics(_user.getUser()); // getting the user's stats.
    res.status = STATUS_OK;
    rqResult.response = JsonResponsePacketSerializer::serializeResponse(_handlerFactory.getCrypto(), res);
    rqResult.newHandler = shared_from_this(); // keeping the current handler.
    return rqResult;
}

/*
A function that gets a high score of a user.
*/
RequestResult MenuRequestHandler::getHighScore(const RequestInfo& reqInfo)
{
    RequestResult rqResult;
    getHighScoreResponse res;
    res.status = STATUS_OK;
    res.statistics = _handlerFactory.getStatisticsManager().getHighScore(_user.getUser()); // getting the stats of the user.
    rqResult.response = JsonResponsePacketSerializer::serializeResponse(_handlerFactory.getCrypto(), res);
    rqResult.newHandler = shared_from_this(); // keeping the current handler.
    return rqResult;
}

/*
A function that joins a player to a wanted room.
*/
RequestResult MenuRequestHandler::joinRoom(const RequestInfo& reqInfo)
{
    RequestResult rqResult;
    std::string data = reqInfo.message;
    std::shared_ptr<JoinRoomRequest> joinRoomRequest = JsonRequestPacketDeserializer::deserializeJoinRoomRequest(data);
    if (_handlerFactory.getRoomManager().getRoom(joinRoomRequest->roomId).getAllUsers().size() >= _handlerFactory.getRoomManager().getRoom(joinRoomRequest->roomId).getMaxPlayers()) // checking if the room is full.
    {
        throw(std::runtime_error("Room is full !")); // if it is, an error would be passed to the user.
    }
    _handlerFactory.getRoomManager().getRoom(joinRoomRequest->roomId).addUser(_user); // actually adding the user to the room.

    JoinRoomResponse res;
    res.status = STATUS_OK;
    rqResult.response = JsonResponsePacketSerializer::serializeResponse(_handlerFactory.getCrypto(), res);
    rqResult.newHandler = _handlerFactory.createRoomMemberRequestHandler(_user, _handlerFactory.getRoomManager().getRoom(joinRoomRequest->roomId)); // The new handler is of a member, he did not create the room after all.
    return rqResult;
}

/*
This function creates a room based on given parameters.
*/
RequestResult MenuRequestHandler::createRoom(const RequestInfo& reqInfo)
{
    RequestResult rqResult;
    std::string data = reqInfo.message;
    std::shared_ptr<CreateRoomRequest> createRoomRequest = JsonRequestPacketDeserializer::deserializeCreateRoomRequest(data);

    RoomData rd;
    rd.id = _handlerFactory.getRoomManager().getNextIDRoom(); // getting the next available room's id.
    // setting the rest of the parameters.
    rd.name = createRoomRequest->roomName;
    std::replace(rd.name.begin(), rd.name.end(), ' ', '_');
    rd.isActive = STATE_WAITING;
    rd.maxPlayers = createRoomRequest->maxUsers;
    rd.numOfQuestionsInGame = createRoomRequest->questionCount;
    rd.timePerQuestion = createRoomRequest->answerTimeout;
    _handlerFactory.getRoomManager().createRoom(_user, rd); // creating the room.

    CreateRoomResponse res;
    res.status = STATUS_OK;
    rqResult.response = JsonResponsePacketSerializer::serializeResponse(_handlerFactory.getCrypto(), res);
    rqResult.newHandler = _handlerFactory.createRoomAdminRequestHandler(_user, _handlerFactory.getRoomManager().getRoom(rd.id)); // creating a new handler as an admin, he created the room thus he is the admin.
    return rqResult;
}

RequestResult MenuRequestHandler::joinRosh(const RequestInfo& reqInfo)
{
    RequestResult rqResult;
    Room& roshRoom = _handlerFactory.getRoomManager().getRoshRoom();
    roshRoom.addUser(_user);
    if (_handlerFactory.getRoomManager().getRoshRoom().getAllUsers().size() == ROSH_ROOM_FULL) // immidiatly pass him to the game, no need to actually wait. act like an admin.
    {
        _handlerFactory.getGameManager().createGame(roshRoom, "");
        rqResult.newHandler = _handlerFactory.createGameRequestHandler(roshRoom.getId(), _user);

        roshRoom.setIsActive(STATE_MID_GAME); // starting the game.
    }
    else // pass him to waiting basicly
    {
        rqResult.newHandler = _handlerFactory.createRoshBeroshHandler(_user);
    }
    JoinRoshResponse res;
    res.answerTimeout = roshRoom.getTimePerQuestion();
    res.hasGameBegun = roshRoom.isActive();
    res.players = roshRoom.getAllUsers();
    res.questionCount = roshRoom.getNumOfQuestions();
    res.status = roshRoom.isActive();
    rqResult.response = JsonResponsePacketSerializer::serializeResponse(_handlerFactory.getCrypto(), res);
    return rqResult;
}

RequestResult MenuRequestHandler::addQuestion(const RequestInfo& reqInfo)
{
    RequestResult rqResult;
    AddQuestionResponse res;
    std::string data(reqInfo.message);
    std::shared_ptr<Question> question(JsonRequestPacketDeserializer::deserializeAddQuestionRequest(data));
    _handlerFactory.getDataBase()->addQuestions(*question, _user.getUser());
    res.status = STATUS_OK;
    rqResult.response = JsonResponsePacketSerializer::serializeResponse(_handlerFactory.getCrypto(), res);
    rqResult.newHandler = shared_from_this(); // keeping the current handler.
    return rqResult;
}

/*
Errors occur sometimes, so a function to handle one.
*/
RequestResult MenuRequestHandler::error(const RequestInfo& reqInfo, const std::exception& e)
{
    ErrorResponse res;
    RequestResult rqResult;
    res.error = e.what();
    res.status = ERROR_MSG;
    rqResult.response = JsonResponsePacketSerializer::serializeResponse(_handlerFactory.getCrypto(), res);
    rqResult.newHandler = _handlerFactory.createLoginRequestHandler(); // in case of an error : the new handler would be a login handler.
    return rqResult;
}