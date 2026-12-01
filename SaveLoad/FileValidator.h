#pragma once

#include <string>

class FileValidator {
public:
    static const char* kSignature;
    static const int kVersion;

    static bool validate(const std::string& filename);
    static bool validateSignature(const std::string& signature);
    static bool validateVersion(int version);
    static unsigned int computeXorChecksum(const std::string& data);
};
