#include "LocalWorldAuthority.hpp"
#include <cassert>
#include <string>

using namespace msb::bedrock;

class FakeBackend final : public LocalWorldBackend {
public:
    bool setBlock(const BlockPosition&, std::string_view id) override { lastBlock = std::string(id); return true; }
    bool spawnEntity(const SpawnRequest& r) override { lastEntity = r.identifier; return true; }
    bool teleportLocalPlayer(float, float, float) override { teleported = true; return true; }
    std::string lastBlock, lastEntity;
    bool teleported{false};
};

int main() {
    FakeBackend backend;
    LocalWorldAuthority authority(&backend);

    assert(!authority.available());
    assert(authority.setBlock({0, 64, 0}, "minecraft:stone").status == MutationStatus::WorldNotAuthorized);
    authority.setOwnedWorldAuthorized(true);
    assert(authority.available());
    assert(authority.setBlock({0, 64, 0}, "minecraft:stone"));
    assert(backend.lastBlock == "minecraft:stone");
    assert(authority.spawnEntity({"minecraft:pig", 1, 64, 1}));
    assert(backend.lastEntity == "minecraft:pig");
    assert(authority.teleportLocalPlayer(0, 80, 0));
    assert(backend.teleported);

    assert(authority.setBlock({0, 64, 0}, "stone").status == MutationStatus::InvalidArgument);
    assert(authority.spawnEntity({"minecraft:pig; arbitrary", 0, 0, 0}).status == MutationStatus::InvalidArgument);
    assert(authority.teleportLocalPlayer(1.0e30f, 0, 0).status == MutationStatus::InvalidArgument);

    LocalWorldAuthority missingBackend;
    missingBackend.setOwnedWorldAuthorized(true);
    assert(missingBackend.setBlock({0, 64, 0}, "minecraft:stone").status == MutationStatus::BackendUnavailable);
    return 0;
}
