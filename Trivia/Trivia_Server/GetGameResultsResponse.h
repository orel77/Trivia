#pragma once
#include <vector>
#include "PlayerResults.h"
struct GetGameResultsResponse
{
	unsigned int status;
	std::vector<PlayerResults> results;
};