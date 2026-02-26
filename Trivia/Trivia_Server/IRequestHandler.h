#pragma once
#include "JsonRequestPacketDeserializer.h"
#include "JsonResponsePacketSerializer.h"
#include "RequestInfo.h"
#include "RequestHandlerFactory.h"
#include "json.hpp"

struct RequestResult;
// an abstract class, due to the fact that most of the times it would be dinamicly allocated, then i am using std::enable_shared_from_this<T>.
class IRequestHandler : public std::enable_shared_from_this<IRequestHandler> {
private:
	std::string _userName;
public:
	virtual bool isRequestRelevant(const RequestInfo& reqInfo) = 0;
	virtual RequestResult handleRequest(const RequestInfo& reqInfo) = 0;
	std::string getUser() const;
	void setUser(std::string&& userName);
	void setUser(const std::string& userName);
};


struct RequestResult {
	std::string response;
	std::shared_ptr<IRequestHandler> newHandler;
};