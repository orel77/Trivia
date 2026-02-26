#pragma once
#include <iostream>

struct RoomData
{
	std::string name;
	unsigned int id;
	unsigned int maxPlayers;
	unsigned int numOfQuestionsInGame;
	unsigned int timePerQuestion;
	int isActive; // unsigned int : 0 - not started, 2 - mid game, 1 - exit. same as defining boolIsActive as msb and hasGameBegun as lsb in a 2 bit number, a number cam represent flags. 
};