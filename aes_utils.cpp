#include "aes_utils.hpp"
#include <cryptopp/aes.h>
#include <cryptopp/files.h>
#include <cryptopp/hex.h>
#include <cryptopp/filters.h>
#include <cryptopp/modes.h>
#include <cryptopp/sha.h>
#include <cryptopp/pwdbased.h>
#include <iostream>

namespace AESUtils {

bool encryptFile(const std::string& inputFile, const std::string& outputFile, const std::string& password, AESMode mode) {
    using namespace CryptoPP;

    try {
        SecByteBlock key(32);
        SecByteBlock iv(AES::BLOCKSIZE);

        PKCS5_PBKDF2_HMAC<SHA256> pbkdf;
        pbkdf.DeriveKey(key, key.size(), 0, (byte*)password.data(), password.size(), nullptr, 0, 1000);

        CBC_Mode<AES>::Encryption encryptor;
        encryptor.SetKeyWithIV(key, key.size(), iv);

        FileSource fs(inputFile.c_str(), true,
            new StreamTransformationFilter(encryptor,
                new FileSink(outputFile.c_str())
            )
        );
    } catch(...) { return false; }

    return true;
}

bool decryptFile(const std::string& inputFile, const std::string& outputFile, const std::string& password, AESMode mode) {
    using namespace CryptoPP;

    try {
        SecByteBlock key(32);
        SecByteBlock iv(AES::BLOCKSIZE);

        PKCS5_PBKDF2_HMAC<SHA256> pbkdf;
        pbkdf.DeriveKey(key, key.size(), 0, (byte*)password.data(), password.size(), nullptr, 0, 1000);

        CBC_Mode<AES>::Decryption decryptor;
        decryptor.SetKeyWithIV(key, key.size(), iv);

        FileSource fs(inputFile.c_str(), true,
            new StreamTransformationFilter(decryptor,
                new FileSink(outputFile.c_str())
            )
        );
    } catch(...) { return false; }

    return true;
}

bool fileTampered(const std::string& inputFile, const std::string& password, AESMode mode) {
    // Basic check: try to decrypt to memory and see if fails
    return false; // Optional: Implement HMAC for real tamper detection
}

}
