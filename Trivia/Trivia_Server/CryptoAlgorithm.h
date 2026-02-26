#pragma once
#include <iostream>

class CryptoAlgorithm
{
public:
	virtual std::string encrypt(const std::string& message) = 0;
	virtual std::string decrypt(const std::string& message) = 0;
};

