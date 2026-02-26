#pragma once
#include <iostream>
#include "IRequestHandler.h"
#include "CloseRoomResponse.h"
#include "StartGameResponse.h"
#include "Room.h"

class RoshBeroshHandler : public IRequestHandler
{
private:
	LoggedUser _user;
	RoomManager& _roomManager;
	RequestHandlerFactory& _handlerFactory;
	static constexpr unsigned int ROSH_ROOM_FULL = 2;
	RequestResult closeRoom(const RequestInfo& reqInfo);
public:
	RoshBeroshHandler(const LoggedUser& user, RoomManager& manager, RequestHandlerFactory& factory);
	virtual bool isRequestRelevant(const RequestInfo& reqInfo) override;
	virtual RequestResult handleRequest(const RequestInfo& reqInfo) override;

	RequestResult error(const RequestInfo& reqInfo, const std::exception& e);
	RequestResult getRoomState(const RequestInfo& reqInfo);
};

