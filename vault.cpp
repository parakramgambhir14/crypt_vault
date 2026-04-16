#include "vault.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <ctime>
#include <sstream>
#include <algorithm>
#include "../security/security.h"
#include <cctype>

Vault::Vault(const std::string& fname, bool realVault) 
    : filename(fname), isRealVault(realVault), security(new Security()) {
    entries.clear();  // FIXED: Clear entries first
    loadEntries();
}

Vault::~Vault() {
    delete security;
}

int Vault::calculateStrength(const std::string& pwd) {
    int score = 0;
    if (pwd.length() >= 8) score++;
    bool hasUpper = false, hasLower = false, hasDigit = false, hasSpecial = false;
    
    for (char c : pwd) {
        if (isupper(c)) hasUpper = true;
        if (islower(c)) hasLower = true;
        if (isdigit(c)) hasDigit = true;
        if (!isalnum(c)) hasSpecial = true;
    }
    if (hasUpper) score++; 
    if (hasLower) score++; 
    if (hasDigit) score++; 
    if (hasSpecial) score++;
    return score;
}

void Vault::loadEntries() {
    entries.clear();  // FIXED: Always start fresh
    
    std::ifstream file(filename);
    if (!file.is_open()) return;
    
    std::string encryptedData;
    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty()) {
            encryptedData += line;
        }
    }
    file.close();
    
    if (!encryptedData.empty()) {
        std::string decrypted = security->decrypt(encryptedData);
        std::istringstream iss(decrypted);
        std::string entryLine;
        
        while (std::getline(iss, entryLine)) {
            if (entryLine.empty()) continue;
            
            size_t pos1 = entryLine.find('|');
            size_t pos2 = entryLine.find('|', pos1 + 1);
            size_t pos3 = entryLine.find('|', pos2 + 1);
            size_t pos4 = entryLine.find('|', pos3 + 1);
            
            if (pos1 != std::string::npos && pos2 != std::string::npos && 
                pos3 != std::string::npos && pos4 != std::string::npos) {
                
                Entry entry;
                entry.service = entryLine.substr(0, pos1);
                entry.username = entryLine.substr(pos1 + 1, pos2 - pos1 - 1);
                entry.password = entryLine.substr(pos2 + 1, pos3 - pos2 - 1);
                entry.category = entryLine.substr(pos3 + 1, pos4 - pos3 - 1);
                entry.timestamp = entryLine.substr(pos4 + 1);
                
                if (!entry.service.empty()) {
                    entries.push_back(entry);
                }
            }
        }
    }
}

std::string Vault::getTimestamp() {
    auto now = std::time(nullptr);
    auto t = std::localtime(&now);
    char buffer[20];
    std::strftime(buffer, 20, "%Y-%m-%d %H:%M", t);
    return std::string(buffer);
}

void Vault::viewEntriesWithStrength() {
    std::cout << "\nVAULT CONTENTS (" << entries.size() << " entries):\n";
    std::cout << "+----+------------------------+----------+----------+\n";
    
    if (entries.empty() && isRealVault) {
        std::cout << "| No entries yet. Add some first!                    |\n";
        return;
    }
    
    for (size_t i = 0; i < entries.size(); i++) {
        const auto& entry = entries[i];
        int strength = calculateStrength(entry.password);
        std::string strengthText = (strength <= 2) ? "WEAK" : 
                                  (strength <= 3) ? "MEDIUM" : "STRONG";
        
        std::cout << "| " << (i+1) << "  | " << entry.service.substr(0,20) << " | " 
                  << entry.username.substr(0,8) << " | " << strengthText << " |\n";
    }
    std::cout << "+----+------------------------+----------+----------+\n\n";
}

void Vault::searchEntries(const std::string& term) {
    bool found = false;
    std::cout << "\nSEARCH RESULTS for '" << term << "':\n";
    
    for (size_t i = 0; i < entries.size(); i++) {
        const auto& entry = entries[i];
        if (entry.service.find(term) != std::string::npos ||
            entry.username.find(term) != std::string::npos ||
            entry.category.find(term) != std::string::npos) {
            
            std::cout << "\n[" << (i+1) << "] " << entry.service << "\n";
            std::cout << "    " << entry.username << " | " << entry.category << "\n";
            found = true;
        }
    }
    
    if (!found && !entries.empty()) {
        std::cout << "No entries found matching '" << term << "'\n";
    }
    std::cout << "\n";
}

void Vault::revealPassword(size_t index) {
    if (index >= entries.size() || entries.empty()) {
        std::cout << "\nInvalid entry number!\n\n";
        return;
    }
    
    const auto& entry = entries[index];
    int strength = calculateStrength(entry.password);
    std::string strengthText = (strength <= 2) ? "WEAK" : 
                              (strength <= 3) ? "MEDIUM" : "STRONG";
    
    std::cout << "\nPASSWORD DECRYPTED SUCCESSFULLY!\n";
    std::cout << "--------------------------------\n";
    std::cout << "Service     : " << entry.service << "\n";
    std::cout << "Username    : " << entry.username << "\n";
    std::cout << "PASSWORD    : " << entry.password << "\n";
    std::cout << "Strength    : " << strengthText << "\n";
    std::cout << "Category    : " << entry.category << "\n";
    std::cout << "Last Update : " << entry.timestamp << "\n";
    std::cout << "--------------------------------\n\n";
    std::cout << "WARNING: Password displayed once. Stay safe!\n\n";
}

void Vault::addEntry(bool savePermanently) {
    Entry newEntry;
    std::cout << "\nNEW ENTRY FORM:\n";
    std::cout << "Service: ";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');  // FIXED: Single ignore
    std::getline(std::cin, newEntry.service);
    
    std::cout << "Username: ";
    std::getline(std::cin, newEntry.username);
    std::cout << "Password: ";
    std::getline(std::cin, newEntry.password);
    std::cout << "Category: ";
    std::getline(std::cin, newEntry.category);
    
    newEntry.timestamp = getTimestamp();
    entries.push_back(newEntry);
    
    if (savePermanently && isRealVault) {
        saveEntries();
        std::cout << "\nEntry ENCRYPTED & saved to SECURE vault!\n\n";
    } else {
        std::cout << "\nEntry added to session (decoy = temporary)\n\n";
    }
}

void Vault::editEntry() {
    std::cout << "\nEDIT MODE ACTIVE\n";
    if (!isRealVault) {
        std::cout << "Decoy changes will reset on restart\n\n";
    } else {
        std::cout << "Real vault changes saved permanently\n\n";
    }
}

void Vault::saveEntries() {
    if (!isRealVault) return;
    
    std::ofstream file(filename);
    if (!file.is_open()) return;
    
    std::string data;
    for (const auto& entry : entries) {
        data += entry.service + "|" + entry.username + "|" + 
                entry.password + "|" + entry.category + "|" + entry.timestamp + "\n";
    }
    
    file << security->encrypt(data);
    file.close();
}