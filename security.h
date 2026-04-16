#ifndef SECURITY_H
#define SECURITY_H

#include <string>

class Security {
private:
    std::string key;
    std::string xorCipher(const std::string& data, bool encrypt);
    std::string charShift(const std::string& data, int shift, bool encrypt);

public:
    Security();
    std::string encrypt(const std::string& data);
    std::string decrypt(const std::string& data);
};

#endif