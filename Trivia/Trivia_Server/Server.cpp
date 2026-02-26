#include "Server.h"
#include "SqliteDataBase.h"
#include "OTPCryptoAlgorithm.h"
#include <iostream>
#include <thread>

Server::Server() // this constructor intilize the server's variable and runs the needed code. 
	: _database(std::make_shared<SqliteDataBase>()), _crypto(std::make_shared<OTPCryptoAlgorithm>()), _handlerFactory(_database, _crypto), _communicator(_handlerFactory) {
	{
		std::string command;
		std::thread communicator_t(&Communicator::startHandleRequests, &_communicator);
		communicator_t.detach();
		while (command != "EXIT" && command != "STOP") {
			std::cin >> command;
		}
		std::cout << "Exit command recieved, bye bye!" << std::endl;
	}
}



