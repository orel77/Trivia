#pragma once
#include "CryptoAlgorithm.h"
#include <random>
class OTPCryptoAlgorithm : public CryptoAlgorithm
{
public:
	virtual std::string encrypt(const std::string& message) override;
	virtual std::string decrypt(const std::string& message) override;
private:
	static std::string keyGen(const unsigned int length);
};

