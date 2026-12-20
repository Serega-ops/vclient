#include "authenticator.h"
#include "errors.h"
#include <cryptopp/sha.h>
#include <cryptopp/osrng.h>
#include <cryptopp/hex.h>
#include <cryptopp/filters.h>
#include <fstream>
#include <sstream>
#include <cctype>

namespace CPP = CryptoPP;

Authenticator::Authenticator(const std::string& configPath) {
    std::ifstream file(configPath);
    if (!file.is_open())
        throw AuthError("Authenticator: cannot open config: " + configPath);
    std::string line;
    std::getline(file, line);
    auto pos = line.find(':');
    if (pos == std::string::npos)
        throw AuthError("Authenticator: bad config format: " + configPath);
    login    = line.substr(0, pos);
    password = line.substr(pos + 1);
    if (login.empty() || password.empty())
        throw AuthError("Authenticator: empty login or password");
}

std::string Authenticator::makeSalt() {
    CPP::byte salt[8];
    CPP::AutoSeededRandomPool prng;
    prng.GenerateBlock(salt, sizeof salt);
    std::string s;
    CPP::ArraySource(salt, sizeof salt, true,
        new CPP::HexEncoder(new CPP::StringSink(s)));
    while (s.size() < 16) s = "0" + s;  // дополнение слева нулями (п. 4.2.4 ТЗ)
    return s;
}

std::string Authenticator::makeHash(const std::string& salt16, const std::string& password) {
    std::string digest;
    CPP::SHA224 h;
    CPP::StringSource(salt16 + password, true,
        new CPP::HashFilter(h,
            new CPP::HexEncoder(new CPP::StringSink(digest), true)));
    return digest;
}

std::string Authenticator::buildMessage() const {
    std::string salt = makeSalt();
    std::string h = makeHash(salt, password);
    return login + salt + h;  // LOGIN ‖ SALT16 ‖ HASH
}
