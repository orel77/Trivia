#pragma once
#include <iostream>
#include "Room.h"
#include "LoggedUser.h"
#include "RoomManager.h"
#include "RequestHandlerFactory.h"
#include "IRequestHandler.h"
#include "GetRoomStateResponse.h"

class RequestHandlerFactory; // Forward declaration

class RoomPlayerRequestHandler : public IRequestHandler
{
protected:
	Room& _room;
	LoggedUser _user;
	RoomManager& _roomManager;
	RequestHandlerFactory& _handlerFactory;
	bool _hasUserStarted;

protected: // just for seperation.
	RequestResult error(const RequestInfo& reqInfo, const std::exception& e);
	RequestResult getRoomState(const RequestInfo& reqInfo);
	void removeUser();

public:
	RoomPlayerRequestHandler(Room& room, const LoggedUser& user, RoomManager& manager, RequestHandlerFactory& factory);
	virtual RequestResult handleRequest(const RequestInfo& reqInfo) = 0;

};
