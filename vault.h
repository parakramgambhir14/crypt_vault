#ifndef VAULT_H
#define VAULT_H

#include <string>
#include <vector>
#include "entry.h"

class Security;

class Vault {
private:
    std::string filename;
    bool isRealVault;
    Security* security;
    std::vector<Entry> entries;
    
    void loadEntries();
    void saveEntries();
    std::string getTimestamp();
    int calculateStrength(const std::string& pwd);

public:
    Vault(const std::string& filename, bool isReal);
    ~Vault();
    void viewEntries();
    void viewEntriesWithStrength();
    void addEntry(bool savePermanently);
    void searchEntries(const std::string& term);
    void editEntry();
    void revealPassword(size_t index);
};

#endif