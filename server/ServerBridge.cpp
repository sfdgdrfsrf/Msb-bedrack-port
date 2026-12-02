#include "ServerBridge.hpp"
#include <openssl/crypto.h>
#include <openssl/hmac.h>
#include <algorithm>
#include <array>
#include <iomanip>
#include <sstream>

namespace msb::server {
namespace {
constexpr std::size_t kMaxPayload = 16 * 1024;
constexpr std::size_t kMaxNonce = 96;
std::string hex(const unsigned char* bytes, unsigned int length) {
    std::ostringstream out;
    out << std::hex << std::setfill('0');
    for (unsigned int i = 0; i < length; ++i) out << std::setw(2) << static_cast<unsigned>(bytes[i]);
    return out.str();
}
std::string hmacSha256(const std::string& data, const std::vector<std::uint8_t>& key) {
    std::array<unsigned char, EVP_MAX_MD_SIZE> digest{};
    unsigned int length = 0;
    if (!HMAC(EVP_sha256(), key.data(), static_cast<int>(key.size()),
              reinterpret_cast<const unsigned char*>(data.data()), data.size(),
              digest.data(), &length)) return {};
    return hex(digest.data(), length);
}
bool constantTimeEqual(const std::string& a, const std::string& b) {
    if (a.size() != b.size()) return false;
    return CRYPTO_memcmp(a.data(), b.data(), a.size()) == 0;
}
}
RequestVerifier::RequestVerifier(std::vector<std::uint8_t> secret, std::int64_t skew)
    : mSecret(std::move(secret)), mClockSkew(std::max<std::int64_t>(1, skew)) {}
std::string RequestVerifier::canonical(const Request& r) const {
    return std::to_string(r.version) + "\n" + std::to_string(r.unixSeconds) + "\n" +
           r.nonce + "\n" + r.action + "\n" + r.payload;
}
std::string RequestVerifier::signForClient(const Request& r, const std::vector<std::uint8_t>& key) {
    RequestVerifier verifier(key);
    return hmacSha256(verifier.canonical(r), key);
}
bool RequestVerifier::allowedAction(const std::string& action) const {
    // Narrow command surface. No Lua source, eval, shell, file, or arbitrary RPC.
    return action == "world.set_block" || action == "world.spawn_entity" ||
           action == "player.set_health" || action == "player.teleport";
}
Result RequestVerifier::handle(const Request& r, std::int64_t now, AuthoritativeAdapter& adapter) {
    if (mSecret.size() < 32) return Result::BadMac;
    if (r.version != 1) return Result::BadVersion;
    if (r.nonce.empty() || r.nonce.size() > kMaxNonce) return Result::BadNonce;
    if (r.payload.size() > kMaxPayload) return Result::PayloadTooLarge;
    if (r.unixSeconds > now + mClockSkew || r.unixSeconds < now - mClockSkew) return Result::BadTimestamp;
    if (!allowedAction(r.action)) return Result::ActionDenied;
    const auto expected = hmacSha256(canonical(r), mSecret);
    if (expected.empty() || !constantTimeEqual(expected, r.macHex)) return Result::BadMac;

    {
        std::lock_guard<std::mutex> lock(mMutex);
        for (auto it = mSeenNonces.begin(); it != mSeenNonces.end();) {
            if (it->second < now - mClockSkew) it = mSeenNonces.erase(it); else ++it;
        }
        if (mSeenNonces.find(r.nonce) != mSeenNonces.end()) return Result::Replay;
        mSeenNonces.emplace(r.nonce, r.unixSeconds);
    }
    return adapter.apply(r.action, r.payload) ? Result::Accepted : Result::AdapterRejected;
}
}
