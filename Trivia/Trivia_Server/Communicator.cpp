#include "Communicator.h"

/*
A constructor for the communicator.
*/
Communicator::Communicator(RequestHandlerFactory& factory)
    : _handlerFactory(factory)
{
    WSADATA wsaData;
    int result = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (result !=  NULL) {
        throw std::runtime_error("WSAStartup failed");
    }

    _serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP); // setting the socket.
    if (_serverSocket == INVALID_SOCKET) {
        WSACleanup();
        throw std::runtime_error("Socket creation failed!");
    }
}


/*
Function: startHandleRequests

Description:
This function starts handling incoming client requests by configuring the server socket to listen on a specified port for incoming connections.
It binds the server socket to the specified port and listens for connection requests. Upon successful binding and listening,
the function enters a loop where it continuously waits for incoming client connection requests by calling the 'bindAndListen' function.

Returns:
This function does not return a value.
*/
void Communicator::startHandleRequests()
{
    struct sockaddr_in sa = { NULL };
    sa.sin_port = htons(PORT);
    sa.sin_family = AF_INET;
    sa.sin_addr.s_addr = INADDR_ANY;
    if (bind(_serverSocket, (struct sockaddr*)&sa, sizeof(sa)) == SOCKET_ERROR)
        throw std::exception(__FUNCTION__ " - bind");

    if (listen(_serverSocket, SOMAXCONN) == SOCKET_ERROR)
        throw std::exception(__FUNCTION__ " - listen");

    std::cout << "Listening on port " << PORT << std::endl;
    while (true) {
        std::cout << "Waiting for client connection request" << std::endl;
        bindAndListen();
    }
}


/*
Function: bindAndListen

Description:
This function binds and listens for incoming connections on the server socket.
When a client connects successfully, it accepts the connection and spawns a new thread to handle communication with the client using the 'handleNewClient' function.
The client socket is added to the '_clients' collection for management.
This function operates asynchronously, allowing the server to continue listening for new connections while handling existing ones.

Returns:
This function does not return a value.
*/
void Communicator::bindAndListen()
{
    SOCKET client_socket = accept(_serverSocket, NULL, NULL);
    if (client_socket == INVALID_SOCKET) {
        throw std::exception(__FUNCTION__);
    }
    std::cout << "Client accepted. Server and client can speak" << std::endl;

    std::thread client_t(&Communicator::handleNewClient, this, client_socket);
    client_t.detach();
    _clientsLock.lock();
    _clients.insert(std::pair<SOCKET, std::shared_ptr<IRequestHandler>>(client_socket, NULL));
    _clientsLock.unlock();
}


/*
This function get a new socket and start handling it with his handlers.
*/
void Communicator::handleNewClient(const SOCKET& sock)
{
    _clientsLock.lock();
    _clients[sock] = _handlerFactory.createLoginRequestHandler(); // first one.
    _clientsLock.unlock();
    RequestInfo reqInfo;
    std::string dataToSend;
    char clientMSG[MAX_MESSAGE_SIZE] = { NULL }; // Setting the value to be 0.
    char msgLen[LEN_CODE_SIZE] = { NULL };
    try {
        while (true)
        {
            memset(clientMSG, NULL, MAX_MESSAGE_SIZE); // Resetting the memory
            memset(msgLen, NULL, LEN_CODE_SIZE); // Resetting the memory
            int bytesReceived = recv(sock, msgLen, LEN_CODE_SIZE, NULL);
            int length = msgLen[1] | msgLen[2] | msgLen[3] | msgLen[4];
            if (length != NULL)
            {
                bytesReceived = recv(sock, clientMSG, length, NULL);
            }
            if (bytesReceived <= NULL) { // Client disconnected or error occurred, this is what preventing the loop from running forever.
                throw std::runtime_error("Error with client !");
            };

            reqInfo.id = msgLen[0];
            reqInfo.message = clientMSG;// _handlerFactory.getCrypto()->decrypt(clientMSG);
            std::lock_guard<std::mutex> lock(_clientsLock); // risk of client crashing...
            if (_clients[sock]->isRequestRelevant(reqInfo)) {
                RequestResult result = _clients[sock]->handleRequest(reqInfo);
                dataToSend = result.response;
                if (!_clients[sock]->getUser().empty()) { // in case that the username exists but not in _client[sock].
                    result.newHandler->setUser(_clients[sock]->getUser());
                }
                _clients[sock] = result.newHandler;
            }
            else {
                dataToSend = JsonResponsePacketSerializer::serializeResponse(_handlerFactory.getCrypto());
            }

            if (!dataToSend.empty()) {
                sendData(dataToSend, sock);
            }
            else {
                std::cerr << "No data to send." << std::endl;
            }
        }
        removeClient(sock);
    }
    catch (const std::exception& e) { // any exception...
        std::cerr << "Error: " << e.what() << std::endl;
        removeClient(sock);
    }
}

/*
This function removes a client from the map of clients.
*/
void Communicator::removeClient(const SOCKET& sock) // cut off the handle in short.
{
    RoomManager& room_manager = _handlerFactory.getRoomManager();
    _clientsLock.lock();
    std::string user_name(_clients[sock]->getUser());
    room_manager.removeClient(user_name, _clients[sock]); // calling the overload that ensures that no room that haven't started yet is left open.
    _handlerFactory.getLoginManager().logout(user_name); // removing him from the login manager .
    _clients.erase(sock); // removing his socket from the map .
    _clientsLock.unlock();
    closesocket(sock); // finally : closing the socket and ending the server's connection with him .
}

/*
This function takes a buffer to send to a given socket.
*/
void Communicator::sendData(const std::string& data, const SOCKET& sock)
{
    std::cout << data;
    std::cout << std::endl;
    if (send(sock, data.c_str(), data.size(), 0) == SOCKET_ERROR) {
        throw std::runtime_error("Error while sending message to client");
    }
}

/*
This function clean up the communicator, closes all of the sockets that are open.
*/
Communicator::~Communicator()
{
    _clientsLock.lock();
    std::for_each(_clients.begin(), _clients.end(), [](const std::pair<SOCKET, std::shared_ptr<IRequestHandler>>& client) {closesocket(client.first); });
    _clientsLock.unlock();
    closesocket(_serverSocket);
    WSACleanup();
}

// a bunch of setters.
void Communicator::setServerSocket(const SOCKET& socket)
{
    _serverSocket = socket;
}

void Communicator::setClients(const std::map<SOCKET, std::shared_ptr<IRequestHandler>>& clients)
{
    _clients = clients;
}