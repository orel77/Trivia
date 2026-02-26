#pragma once
#include "RequestHandlerFactory.h"
#include "LoggedUser.h"
#include "Game.h"
#include "GameManager.h"
#include "IRequestHandler.h"

class RequestHandlerFactory;

class GameRequestHandler : public IRequestHandler
{
private:
	unsigned int _gameId;
	LoggedUser _user;
	GameManager& _gameManager;
	RequestHandlerFactory& _handlerFactory;

private:
	RequestResult getQuestion(const RequestInfo& reqInfo);
	RequestResult submitAnswer(const RequestInfo& reqInfo);
	RequestResult getGameResults(const RequestInfo& reqInfo);
	RequestResult leaveGame(const RequestInfo& reqInfo);
	RequestResult error(const RequestInfo& reqInfo, const std::exception& e);
public:
	GameRequestHandler(const unsigned int gameId, const LoggedUser& user, GameManager& manager, RequestHandlerFactory& factory); 
	virtual RequestResult handleRequest(const RequestInfo& reqInfo) override;
	virtual bool isRequestRelevant(const RequestInfo& reqInfo) override; // no need for it not to be static.
};

