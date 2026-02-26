#pragma once
#include "IRequestHandler.h"
#include "RequestHandlerFactory.h" 
#include "LoginManager.h"         
#include "joinRoshResponse.h"

class RequestHandlerFactory; // Forward declaration

class LoginRequestHandler : public IRequestHandler {
private:
	LoginManager& _loginManager;
	RequestHandlerFactory& _handlerFactory;
public:
	LoginRequestHandler() = default;
	LoginRequestHandler(RequestHandlerFactory& handlerFactory, LoginManager& loginManager);

	virtual bool isRequestRelevant(const RequestInfo& reqInfo) override; // no need for it not to be static.
	virtual RequestResult handleRequest(const RequestInfo& reqInfo) override;

	RequestResult login(const RequestInfo& reqInfo);
	RequestResult signup(const RequestInfo& reqInfo);
	RequestResult error(const RequestInfo& reqInfo, const std::exception& e);
};