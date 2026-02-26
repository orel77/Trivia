#include "Question.h"

// A constructor
Question::Question(const std::string& question, const std::vector<std::string>& possibleAnswers, const unsigned int rightAnswer)
    : _question(question), _possibleAnswers(possibleAnswers), _rightAnswer(rightAnswer) {}

// A bunch of getters.
std::string Question::getQuestion() const
{
    return _question;
}

std::vector<std::string> Question::getPossibleAnswers() const
{
    return _possibleAnswers;
}

unsigned int Question::getCorrectAnswerId() const
{
    return _rightAnswer;
}

bool Question::operator==(const Question& other) const
{
    return _question == other.getQuestion();
}
