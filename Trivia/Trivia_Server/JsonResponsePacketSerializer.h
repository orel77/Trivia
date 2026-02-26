#pragma once
#include "LoginResponse.h"
#include "SingupResponse.h"
#include "ErrorResponse.h"
#include "RequestId.h"
#include "LogoutResponse.h"
#include "GetRoomsResponse.h"
#include "GetPlayersInRoomResponse.h"
#include "JoinRoomResponse.h"
#include "CreateRoomResponse.h"
#include "getHighScoreResponse.h"
#include "getPersonalStatsResponse.h"
#include "CloseRoomResponse.h"
#include "StartGameResponse.h"
#include "GetRoomStateResponse.h"
#include "LeaveRoomResponse.h"
#include "GetQuestionResponse.h"
#include "SubmitAnswerResponse.h"
#include "GetGameResultsResponse.h"
#include "LeaveGameResponse.h"
#include "joinRoshResponse.h"
#include "json.hpp"
#include "AddQuestionResponse.h"
#include "CryptoAlgorithm.h"

class JsonResponsePacketSerializer
{
public:
	// version 1 :
	static std::string serializeResponse(const std::shared_ptr<CryptoAlgorithm>& crypto);
	static std::string serializeResponse(const std::shared_ptr<CryptoAlgorithm>& crypto, const ErrorResponse& res);
	static std::string serializeResponse(const std::shared_ptr<CryptoAlgorithm>& crypto, const LoginResponse& res);
	static std::string serializeResponse(const std::shared_ptr<CryptoAlgorithm>& crypto, const SignupResponse& res);
																		 
	// version 2 :														 
	static std::string serializeResponse(const std::shared_ptr<CryptoAlgorithm>& crypto, const LogoutResponse& res);
	static std::string serializeResponse(const std::shared_ptr<CryptoAlgorithm>& crypto, const GetRoomsResponse& res);
	static std::string serializeResponse(const std::shared_ptr<CryptoAlgorithm>& crypto, const GetPlayersInRoomResponse& res);
	static std::string serializeResponse(const std::shared_ptr<CryptoAlgorithm>& crypto, const JoinRoomResponse& res);
	static std::string serializeResponse(const std::shared_ptr<CryptoAlgorithm>& crypto, const CreateRoomResponse& res);
	static std::string serializeResponse(const std::shared_ptr<CryptoAlgorithm>& crypto, const getHighScoreResponse& res);
	static std::string serializeResponse(const std::shared_ptr<CryptoAlgorithm>& crypto, const getPersonalStatsResponse& res);
	// version 3 :														 
	static std::string serializeResponse(const std::shared_ptr<CryptoAlgorithm>& crypto, const StartGameResponse& res);
	static std::string serializeResponse(const std::shared_ptr<CryptoAlgorithm>& crypto, const CloseRoomResponse& res);
	static std::string serializeResponse(const std::shared_ptr<CryptoAlgorithm>& crypto, const GetRoomStateResponse& res);
	static std::string serializeResponse(const std::shared_ptr<CryptoAlgorithm>& crypto, const LeaveRoomResponse& res);
										 								 
	// version 4 :														 
	static std::string serializeResponse(const std::shared_ptr<CryptoAlgorithm>& crypto, const GetQuestionResponse& res);
	static std::string serializeResponse(const std::shared_ptr<CryptoAlgorithm>& crypto, const SubmitAnswerResponse& res);
	static std::string serializeResponse(const std::shared_ptr<CryptoAlgorithm>& crypto, const GetGameResultsResponse& res);
	static std::string serializeResponse(const std::shared_ptr<CryptoAlgorithm>& crypto, const LeaveGameResponse& res);
										
	// Bonuses   :						
	static std::string serializeResponse(const std::shared_ptr<CryptoAlgorithm>& crypto, const AddQuestionResponse& res);
	static std::string serializeResponse(const std::shared_ptr<CryptoAlgorithm>& crypto, const JoinRoshResponse& res);

private:
	static std::string buildBuffer(const std::shared_ptr<CryptoAlgorithm>& crypto, nlohmann::json jsonResponse, unsigned int code);
	static constexpr int NUM_OF_ANSWERS = 4;

};