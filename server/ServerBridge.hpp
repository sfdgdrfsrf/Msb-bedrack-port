#pragma once
#include <cstdint>
#include <functional>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

namespace msb::server {
struct Request {
    std::uint32_t version{1};
    std::int64_t unixSeconds{};
    std::string nonce;
    std::string action;
    std::string payload;
    std::string macHex;
};

enum class Result { Accepted, BadVersion, BadTimestamp, BadNonce, Replay, BadMac, ActionDenied, PayloadTooLarge, AdapterRejected };

class AuthoritativeAdapter {
public:
    virtual ~AuthoritativeAdapter() = default;
    // Implement this on the trusted Bedrock Dedicated Server/plugin side.
    // The adapter must validate game-specific permissions and arguments again.
    virtual bool apply(const std::string& action, const std::string& payload) = 0;
};

class RequestVerifier {
public:
    explicit RequestVerifier(std::vector<std::uint8_t> sharedSecret,
                             std::int64_t clockSkewSeconds = 30);
    Result handle(const Request& request, std::int64_t nowSeconds,
                  AuthoritativeAdapter& adapter);
    static std::string signForClient(const Request& request,
                                     const std::vector<std::uint8_t>& sharedSecret);
private:
    std::string canonical(const Request& request) const;
    bool allowedAction(const std::string& action) const;
    std::vector<std::uint8_t> mSecret;
    std::int64_t mClockSkew;
    std::mutex mMutex;
    std::unordered_map<std::string, std::int64_t> mSeenNonces;
};
}
