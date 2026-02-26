#include "RoomMemberRequestHandler.h"
#include "MenuRequestHandler.h"
#include "LoginRequestHandler.h"
#include "GameRequestHandler.h"
//A basic constructor .
RoomMemberRequestHandler::RoomMemberRequestHandler(Room& room, const LoggedUser& user, RoomManager& manager, RequestHandlerFactory& factory)
	: _user(user), _handlerFactory(factory), _roomManager(manager), _room(room), _hasUserStarted(false) {
}

/*
A function that is checking if the request is even relevant to the handler based in the code.
*/
bool RoomMemberRequestHandler::isRequestRelevant(const RequestInfo& reqInfo)
{
	return reqInfo.id == GET_ROOM_STATE_REQ || reqInfo.id == LEAVE_ROOM_REQ;
}

/*
This function will handle the request besed on the info given ( well the code ) .
*/
RequestResult RoomMemberRequestHandler::handleRequest(const RequestInfo& reqInfo)
{
	RequestResult rqResult;
	_room = _handlerFactory.getRoomManager().getRoom(_room.getId());  // Ensure room state is up-to-date
	try
	{
		if (reqInfo.id == GET_ROOM_STATE_REQ) // case get room state :
		{
			rqResult = getRoomState(reqInfo);
		}
		else if (reqInfo.id == LEAVE_ROOM_REQ) // case leave room :
		{
			rqResult = leaveRoom(reqInfo);
		}
	}
	catch (const std::exception& e) // case error :
	{
		rqResult = error(reqInfo, e);
	}
	return rqResult;
}

/*
A function that disconnects a certain user from a room.
*/
RequestResult RoomMemberRequestHandler::leaveRoom(const RequestInfo& reqInfo)
{
	RequestResult rqResult;
	LeaveRoomResponse res;
	res.status = 1;

	_room.removeUser(_user.getUser()); // removing the user.
	_roomManager.updateRoom(_room);  // Update the room state in RoomManager.
	if (_room.getAllUsers().size() == NULL) // in case of a room left empty :
	{
		_roomManager.deleteRoom(_room.getId()); // getting rid of it.
	}

	rqResult.response = JsonResponsePacketSerializer::serializeResponse(_handlerFactory.getCrypto(), res);
	rqResult.newHandler = _handlerFactory.createMenuRequestHandler(_user); // the new handler will be a menu one.
	return rqResult;
}

/*
A function that gets the room state, that includes all of the data about the room.
*/
RequestResult RoomMemberRequestHandler::getRoomState(const RequestInfo& reqInfo)
{
	RequestResult rqResult;
	_room = _handlerFactory.getRoomManager().getRoom(_room.getId()); // ensuring the room is up to date.

	GetRoomStateResponse res; // setting all of the needed information.
	res.answerTimeout = _room.getTimePerQuestion();
	res.hasGameBegun = _room.isActive();
	res.players = _room.getAllUsers();
	res.questionCount = _room.getNumOfQuestions();
	res.status = _room.isActive();

	rqResult.response = JsonResponsePacketSerializer::serializeResponse(_handlerFactory.getCrypto(), res);
	rqResult.newHandler = shared_from_this();

	if (!_hasUserStarted && _room.isActive() == STATE_MID_GAME) // if state game is mid game and the user have not started yet :
	{
		rqResult.newHandler = _handlerFactory.createGameRequestHandler(_room.getId(), _user);
		_hasUserStarted = true;
	}
	else if (_room.isActive() == STATE_FINISHED) // if the game have ended :
	{
		rqResult.newHandler = _handlerFactory.createMenuRequestHandler(_user);

		_room.removeUser(_user.getUser());
		_roomManager.updateRoom(_room);  // Update the room state in RoomManager
		if (_room.getAllUsers().size() == NULL) // in case of a room left empty :
		{
			_roomManager.deleteRoom(_room.getId()); // deleting it.
		}
	}
	else
	{
		rqResult.newHandler = shared_from_this(); // keeping the current handle.
	}
	return rqResult;
}

/*
Just in case of an error...
*/
RequestResult RoomMemberRequestHandler::error(const RequestInfo& reqInfo, const std::exception& e)
{
	ErrorResponse res;
	RequestResult rqResult;
	res.error = e.what();
	res.status = ERROR_MSG;
	rqResult.response = JsonResponsePacketSerializer::serializeResponse(_handlerFactory.getCrypto(), res);
	rqResult.newHandler = _handlerFactory.createLoginRequestHandler();
	return rqResult;
}
