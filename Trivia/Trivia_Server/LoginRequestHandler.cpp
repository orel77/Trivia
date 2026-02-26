#include "LoginRequestHandler.h"
#include "MenuRequestHandler.h"

//A basic constructor .
LoginRequestHandler::LoginRequestHandler(RequestHandlerFactory& handlerFactory, LoginManager& loginManager)
    : _loginManager(loginManager), _handlerFactory(handlerFactory) {
}

/*
A function that is checking if the request is even relevant to the handler based in the code.
*/
bool LoginRequestHandler::isRequestRelevant(const RequestInfo& reqInfo)
{
    return (reqInfo.id == LOGIN_REQ || reqInfo.id == SIGNUP_REQ);
}

/*
The function handle the request depending on the reqInfo code.
*/
RequestResult LoginRequestHandler::handleRequest(const RequestInfo& reqInfo)
{
    RequestResult rqResult;
    try
    {
        if (reqInfo.id == LOGIN_REQ) {
            rqResult = login(reqInfo);
        }
        else {
            rqResult = signup(reqInfo);
        }
    }
    catch (const std::exception& e)
    {
        rqResult = error(reqInfo, e);
    }
    return rqResult;
}

/*
This function in case of a login, will log in the user based on the request info given, and then it will create a request result with a menu handler.
*/
RequestResult LoginRequestHandler::login(const RequestInfo& reqInfo)
{
    std::string data = reqInfo.message;
    std::shared_ptr <LoginRequest> loginRequest = JsonRequestPacketDeserializer::deserializeLoginRequest(data); // deserializing the data
    _loginManager.login(loginRequest->username, loginRequest->password); // the actual function that adds the user to the system
    LoggedUser myUser = _loginManager.getLoggedUsers()[_loginManager.getLoggedUsers().size() - 1]; // the last user that was entered to the system

    LoginResponse res;
    res.status = STATUS_OK;

    RequestResult rqResult;
    rqResult.response = JsonResponsePacketSerializer::serializeResponse(_handlerFactory.getCrypto(), res); // serializing the data
    rqResult.newHandler = _handlerFactory.createMenuRequestHandler(myUser); // creating a new menu handler
    rqResult.newHandler->setUser(myUser.getUser());
    return rqResult;
}

/*
This function in case of a signup, will sign up the user based on the request info given, and then it will create a request result with a menu handler.
*/
RequestResult LoginRequestHandler::signup(const RequestInfo& reqInfo)
{
    RequestResult rqResult;
    std::string data = reqInfo.message;
    std::shared_ptr<SignupRequest> signupRequest = JsonRequestPacketDeserializer::deserializeSignupRequest(data); // deserializing the data
    _loginManager.signup(signupRequest->username, signupRequest->password, signupRequest->email); // the actual function that adds the user to the system
    SignupResponse res;
    res.status = STATUS_OK;
    rqResult.response = JsonResponsePacketSerializer::serializeResponse(_handlerFactory.getCrypto(), res);// serializing the data
    rqResult.newHandler = _handlerFactory.createMenuRequestHandler(_loginManager.getLoggedUsers()[_loginManager.getLoggedUsers().size() - 1]); // the last user that was entered to the system, for him creating a new menu handler.
    rqResult.newHandler->setUser(signupRequest->username);
    return rqResult;
}
/*
In case of an error it will return an error to the client and redirect him to the login screen.
*/
RequestResult LoginRequestHandler::error(const RequestInfo& reqInfo, const std::exception& e)
{
    ErrorResponse res;
    RequestResult rqResult;
    res.error = e.what();
    res.status = ERROR_MSG;
    rqResult.response = JsonResponsePacketSerializer::serializeResponse(_handlerFactory.getCrypto(), res);
    rqResult.newHandler = _handlerFactory.createLoginRequestHandler(); // the reason why i'm not doing shared from this here is cuz if there was an error, most of the chances is the the previous one was bad or something.
    return rqResult;
}
