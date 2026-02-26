#pragma once
#include<iostream>
#include <ctime>
#include <string.h>
#include <vector>
#include "RequestId.h"


struct RequestInfo {
	unsigned char id;
	time_t receivalTime;
	std::string message;
};