#include "lock.hpp"
#include "aes_utils.hpp"
#include <iostream>
#include <limits>

void lockFile() {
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

    std::string outputFile = fileName + ".enc";

    if (AESUtils::encryptFile(fileName, outputFile, password, mode))
        std::cout << "File encrypted successfully as " << outputFile << "\n";
    else
        std::cout << "Encryption failed!\n";
}
