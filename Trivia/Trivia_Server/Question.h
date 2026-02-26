#pragma once
#include <iostream>
#include <vector>

class Question
{
private:
	std::string _question;
	std::vector<std::string> _possibleAnswers;
	unsigned int _rightAnswer;
public:
	Question() = default;
	Question(const std::string& question, const std::vector<std::string>& possibleAnswers, const unsigned int rightAnswer);
	std::string getQuestion() const;
	std::vector<std::string> getPossibleAnswers() const;
	unsigned int getCorrectAnswerId() const;
	bool operator==(const Question& other) const;
};