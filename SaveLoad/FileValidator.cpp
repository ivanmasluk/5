#include "FileValidator.h"
#include <fstream>
#include <iostream>
#include <sstream>

const char* FileValidator::kSignature = "GAME_SAVE_V1";
const int FileValidator::kVersion = 1;

unsigned int FileValidator::computeXorChecksum(const std::string& data) {
    unsigned int sum = 0;
    for (unsigned char ch : data) {
        sum ^= static_cast<unsigned int>(ch);
        sum = (sum << 1) | (sum >> 31);
    }
    return sum;
}

bool FileValidator::validateSignature(const std::string& signature) {
    return signature == kSignature;
}

bool FileValidator::validateVersion(int version) {
    return version == kVersion;
}

bool FileValidator::validate(const std::string& filename) {
    std::ifstream in(filename);
    if (!in.is_open()) {
        std::cerr << "[FileValidator] Не удалось открыть файл: " << filename << "\n";
        return false;
    }

    std::string signature;
    int version = 0;
    if (!(in >> signature >> version)) {
        std::cerr << "[FileValidator] Не удалось прочитать сигнатуру/версию\n";
        return false;
    }

    if (!validateSignature(signature)) {
        std::cerr << "[FileValidator] Неверная сигнатура\n";
        return false;
    }

    if (!validateVersion(version)) {
        std::cerr << "[FileValidator] Неверная версия формата\n";
        return false;
    }

    std::string marker;
    if (!(in >> marker) || marker != "BODY") {
        std::cerr << "[FileValidator] Нет маркера BODY\n";
        return false;
    }

    std::ostringstream bodyStream;
    std::string line;
    std::getline(in, line);
    while (std::getline(in, line)) {
        if (line.rfind("CHECKSUM ", 0) == 0) {
            unsigned int fileSum = 0;
            std::istringstream cs(line.substr(9));
            if (!(cs >> fileSum)) {
                std::cerr << "[FileValidator] Не удалось прочитать checksum\n";
                return false;
            }
            const std::string body = bodyStream.str();
            const unsigned int calc = computeXorChecksum(body);
            if (calc != fileSum) {
                std::cerr << "[FileValidator] Контрольная сумма не совпадает\n";
                return false;
            }
            return true;
        }
        bodyStream << line << '\n';
    }

    std::cerr << "[FileValidator] CHECKSUM не найден\n";
    return false;
}
