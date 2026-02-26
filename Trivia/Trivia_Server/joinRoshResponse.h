#pragma once
struct JoinRoshResponse
{
	unsigned int status;
	bool hasGameBegun;
	std::vector<std::string> players;
	unsigned int questionCount;
	unsigned short answerTimeout;
};