#include "security.h"
#include <cctype>

Security::Security() : key("CryptVaultKey2026!") {}

std::string Security::xorCipher(const std::string& data, bool encrypt) {
    std::string result = data;
    for (size_t i = 0; i < data.length(); ++i) {
        result[i] = data[i] ^ key[i % key.length()];
    }
    return result;
}

std::string Security::charShift(const std::string& data, int shift, bool encrypt) {
    std::string result = data;
    int direction = encrypt ? 1 : -1;
    for (char& c : result) {
        if (isalpha(c)) {
            char base = isupper(c) ? 'A' : 'a';
            c = ((c - base + direction * shift + 26) % 26) + base;
        }
    }
    return result;
}

std::string Security::encrypt(const std::string& data) {
    return xorCipher(charShift(data, 3, true), true);
}

std::string Security::decrypt(const std::string& data) {
    return charShift(xorCipher(data, false), 3, false);
}