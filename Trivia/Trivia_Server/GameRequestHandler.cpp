#include "GameRequestHandler.h"
#include "LoginRequestHandler.h"
#include "MenuRequestHandler.h"

// A basic constructor.
GameRequestHandler::GameRequestHandler(const unsigned int gameId, const LoggedUser& user, GameManager& manager, RequestHandlerFactory& factory) : _gameId(gameId), _user(user), _gameManager(manager), _handlerFactory(factory){}

RequestResult GameRequestHandler::getQuestion(const RequestInfo& reqInfo)
{
    GetQuestionResponse res = _gameManager.getGame(_gameId).getQuestionForUser(_user.getUser());
    RequestResult rqResult;

    rqResult.response = JsonResponsePacketSerializer::serializeResponse(_handlerFactory.getCrypto(), res); // serializing the data
    rqResult.newHandler = shared_from_this();
    return rqResult;
}

RequestResult GameRequestHandler::submitAnswer(const RequestInfo& reqInfo)
{
     _gameManager.getGame(_gameId).submitAnswer(_user, JsonRequestPacketDeserializer::deserializeSubmitAnswerRequest(reqInfo.message)->answerId);
    RequestResult rqResult;
    SubmitAnswerResponse res;
    res.status = STATUS_OK;
    rqResult.response = JsonResponsePacketSerializer::serializeResponse(_handlerFactory.getCrypto(), res); // serializing the data
    rqResult.newHandler = shared_from_this();
    return rqResult;
} 


RequestResult GameRequestHandler::getGameResults(const RequestInfo& reqInfo)
{
    GetGameResultsResponse res;
    _handlerFactory.getRoomManager().getRoom( _gameManager.getGame(_gameId).getId()).setIsActive(STATE_FINISHED); // Just making sure this is setted to be finished.
    res = _gameManager.getGame(_gameId).getResults();
    _gameManager.getGame(_gameId).submitGameStatsToDB(_gameManager.getDb(), _user);
    RequestResult rqResult;
    rqResult.response = JsonResponsePacketSerializer::serializeResponse(_handlerFactory.getCrypto(), res); // serializing the data
    rqResult.newHandler = shared_from_this(); 
    return rqResult;
}

RequestResult GameRequestHandler::leaveGame(const RequestInfo& reqInfo)
{
    Room& room = _handlerFactory.getRoomManager().getRoom( _gameManager.getGame(_gameId).getId());
    if (room.getUsersVec().size() == 1 && room.isActive() == STATE_FINISHED) // he is leaving, the last one leaving and at the end of the game.
    {
        _handlerFactory.getGameManager().deleteGame(room.getId());
    }
    
    _handlerFactory.getRoomManager().removeClient(_user.getUser());

    LeaveGameResponse res;
    res.status = STATUS_OK;

    RequestResult rqResult;
    rqResult.response = JsonResponsePacketSerializer::serializeResponse(_handlerFactory.getCrypto(), res); // serializing the data
    rqResult.newHandler = _handlerFactory.createMenuRequestHandler(_user); // creating a new menu handler
    rqResult.newHandler->setUser(_user.getUser());
    return rqResult;
}


/*
A STATIC function that check if the given request is even relevant...
*/
bool GameRequestHandler::isRequestRelevant(const RequestInfo& reqInfo)
{
    return reqInfo.id == LEAVE_GAME_REQ || reqInfo.id == GET_QUESTION_REQ || reqInfo.id == SUBMIT_ANSWER_REQ || reqInfo.id == GET_GAME_RESULTS_REQ;
}

/*
An actual function to handle the client.
*/
RequestResult GameRequestHandler::handleRequest(const RequestInfo& reqInfo)
{

    RequestResult rqResult;
    try
    {
        if (reqInfo.id == LEAVE_GAME_REQ ){ // case the players wants to leave the game.
            rqResult = leaveGame(reqInfo);
        }
        else if (reqInfo.id == GET_QUESTION_REQ){ // in case he just wants to have a question.
            rqResult = getQuestion(reqInfo);
        }
        else if (reqInfo.id == SUBMIT_ANSWER_REQ) // case he i willing to submit an answer.
        {
            rqResult = submitAnswer(reqInfo);
        }
        else // last case and also least not but, getting the game's results.
        {
            rqResult = getGameResults(reqInfo);
        }
    }
    catch (const std::exception& e)
    {
        rqResult = error(reqInfo, e);
    }
    return rqResult;
}


RequestResult GameRequestHandler::error(const RequestInfo& reqInfo, const std::exception& e)
{
    ErrorResponse res;
    RequestResult rqResult;
    res.error = e.what();
    res.status = ERROR_MSG;
    rqResult.response = JsonResponsePacketSerializer::serializeResponse(_handlerFactory.getCrypto(), res);
    rqResult.newHandler = _handlerFactory.createLoginRequestHandler(); // the reason why i'm not doing shared from this here is cuz if there was an error, most of the chances is the the previus one was bad or something.
    return rqResult;
}
  
