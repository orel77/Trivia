#pragma once
#include <iostream>
#include <vector>

struct GetRoomStateResponse
{
	unsigned int status;
	bool hasGameBegun;
	std::vector<std::string> players;
	unsigned int questionCount;
	unsigned short answerTimeout;
};