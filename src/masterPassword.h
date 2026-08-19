#pragma once
#include <string>

bool masterPasswordExists(const std::string& filename);
void setMasterPassword(const std::string& filename);
bool verifyMasterPassword(const std::string& filename);