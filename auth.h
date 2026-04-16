#ifndef AUTH_H
#define AUTH_H

#include <string>
#include <vector>
#include "entry.h"
#include "../utils/config.h"

class Vault;

class Auth {
private:
    Config& config;
    Vault* currentVault;
    int attempts;
    bool isRealAccess;
    std::string masterPassword;  // Removed const
    static std::vector<Entry> decoyData;
    
    bool checkSpecialCondition();
    void initDecoyData();
    void showDecoyMessage();
    void triggerSelfDestruct();
    bool fileExists(const std::string& filename);
    bool isSystemResetRequired();
    std::string getPasswordInput(const std::string& prompt);

public:
    Auth(Config& cfg);
    ~Auth();
    void initialSetup();           // ✅ MOVED TO PUBLIC
    void authenticate();
    void viewCurrentVault();
    void addToCurrentVault();
    void searchEntry();
    void editCurrentVault();
    void checkPasswordStrength();
    void revealPasswordInVault();
    void logoutReauthenticate();
    Vault* getVault() { return currentVault; }
};

#endif