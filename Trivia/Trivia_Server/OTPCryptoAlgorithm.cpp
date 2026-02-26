#include "OTPCryptoAlgorithm.h"

std::string OTPCryptoAlgorithm::encrypt(const std::string& message)
{
    std::string encrypted;
    std::string key(keyGen(message.length()));
    for (unsigned int i = 0; i < message.length(); i++)
    {
        encrypted += key[i] + (key[i] & message[i]); // the shuffeling is the "secured channel"
    }
    return encrypted;
}

std::string OTPCryptoAlgorithm::decrypt(const std::string& message)
{
    std::string decrypted;
    for (unsigned int i = 0; i < message.length(); i += 2)
    {
        decrypted += message[i] ^ message[i + 1];
    }
    return decrypted;
}

std::string OTPCryptoAlgorithm::keyGen(const unsigned int length) {
    const char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
        "abcdefghijklmnopqrstuvwxyz"
        "0123456789";
    const size_t max_index = sizeof(charset) - 1;

    std::string key;
    key.reserve(length);

    std::random_device rd; // a bit help from gpt on that one ngl
    std::mt19937 generator(rd());
    std::uniform_int_distribution<> distribution(0, max_index - 1);

    for (unsigned int i = 0; i < length; ++i) {
        key += charset[distribution(generator)];
    }
    return key;
}
