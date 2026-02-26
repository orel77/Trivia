#include "Game.h"

Game::Game(const Room& room, std::vector<Question>&& questions, const unsigned int timePerQuestion) : _gameId(room.getId()), _questions(questions), _timePerQuestion(timePerQuestion)//, _playersLock()
{
	std::vector<LoggedUser> users(room.getUsersVec());
	std::for_each(users.begin(), users.end(), [this](LoggedUser& user) {
		GameData data = { _questions.front(), 0, 0, 0, _timePerQuestion };
		//_playersLock.lock();
		_players.insert({ user, data });
		//_playersLock.unlock();
		});
}

void Game::submitGameStatsToDB(std::shared_ptr<IDatabase>&& dataBase, const LoggedUser& user) 
{
	//std::lock_guard<std::mutex> lock(_playersLock);
	dataBase->submitGameData(_players[user], getId(), user.getUser());
}

GetQuestionResponse Game::getQuestionForUser(const LoggedUser& user)
{
	GetQuestionResponse res;
	res.status = STATUS_OK;
	//std::lock_guard<std::mutex> lock(_playersLock);
	res.question = _players[user].currentQuestion.getQuestion();
	res.answers = { {1, _players[user].currentQuestion.getPossibleAnswers()[0]},
		{2, _players[user].currentQuestion.getPossibleAnswers()[1]},
		{3, _players[user].currentQuestion.getPossibleAnswers()[2]},
		{4, _players[user].currentQuestion.getPossibleAnswers()[3]} };

	_players[user].time = std::chrono::high_resolution_clock::now();

	return res;
}

GetGameResultsResponse Game::getResults()
{
	GetGameResultsResponse res;
	std::vector<PlayerResults> resVec;
	//_playersLock.lock();
	std::for_each(_players.begin(), _players.end(), [&resVec, this](const std::pair<LoggedUser, GameData>& user) {
		PlayerResults res;
		res.username = user.first.getUser();
		res.correctAnswerCount = user.second.correctAnswerCount;
		res.wrongAnswerCount = user.second.wrongAnswerCount;
		res.averageAnswerTime = user.second.averageAnswerTime / (user.second.wrongAnswerCount + user.second.correctAnswerCount);
		
		res.finalScore = (_timePerQuestion - res.averageAnswerTime) * res.correctAnswerCount * UPRISING_RESULT_CONST;
		_players[user.first].finalScore = res.finalScore;
		resVec.push_back(res);
		});
	//_playersLock.unlock();
	res.status = STATUS_OK;
	res.results = resVec;
	return res;
}

void Game::submitAnswer(const LoggedUser& user, const unsigned int answerId)
{
	double duration = static_cast<double>(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::high_resolution_clock::now() - _players[user].time).count()) / 1000;
	//std::lock_guard<std::mutex> lock(_playersLock);
	if (duration < _timePerQuestion)
	{
		if (_players[user].currentQuestion.getCorrectAnswerId() == answerId)
		{
			_players[user].correctAnswerCount++;
		}
		else
		{
			_players[user].wrongAnswerCount++;
		}
		_players[user].averageAnswerTime += duration; // summing it up, at the end i will divide it by the total answers.
		auto current = std::find_if(_questions.begin(), _questions.end(), [this, &user](const Question& question) {return _players[user].currentQuestion.getQuestion() == question.getQuestion(); });
		if (std::next(current) != _questions.end())
		{
			_players[user].currentQuestion = *std::next(current);
		}
		
	}
	else
	{
		_players[user].wrongAnswerCount++;
		_players[user].averageAnswerTime += _timePerQuestion;
	}

}

unsigned int Game::getId() const
{
	return _gameId;
}


bool Game::operator==(const unsigned int id) const
{
	return _gameId == id;
}
