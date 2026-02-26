#pragma once
#include "IRequestHandler.h"
#include "LeaveRoomResponse.h"

class RequestHandlerFactory;

class RoomMemberRequestHandler : public IRequestHandler
{
private:
	Room _room;
	LoggedUser _user;
	RoomManager& _roomManager;
	RequestHandlerFactory& _handlerFactory;
	bool _hasUserStarted;

	RequestResult leaveRoom(const RequestInfo& reqInfo);
public:
	RoomMemberRequestHandler(Room& room, const LoggedUser& user, RoomManager& manager, RequestHandlerFactory& factory);
	virtual bool isRequestRelevant(const RequestInfo& reqInfo) override;
	virtual RequestResult handleRequest(const RequestInfo& reqInfo) override;

	RequestResult error(const RequestInfo& reqInfo, const std::exception& e);
	RequestResult getRoomState(const RequestInfo& reqInfo);

};
