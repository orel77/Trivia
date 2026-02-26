#pragma once
#include "Question.h"
#include <chrono>
struct GameData
{
	Question currentQuestion;
	unsigned int correctAnswerCount;
	unsigned int wrongAnswerCount;
	double averageAnswerTime;
	unsigned int timePerQuestion;
	std::chrono::steady_clock::time_point time;
	double finalScore;
};