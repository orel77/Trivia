#pragma once
#include <string>
#include <map>
struct GetQuestionResponse
{
	unsigned int status;
	std::string question;
	std::map<unsigned int, std::string> answers; // the unsigned int being the id of the answer, and the string of course being the answer itself.
};