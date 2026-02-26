#include "RoomManager.h"
#include "IRequestHandler.h"
#include "RoomAdminRequestHandler.h"
#include "RoomMemberRequestHandler.h"
#include "RoshBeroshHandler.h"

RoomManager::RoomManager() : _roshBerosh_room(Room({ "Rosh", getNextIDRoom(), 2, 15, 10, STATE_WAITING })) {}

/*
A function that creates a room with a given room data and the admin's user( cuz he created the room ).
*/
void RoomManager::createRoom(const LoggedUser& admin, const RoomData& room)
{
    Room newRoom(room);
    newRoom.addUser(admin);
    _roomsLock.lock();
    _rooms[room.id] = newRoom;
    _roomsLock.unlock();
}

/*
A function that deletes a room based on his id.
*/
void RoomManager::deleteRoom(const int ID)
{
    std::lock_guard<std::mutex> lock(_roomsLock);

    auto room = _rooms.find(ID);
    if (room != _rooms.end())
    {
        _rooms.erase(room); // erasing the room.
    }
    else
    {
        throw std::runtime_error("No such room exist !");
    }
}

/*
A function that returns a data about a certain room based on his id.
*/
unsigned int RoomManager::getRoomState(const int ID) const
{
    std::lock_guard<std::mutex> lock(_roomsLock);

    auto room = _rooms.find(ID);
    if (room != _rooms.end())
    {
        return room->second.isActive(); // 0 being not started, 1 being mid game, and 2 game over.
    }
    else
    {
        throw std::runtime_error("No such room exist !");
    }
}

Room& RoomManager::getRoom(std::string&& user) // getting a room based on a given user.
{
   std::lock_guard<std::mutex> lock(_roomsLock);

    auto room = std::find_if(_rooms.begin(), _rooms.end(), [&user](const std::pair<unsigned int, Room>& room) {
        auto vector = room.second.getAllUsers();
        auto userIt = std::find_if(vector.begin(), vector.end(), [&user](const std::string user_name) {return user == user_name; });
        if (userIt != vector.end())
        {
            return true;
        }
        return false;
    });
    return room->second;
}

/*
A function that returns information about all of the rooms that exists.
*/
std::vector<RoomData> RoomManager::getRooms() const
{
    std::lock_guard<std::mutex> lock(_roomsLock);

    std::vector<RoomData> roomsData;
    std::for_each(_rooms.begin(), _rooms.end(), [&roomsData](const std::pair<unsigned int, Room>& room) {
        if (room.second.isActive() == STATE_WAITING) {
            roomsData.push_back(room.second.getMetaData());
        }; 
    });
    return roomsData;
}

/*
A function that returns a room based on a given id.
*/
Room& RoomManager::getRoom(const int ID)
{
    std::lock_guard<std::mutex> lock(_roomsLock);

    auto room = _rooms.find(ID);
    if (room != _rooms.end())
    {
        return room->second;
    }
    throw std::runtime_error("No such room exist !");
}

Room& RoomManager::getRoshRoom()
{
    return _roshBerosh_room;
}

/*
A function that return the next available id for a room.
*/
unsigned int RoomManager::getNextIDRoom() const
{
    std::lock_guard<std::mutex> lock(_roomsLock);

    int nextID = 1; //just in case no room is found, the id would be 1.
    auto findId = 
    std::for_each(_rooms.begin(), _rooms.end(), [&nextID, this](const std::pair<unsigned int, Room>& room) {
        if (room.first == nextID || room.first == _roshBerosh_room.getId()) {
            nextID = room.first + 1;
        }
        }); // had to learn lambda expressions for this... ;
    return nextID; // returning the available id found.
}

/*
A function that update a room based on a given in room data.
it would search for the id with the same id as the room given and replace it with the given room, thus updating his data.
*/
void RoomManager::updateRoom(const Room& room)
{
    std::lock_guard<std::mutex> lock(_roomsLock);

    auto it = _rooms.find(room.getId());
    if (it != _rooms.end())
    {
        it->second = room;
    }
    else
    {
        throw std::runtime_error("No such room exist !");
    }
}

void RoomManager::removeClient(const std::string& user_name ,const std::shared_ptr<IRequestHandler>& handler)
{
    removeClient(user_name); // function overload advantage, in case i need to remove a user or an admin (which means not mid game), that means that i don't have to call the function twice.
    std::shared_ptr<RoomMemberRequestHandler> memberHandler = std::dynamic_pointer_cast<RoomMemberRequestHandler>(handler);
    std::shared_ptr<RoomAdminRequestHandler> adminHandler = std::dynamic_pointer_cast<RoomAdminRequestHandler>(handler);
    std::shared_ptr<RoshBeroshHandler> roshHandler = std::dynamic_pointer_cast<RoshBeroshHandler>(handler);
    RequestInfo reqInfo;
    if (adminHandler || roshHandler) // kind of forcing my way to close the room he owned, also possible to just create a public function at admin handler to do it.
    {
        reqInfo.id = CLOSE_ROOM_REQ;
    }
    else if (memberHandler)
    {
        reqInfo.id = LEAVE_ROOM_REQ;
    }
    else {
        return;
    }
    reqInfo.message = nullptr;
    handler->handleRequest(reqInfo);
}

void RoomManager::removeClient(const std::string& user_name) 
{
    auto vectorData = getRooms();
    auto roomData = std::find_if(vectorData.begin(), vectorData.end(), [&user_name, this](const RoomData& roomData) {
        auto users = getRoom(roomData.id).getAllUsers();
        auto user = std::find_if(users.begin(), users.end(), [&user_name](const std::string& user) {return user_name == user; });
        return !(user == users.end()); });

    if (roomData != vectorData.end())
    {
        Room& room = getRoom(roomData->id);
        room.removeUser(user_name);
        if (room.getAllUsers().size() == NULL) // in case of a room left empty :
        {
            deleteRoom(roomData->id);
        }
    }
}

void RoomManager::pushRosh()
{
    _roomsLock.lock();
    _rooms[_roshBerosh_room.getId()] = _roshBerosh_room;
    _roomsLock.unlock();
    _roshBerosh_room = Room({ "Rosh", getNextIDRoom(), 2, 15, 10, STATE_WAITING });
    
}



