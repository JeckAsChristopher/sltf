#pragma once
#include <string>
#include <vector>

namespace AESUtils {
    enum class AESMode { AES128, AES192, AES256 };

    bool encryptFile(const std::string& inputFile, const std::string& outputFile, const std::string& password, AESMode mode);
    bool decryptFile(const std::string& inputFile, const std::string& outputFile, const std::string& password, AESMode mode);
    bool fileTampered(const std::string& inputFile, const std::string& password, AESMode mode);
}
