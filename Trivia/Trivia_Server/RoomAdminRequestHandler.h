#pragma once
#include <iostream>
#include "IRequestHandler.h"
#include "CloseRoomResponse.h"
#include "StartGameResponse.h"
#include "Room.h"

class RequestHandlerFactory;

class RoomAdminRequestHandler : public IRequestHandler
{
private:
	Room _room;
	LoggedUser _user;
	RoomManager& _roomManager;
	RequestHandlerFactory& _handlerFactory;
	bool _hasUserStarted;

	RequestResult startGame(const RequestInfo& reqInfo); // only should be available from inside the class.
	RequestResult closeRoom(const RequestInfo& reqInfo);

public:
	RoomAdminRequestHandler(Room& room, const LoggedUser& user, RoomManager& manager, RequestHandlerFactory& factory);
	virtual RequestResult handleRequest(const RequestInfo& reqInfo) override;
	virtual bool isRequestRelevant(const RequestInfo& reqInfo) override; // no need for it not to be static.

	RequestResult error(const RequestInfo& reqInfo, const std::exception& e);
	RequestResult getRoomState(const RequestInfo& reqInfo);
};