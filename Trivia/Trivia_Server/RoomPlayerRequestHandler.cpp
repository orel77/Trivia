#include "RoomPlayerRequestHandler.h"
#include "MenuRequestHandler.h"

RoomPlayerRequestHandler::RoomPlayerRequestHandler(Room& room, const LoggedUser& user, RoomManager& manager, RequestHandlerFactory& factory)
	: _handlerFactory(factory) , _roomManager(manager), _room(room), _user(user), _hasUserStarted(false)
{
}

RequestResult RoomPlayerRequestHandler::error(const RequestInfo& reqInfo, const std::exception& e)
{
	ErrorResponse res;
	RequestResult rqResult;
	res.error = e.what();
	res.status = ERROR_MSG;
	rqResult.response = JsonResponsePacketSerializer::serializeResponse(res);
	rqResult.newHandler = std::make_shared<MenuRequestHandler>(this);;
	return rqResult;
}

RequestResult RoomPlayerRequestHandler::getRoomState(const RequestInfo& reqInfo)
{
	RequestResult rqResult;
	_room = _handlerFactory.getRoomManager().getRoom(_room.getId());
	char* data = reqInfo.message;
	if (&_room == nullptr ||_room.isActive() == 2)
	{
		LeaveRoomResponse res;
		res.status = 1;
		_room.removeUser(_user.getUser());
		rqResult.response = JsonResponsePacketSerializer::serializeResponse(res);
		rqResult.newHandler = _handlerFactory.createMenuRequestHandler(_user);
	}
	else if (!_hasUserStarted && _room.isActive() == 1)
	{
		StartGameResponse res;
		res.status = 1;
		rqResult.response = JsonResponsePacketSerializer::serializeResponse(res);
		rqResult.newHandler = std::make_shared<RoomPlayerRequestHandler>(this);;
		_hasUserStarted = true;
	}
	else
	{
		GetRoomStateResponse res;
		res.answerTimeout = _room.getTimePerQuestion();
		res.hasGameBegun = _room.isActive();
		res.players = _room.getAllUsers();
		res.questionCount = _room.getNumOfQuestions();
		res.status = _roomManager.getRoomState(_room.getId());

		rqResult.response = JsonResponsePacketSerializer::serializeResponse(res);
		rqResult.newHandler = std::make_shared<RoomPlayerRequestHandler>(this);;
	}
	return rqResult;
}

void RoomPlayerRequestHandler::removeUser()
{
	_room.removeUser(_user.getUser());
	if (_room.getAllUsers().size() == 0) // in case of a room left empty :
	{
		_roomManager.deleteRoom(_room.getId());
	}
}
