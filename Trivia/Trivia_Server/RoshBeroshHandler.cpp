#include "RoshBeroshHandler.h"
#include "LoginRequestHandler.h"
#include "MenuRequestHandler.h"
#include "GameRequestHandler.h"

RequestResult RoshBeroshHandler::closeRoom(const RequestInfo& reqInfo)
{
    _roomManager.getRoshRoom().removeUser(_user);
    RequestResult rqResult;
    CloseRoomResponse res;
    res.status = STATUS_OK;
    rqResult.response = JsonResponsePacketSerializer::serializeResponse(_handlerFactory.getCrypto(), res);
    rqResult.newHandler = _handlerFactory.createMenuRequestHandler(_user); // in this case, the new handler will redirect the player to the menu.
    return rqResult;
}

RoshBeroshHandler::RoshBeroshHandler(const LoggedUser& user, RoomManager& manager, RequestHandlerFactory& factory)
	: _user(user), _handlerFactory(factory), _roomManager(manager){}


bool RoshBeroshHandler::isRequestRelevant(const RequestInfo& reqInfo)
{
	return reqInfo.id == GET_ROOM_STATE_REQ || reqInfo.id == CLOSE_ROOM_REQ;
}

RequestResult RoshBeroshHandler::handleRequest(const RequestInfo& reqInfo)
{
    RequestResult rqResult;
	try
	{
		if (reqInfo.id == GET_ROOM_STATE_REQ) // case get room state :
		{
			rqResult = getRoomState(reqInfo);
		}
		else if (reqInfo.id == CLOSE_ROOM_REQ) // case leave room :
		{
			rqResult =  closeRoom(reqInfo);
		}
	}
	catch (const std::exception& e) // case error :
	{
		rqResult = error(reqInfo, e);
	}
	return rqResult;

}

RequestResult RoshBeroshHandler::error(const RequestInfo& reqInfo, const std::exception& e)
{
    ErrorResponse res;
    RequestResult rqResult;
    res.error = e.what();
    res.status = ERROR_MSG;
    rqResult.response = JsonResponsePacketSerializer::serializeResponse(_handlerFactory.getCrypto(), res);
    rqResult.newHandler = _handlerFactory.createLoginRequestHandler(); // the new handler will be a login one.
    return rqResult;
}

RequestResult RoshBeroshHandler::getRoomState(const RequestInfo& reqInfo) // acting like a memeber.
{
	RequestResult rqResult;
	Room roshRoom = _roomManager.getRoshRoom();
	if (roshRoom.isActive() == STATE_MID_GAME)
	{
		rqResult.newHandler = _handlerFactory.createGameRequestHandler(roshRoom.getId(), _user);
		_handlerFactory.getRoomManager().pushRosh();
	}
	else
	{
		rqResult.newHandler = shared_from_this();
	}

	GetRoomStateResponse res; // setting all of the needed information.
	res.answerTimeout = roshRoom.getTimePerQuestion();
	res.hasGameBegun = roshRoom.isActive();
	res.players = roshRoom.getAllUsers();
	res.questionCount = roshRoom.getNumOfQuestions();
	res.status = roshRoom.isActive();

	rqResult.response = JsonResponsePacketSerializer::serializeResponse(_handlerFactory.getCrypto(), res);
	if (res.status == STATE_MID_GAME)
	{
		std::cout << "created roshBetosh handler good !" << std::endl;
	}
	return rqResult;
}
