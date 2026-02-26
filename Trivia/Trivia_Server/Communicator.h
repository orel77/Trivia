#pragma once 
#include <iostream>
#include <thread>
#include <mutex>
#include <map>
#include <memory>
#include <WinSock2.h>

#pragma comment(lib, "Ws2_32.lib")
#include "IRequestHandler.h"
#include "LoginRequestHandler.h"
#include "MenuRequestHandler.h"
#include "RoomAdminRequestHandler.h"
#include "RoomMemberRequestHandler.h"
#include "JsonRequestPacketDeserializer.h"
#include "JsonResponsePacketSerializer.h"
#include "RequestHandlerFactory.h"
#include "RequestInfo.h"
#include "IDatabase.h"
#include "CryptoAlgorithm.h"


class Communicator {
private:
	static constexpr int PORT = 8060;
	static constexpr int MAX_MESSAGE_SIZE = 1024;
private:
	SOCKET _serverSocket;
	std::map<SOCKET, std::shared_ptr<IRequestHandler>> _clients;
	std::mutex _clientsLock;
	RequestHandlerFactory& _handlerFactory;
private:
	void bindAndListen();
	void handleNewClient(const SOCKET& sock);
	void removeClient(const SOCKET& sock);
	static void sendData(const std::string& data, const SOCKET& sock);
public:
	Communicator(RequestHandlerFactory& factory);
	~Communicator();
	void setServerSocket(const SOCKET& socket);
	void setClients(const std::map<SOCKET, std::shared_ptr<IRequestHandler>>& clients);
	void startHandleRequests();
};
