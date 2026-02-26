#pragma once
#include "LoginManager.h" 
#include "GameManager.h"
#include "StatisticsManager.h"
#include "RoomManager.h"
#include "LoggedUser.h"   
#include "Game.h"
#include "CryptoAlgorithm.h"

class LoginRequestHandler; // Forward declaration
class MenuRequestHandler;
class RoomAdminRequestHandler;
class RoomMemberRequestHandler;
class GameRequestHandler;
class RoshBeroshHandler;
class LoggedUser;

class RequestHandlerFactory {
private:
	LoginManager _loginManager;
	RoomManager _roomManager;
	StatisticsManager _statisticsManager;
	GameManager _gameManager;
	std::shared_ptr <IDatabase>_database;
	std::shared_ptr <CryptoAlgorithm> _crypto;

public:
	RequestHandlerFactory(const std::shared_ptr <IDatabase>& db, const std::shared_ptr <CryptoAlgorithm> crypto);

	RequestHandlerFactory(const RequestHandlerFactory&) = delete;
	RequestHandlerFactory& operator=(const RequestHandlerFactory&) = delete;

	std::shared_ptr<LoginRequestHandler>  createLoginRequestHandler();
	std::shared_ptr<MenuRequestHandler> createMenuRequestHandler(const LoggedUser& lUser);
	std::shared_ptr<RoomAdminRequestHandler> createRoomAdminRequestHandler(const LoggedUser& lUser, Room& room);
	std::shared_ptr<RoomMemberRequestHandler> createRoomMemberRequestHandler(const LoggedUser& lUser, Room& room);
	std::shared_ptr<RoshBeroshHandler> createRoshBeroshHandler(const LoggedUser& luser);
	std::shared_ptr<GameRequestHandler> createGameRequestHandler(const unsigned int gameId, const LoggedUser& luser);

	RoomManager& getRoomManager();
	StatisticsManager& getStatisticsManager();
	LoginManager& getLoginManager();
	GameManager& getGameManager();
	std::shared_ptr <IDatabase>& getDataBase();
	std::shared_ptr <CryptoAlgorithm>& getCrypto();

};
