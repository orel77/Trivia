#include "RoomAdminRequestHandler.h"
#include "StartGameResponse.h"
#include "MenuRequestHandler.h"
#include "LoginRequestHandler.h"
#include "GameRequestHandler.h"


//A basic constructor .
RoomAdminRequestHandler::RoomAdminRequestHandler(Room& room, const LoggedUser& user, RoomManager& manager, RequestHandlerFactory& factory)
    : _user(user), _handlerFactory(factory), _roomManager(manager), _room(room), _hasUserStarted(false) {
}

/*
This function will handle the request besed on the info given ( well the code ) .
*/
RequestResult RoomAdminRequestHandler::handleRequest(const RequestInfo& reqInfo)
{
    RequestResult rqResult;
    _room = _handlerFactory.getRoomManager().getRoom(_room.getId());  // Ensure room state is up-to-date.
    try
    {
        if (reqInfo.id == GET_ROOM_STATE_REQ) // case get room state.
        {
            rqResult = getRoomState(reqInfo);
        }
        else if (reqInfo.id == CLOSE_ROOM_REQ) // case close room req.
        {
            rqResult = closeRoom(reqInfo);
        }
        else if (reqInfo.id == START_ROOM_REQ) // case start room.
        {
            rqResult = startGame(reqInfo);
        }
    }
    catch (const std::exception& e)
    {
        rqResult = error(reqInfo, e); // case error.
    }
    return rqResult;
}

/*
A function that is checking if the request is even relevant to the handler based in the code.
*/
bool RoomAdminRequestHandler::isRequestRelevant(const RequestInfo& reqInfo) // made this static cuz there is no need for it not to be.
{
    return reqInfo.id == GET_ROOM_STATE_REQ || reqInfo.id == CLOSE_ROOM_REQ || reqInfo.id == START_ROOM_REQ;
}

/*
A function that starts the game based on the given information.
*/
RequestResult RoomAdminRequestHandler::startGame(const RequestInfo& reqInfo)
{
    RequestResult rqResult;
    StartGameResponse res;
    res.status = STATUS_OK;
    rqResult.response = JsonResponsePacketSerializer::serializeResponse(_handlerFactory.getCrypto(), res);
    _handlerFactory.getGameManager().createGame(_room, _user.getUser());
    rqResult.newHandler = _handlerFactory.createGameRequestHandler(_room.getId(), _user);

    _room = _handlerFactory.getRoomManager().getRoom(_room.getId());
    _room.setIsActive(STATE_MID_GAME); // starting the game.
    _roomManager.updateRoom(_room); // updating the room.
    _hasUserStarted = true;
    return rqResult;
}

/*
This function closes the room .
*/
RequestResult RoomAdminRequestHandler::closeRoom(const RequestInfo& reqInfo)
{
    _roomManager.updateRoom(_room);
    _room.setIsActive(STATE_FINISHED); // finishing the game.

    _room.removeUser(_user.getUser());
    _roomManager.updateRoom(_room);  // Update the room state in RoomManager
    if (_room.getAllUsers().size() == NULL) // in case of a room left empty :
    {
        _roomManager.deleteRoom(_room.getId()); // deleting it.
    }

    RequestResult rqResult;
    CloseRoomResponse res;
    res.status = STATUS_OK;
    rqResult.response = JsonResponsePacketSerializer::serializeResponse(_handlerFactory.getCrypto(), res);
    rqResult.newHandler = _handlerFactory.createMenuRequestHandler(_user); // in this case, the new handler will redirect the player to the menu.
    return rqResult;
}

/*
A function that gets the room state, that includes all of the data about the room.
*/
RequestResult RoomAdminRequestHandler::getRoomState(const RequestInfo& reqInfo)
{
    RequestResult rqResult;
    _room = _handlerFactory.getRoomManager().getRoom(_room.getId());

    GetRoomStateResponse res; // setting the data.
    res.answerTimeout = _room.getTimePerQuestion();
    res.hasGameBegun = _room.isActive();
    res.players = _room.getAllUsers();
    res.questionCount = _room.getNumOfQuestions();
    res.status = _roomManager.getRoomState(_room.getId());

    rqResult.response = JsonResponsePacketSerializer::serializeResponse(_handlerFactory.getCrypto(), res);
    rqResult.newHandler = shared_from_this();

    if (!_hasUserStarted && _room.isActive() == STATE_MID_GAME) // if state game is mid game and the user have not started yet :
    {
        rqResult.newHandler = shared_from_this(); // keeping the current handle.
        _hasUserStarted = true; // flag it as started.
    }
    else if (_room.isActive() == STATE_FINISHED) // if the game have ended :
    {
        rqResult.newHandler = _handlerFactory.createMenuRequestHandler(_user); // in this case, the new handler will redirect the player to the menu.
    }
    else
    {
        rqResult.newHandler = shared_from_this(); // any other case : the handle will stay as it is.
    }
    return rqResult;
}

/*
Just in case of an error...
*/
RequestResult RoomAdminRequestHandler::error(const RequestInfo& reqInfo, const std::exception& e)
{
    ErrorResponse res;
    RequestResult rqResult;
    res.error = e.what();
    res.status = ERROR_MSG;
    rqResult.response = JsonResponsePacketSerializer::serializeResponse(_handlerFactory.getCrypto(), res);
    rqResult.newHandler = _handlerFactory.createLoginRequestHandler(); // the new handler will be a login one.
    return rqResult;
}
