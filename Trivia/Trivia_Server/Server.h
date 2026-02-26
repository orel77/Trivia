#pragma once

#pragma comment (lib, "ws2_32.lib")

#include <iostream>
#include <string>
#include <thread>
#include "Communicator.h"
#include "IDatabase.h"
#include "SqliteDataBase.h"
#include "RequestHandlerFactory.h"

class Server {
private:
	Communicator _communicator;
	std::shared_ptr <IDatabase> _database;
	std::shared_ptr <CryptoAlgorithm> _crypto;
	RequestHandlerFactory _handlerFactory;

public:
	Server();
};