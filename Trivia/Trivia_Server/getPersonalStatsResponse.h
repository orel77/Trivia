#pragma once 
#include <iostream>
#include <vector>

struct getPersonalStatsResponse
{
	unsigned int status;
	std::vector<std::string> statistics;
};
