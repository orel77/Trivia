#pragma once
#include <iostream>
#include <vector>

struct getHighScoreResponse
{
	unsigned int status;
	std::vector<std::string> statistics;
};
