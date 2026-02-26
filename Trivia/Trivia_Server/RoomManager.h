#pragma once


#include <iostream>
#include <map>
#include <mutex>
#include <vector>
#include "LoggedUser.h"
#include "Room.h"
#include "RequestId.h"


class IRequestHandler;
class RoomAdminRequestHandler;
class RoomMemberRequestHandler;

class RoomManager
{
private:
	std::map<unsigned int, Room> _rooms;
	mutable std::mutex _roomsLock;
	Room _roshBerosh_room;
public:
	RoomManager();
	void createRoom(const LoggedUser& admin, const RoomData& room);
	void deleteRoom(const int ID);
	unsigned int getRoomState(const int ID) const;
	Room& getRoom(std::string&& user);
	std::vector<RoomData> getRooms() const;
	Room& getRoom(const int ID); // can't be const due to the line : return "room->second;"
	Room& getRoshRoom();
	unsigned int getNextIDRoom() const;
	void updateRoom(const Room& room);
	void removeClient(const std::string& user_name, const std::shared_ptr<IRequestHandler>& handler);
	void removeClient(const std::string& user_name);
	void pushRosh();

};