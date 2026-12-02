#include "LocalWorldAuthority.hpp"

#include <cmath>
#include <cctype>

namespace msb::bedrock {
namespace {
bool validCoordinate(float value) {
    return std::isfinite(value) && value >= -30000000.0f && value <= 30000000.0f;
}
bool validBlockIdentifier(std::string_view value) {
    if (value.empty() || value.size() > 128) return false;
    for (unsigned char c : value) {
        if (!(std::isalnum(c) || c == '_' || c == '-' || c == ':' || c == '.')) return false;
    }
    return value.find(':') != std::string_view::npos;
}
bool validEntityIdentifier(std::string_view value) {
    if (value.empty() || value.size() > 128) return false;
    for (unsigned char c : value) {
        if (!(std::isalnum(c) || c == '_' || c == '-' || c == ':' || c == '.')) return false;
    }
    return value.find(':') != std::string_view::npos;
}
MutationResult fail(MutationStatus status, const char* message) {
    return {status, message};
}
}
LocalWorldAuthority::LocalWorldAuthority(LocalWorldBackend* backend) noexcept : mBackend(backend) {}
void LocalWorldAuthority::setOwnedWorldAuthorized(bool authorized) noexcept { mOwnedWorldAuthorized = authorized; }
bool LocalWorldAuthority::available() const noexcept { return mBackend != nullptr && mOwnedWorldAuthorized; }

MutationResult LocalWorldAuthority::setBlock(const BlockPosition& pos, std::string_view id) const {
    if (!mOwnedWorldAuthorized) return fail(MutationStatus::WorldNotAuthorized, "Local owned-world permission is not enabled");
    if (!mBackend) return fail(MutationStatus::BackendUnavailable, "No version-matched local Bedrock mutation backend is installed");
    if (pos.y < -2048 || pos.y > 2048 || !validBlockIdentifier(id))
        return fail(MutationStatus::InvalidArgument, "Invalid block position or namespaced block identifier");
    return mBackend->setBlock(pos, id) ? MutationResult{MutationStatus::Applied, "Block updated in local world"}
                                       : fail(MutationStatus::Rejected, "Bedrock backend rejected block update");
}

MutationResult LocalWorldAuthority::spawnEntity(const SpawnRequest& request) const {
    if (!mOwnedWorldAuthorized) return fail(MutationStatus::WorldNotAuthorized, "Local owned-world permission is not enabled");
    if (!mBackend) return fail(MutationStatus::BackendUnavailable, "No version-matched local Bedrock mutation backend is installed");
    if (!validEntityIdentifier(request.identifier) || !validCoordinate(request.x) ||
        !validCoordinate(request.y) || !validCoordinate(request.z))
        return fail(MutationStatus::InvalidArgument, "Invalid namespaced entity identifier or coordinates");
    return mBackend->spawnEntity(request) ? MutationResult{MutationStatus::Applied, "Entity spawned in local world"}
                                          : fail(MutationStatus::Rejected, "Bedrock backend rejected entity spawn");
}

MutationResult LocalWorldAuthority::teleportLocalPlayer(float x, float y, float z) const {
    if (!mOwnedWorldAuthorized) return fail(MutationStatus::WorldNotAuthorized, "Local owned-world permission is not enabled");
    if (!mBackend) return fail(MutationStatus::BackendUnavailable, "No version-matched local Bedrock mutation backend is installed");
    if (!validCoordinate(x) || !validCoordinate(y) || !validCoordinate(z))
        return fail(MutationStatus::InvalidArgument, "Invalid teleport coordinates");
    return mBackend->teleportLocalPlayer(x, y, z) ? MutationResult{MutationStatus::Applied, "Local player teleported"}
                                                   : fail(MutationStatus::Rejected, "Bedrock backend rejected teleport");
}
}
