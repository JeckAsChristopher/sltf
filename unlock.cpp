#include "unlock.hpp"
#include "aes_utils.hpp"
#include <iostream>
#include <limits>

void unlockFile() {
    std::string fileName, password;
    int choice;

    std::cout << "Enter File: ";
    std::getline(std::cin, fileName);

    std::cout << "Enter Password: ";
    std::getline(std::cin, password);

    std::cout << "Select AES Version:\n1. AES-128\n2. AES-192\n3. AES-256\nChoice: ";
    std::cin >> choice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    AESUtils::AESMode mode = AESUtils::AESMode::AES256;
    if (choice == 1) mode = AESUtils::AESMode::AES128;
    else if (choice == 2) mode = AESUtils::AESMode::AES192;

    std::string outputFile;
    if (fileName.size() > 4 && fileName.substr(fileName.size() - 4) == ".enc") {
        outputFile = fileName.substr(0, fileName.size() - 4);
    } else {
        std::cout << "Invalid encrypted file name!\n";
        return;
    }

    if (AESUtils::fileTampered(fileName, password, mode)) {
        std::cout << "File Is Tampered\n";
        return;
    }

    if (AESUtils::decryptFile(fileName, outputFile, password, mode))
        std::cout << "File decrypted successfully as " << outputFile << "\n";
    else
        std::cout << "Password Invalid\n";
}
