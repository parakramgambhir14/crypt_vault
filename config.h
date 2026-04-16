#ifndef CONFIG_H
#define CONFIG_H

#include <string>

class Config {
private:
    int maxAttempts;
    int timeLimit;

public:
    Config(const std::string& filename);
    int getMaxAttempts() const { return maxAttempts; }
    int getTimeLimit() const { return timeLimit; }
};

#endif