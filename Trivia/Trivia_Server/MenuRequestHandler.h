#pragma once
#include "IRequestHandler.h"
#include "RequestHandlerFactory.h" 
#include "LoggedUser.h"        
#include "AddQuestionResponse.h"
#include "algorithm"

class RequestHandlerFactory; // Forward declaration

class MenuRequestHandler : public IRequestHandler {
private:
	LoggedUser _user;
	RequestHandlerFactory& _handlerFactory;
	static constexpr unsigned int ROSH_ROOM_FULL = 2;
public:
	MenuRequestHandler(RequestHandlerFactory& handlerFactory, const LoggedUser& user);
	virtual bool isRequestRelevant(const RequestInfo& reqInfo) override; // no need for it not to be static.
	virtual RequestResult handleRequest(const RequestInfo& reqInfo) override;

	RequestResult signout(const RequestInfo& reqInfo);
	RequestResult getRooms(const RequestInfo& reqInfo);
	RequestResult getPlayersInRoom(const RequestInfo& reqInfo);
	RequestResult getPersonalStats(const RequestInfo& reqInfo);
	RequestResult getHighScore(const RequestInfo& reqInfo);
	RequestResult joinRoom(const RequestInfo& reqInfo);
	RequestResult createRoom(const RequestInfo& reqInfo);
	RequestResult joinRosh(const RequestInfo& reqInfo);
	RequestResult addQuestion(const RequestInfo& reqInfo);
	RequestResult error(const RequestInfo& reqInfo, const std::exception& e);
};
