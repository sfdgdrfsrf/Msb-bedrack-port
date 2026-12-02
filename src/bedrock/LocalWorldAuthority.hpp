#pragma once

#include <cstdint>
#include <string>
#include <string_view>

namespace msb::bedrock {

struct BlockPosition {
    std::int32_t x{}, y{}, z{};
};

struct SpawnRequest {
    std::string identifier;
    float x{}, y{}, z{};
};

enum class MutationStatus {
    Applied,
    BackendUnavailable,
    WorldNotAuthorized,
    InvalidArgument,
    Rejected
};

struct MutationResult {
    MutationStatus status{MutationStatus::BackendUnavailable};
    std::string message;
    explicit operator bool() const noexcept { return status == MutationStatus::Applied; }
};

// Implemented only by a version-matched, documented local Bedrock engine adapter.
// Do not implement this with guessed offsets or by writing arbitrary engine memory.
class LocalWorldBackend {
public:
    virtual ~LocalWorldBackend() = default;
    virtual bool setBlock(const BlockPosition&, std::string_view blockIdentifier) = 0;
    virtual bool spawnEntity(const SpawnRequest&) = 0;
    virtual bool teleportLocalPlayer(float x, float y, float z) = 0;
};

class LocalWorldAuthority {
public:
    explicit LocalWorldAuthority(LocalWorldBackend* backend = nullptr) noexcept;
    void setOwnedWorldAuthorized(bool authorized) noexcept;
    bool available() const noexcept;

    MutationResult setBlock(const BlockPosition&, std::string_view blockIdentifier) const;
    MutationResult spawnEntity(const SpawnRequest&) const;
    MutationResult teleportLocalPlayer(float x, float y, float z) const;

private:
    LocalWorldBackend* mBackend;
    bool mOwnedWorldAuthorized{false};
};

}
