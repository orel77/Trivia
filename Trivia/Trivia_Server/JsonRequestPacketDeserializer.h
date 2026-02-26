#pragma once
#include "json.hpp"
#include<iostream>
#include <string.h>
#include "LoginRequest.h"
#include "SignupRequest.h"
#include "JoinRoomRequest.h"
#include "CreateRoomRequest.h"
#include "GetPlayersInRoom.h"
#include "SubmitAnswerRequest.h"
#include "Question.h"
#include <memory>

class JsonRequestPacketDeserializer {
public:
	static std::shared_ptr<LoginRequest> deserializeLoginRequest(const std::string& buffer);
	static std::shared_ptr<SignupRequest> deserializeSignupRequest(const std::string& buffer);
	static std::shared_ptr<GetPlayersInRoomRequest> deserializeGetPlayersRequest(const std::string& buffer);
	static std::shared_ptr<JoinRoomRequest> deserializeJoinRoomRequest(const std::string& buffer);
	static std::shared_ptr<CreateRoomRequest> deserializeCreateRoomRequest(const std::string& buffer);
	static std::shared_ptr<SubmitAnswerRequest>deserializeSubmitAnswerRequest(const std::string& buffer);
	static std::shared_ptr<Question>deserializeAddQuestionRequest(const std::string& buffer);

};