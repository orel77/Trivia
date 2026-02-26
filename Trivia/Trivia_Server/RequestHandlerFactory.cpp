#include "RequestHandlerFactory.h"

#include "LoginRequestHandler.h"
#include "MenuRequestHandler.h"
#include "RoomAdminRequestHandler.h"
#include "RoomMemberRequestHandler.h"
#include "RoshBeroshHandler.h"
#include "GameRequestHandler.h"

RequestHandlerFactory::RequestHandlerFactory(const std::shared_ptr <IDatabase>& db, std::shared_ptr <CryptoAlgorithm> crypto) // creating the factory itself, a constructor.
	: _loginManager(db), _roomManager(), _statisticsManager(db), _database(db), _gameManager(db), _crypto(crypto) {}


/*
The next four create handlers with the factory's managers .
*/
std::shared_ptr<LoginRequestHandler> RequestHandlerFactory::createLoginRequestHandler() {
	return std::make_shared<LoginRequestHandler>(*this, _loginManager);
}
std::shared_ptr<RoomAdminRequestHandler> RequestHandlerFactory::createRoomAdminRequestHandler(const LoggedUser& lUser, Room& room)
{
	return std::make_shared<RoomAdminRequestHandler>(room, lUser, _roomManager, *this);
}

std::shared_ptr<RoomMemberRequestHandler> RequestHandlerFactory::createRoomMemberRequestHandler(const LoggedUser& lUser, Room& room)
{
	return std::make_shared <RoomMemberRequestHandler>(room, lUser, _roomManager, *this);
}

std::shared_ptr<RoshBeroshHandler> RequestHandlerFactory::createRoshBeroshHandler(const LoggedUser& luser)
{
	return std::make_shared<RoshBeroshHandler>(luser, _roomManager, *this);
}

std::shared_ptr<GameRequestHandler> RequestHandlerFactory::createGameRequestHandler(const unsigned int gameId, const LoggedUser& luser)
{
	return std::make_shared<GameRequestHandler>(gameId, luser, _gameManager, *this);
}

std::shared_ptr <MenuRequestHandler> RequestHandlerFactory::createMenuRequestHandler(const LoggedUser& lUser) {
	return std::make_shared <MenuRequestHandler>(*this, lUser);
}

/*
Some getters.
*/
LoginManager& RequestHandlerFactory::getLoginManager() {
	return _loginManager;
}

GameManager& RequestHandlerFactory::getGameManager()
{
	return _gameManager;
}

std::shared_ptr<IDatabase>& RequestHandlerFactory::getDataBase()
{
	return _database;
}

std::shared_ptr<CryptoAlgorithm>& RequestHandlerFactory::getCrypto()
{
	return _crypto;
}

RoomManager& RequestHandlerFactory::getRoomManager() {
	return _roomManager;
}

StatisticsManager& RequestHandlerFactory::getStatisticsManager() {
	return _statisticsManager;
}
