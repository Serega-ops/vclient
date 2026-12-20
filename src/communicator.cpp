#include "communicator.h"
#include "errors.h"
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/time.h>
#include <cstring>
#include <cerrno>

namespace {
void chk(int rc, const char* fn) {
    if (rc == -1) throw NetworkError(std::string(fn) + ": " + std::strerror(errno));
}
}

Communicator::Communicator(const std::string& address, uint16_t port) {
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0)
        throw NetworkError(std::string("socket: ") + std::strerror(errno));

    struct timeval tv;
    tv.tv_sec = 180; tv.tv_usec = 0;
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));

    struct sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = inet_addr(address.c_str());

    int rc = ::connect(sock, reinterpret_cast<const sockaddr*>(&addr), sizeof(addr));
    if (rc == -1) {
        int e = errno;
        close();
        throw NetworkError(std::string("connect: ") + std::strerror(e));
    }
}

Communicator::~Communicator() {
    if (sock != -1) ::close(sock);
}

void Communicator::sendAll(const void* data, size_t size) {
    const char* p = (const char*)data;
    while (size > 0) {
        ssize_t n = ::send(sock, p, size, 0);
        chk((int)n, "send");
        p += n; size -= n;
    }
}

void Communicator::recvAll(void* data, size_t size) {
    char* p = (char*)data;
    while (size > 0) {
        ssize_t n = ::recv(sock, p, size, 0);
        chk((int)n, "recv");
        p += n; size -= n;
    }
}

void Communicator::sendText(const std::string& s) {
    sendAll(s.c_str(), s.length());
}

std::string Communicator::recvText() {
    std::string result;
    char buf[1024];
    while (true) {
        ssize_t n = ::recv(sock, buf, sizeof(buf) - 1, 0);
        chk((int)n, "recv");
        buf[n] = '\0';
        result += buf;
        if (result.find("OK") != std::string::npos ||
            result.find("ERR") != std::string::npos) break;
    }
    if (result.find("ERR") != std::string::npos) {
        close();
        throw AuthError("server rejected: " + result);
    }
    return result;
}

void Communicator::sendU32(uint32_t v) {
    sendAll(&v, sizeof(v));
}

uint32_t Communicator::recvU32() {
    uint32_t v;
    recvAll(&v, sizeof(v));
    return v;
}

void Communicator::sendDoubles(const std::vector<double>& v) {
    sendAll(v.data(), v.size() * sizeof(double));
}

double Communicator::recvDouble() {
    double v;
    recvAll(&v, sizeof(v));
    return v;
}

void Communicator::close() {
    if (sock != -1) { ::close(sock); sock = -1; }
}
