#pragma once
#include "roblox/RobloxApi.hpp"
#include <mutex>
#include <string>
#include <vector>
namespace msb::bedrock {
struct PlayerSnapshot { std::string name{"LocalPlayer"}; float x{},y{},z{},yaw{},pitch{}; bool available{false}; };
class BedrockAdapter {
public:
 bool start();
 void stop();
 PlayerSnapshot localPlayer() const;
 std::vector<rbx::EntityData> worldEntities() const;
private:
 void update(void* player);
 mutable std::mutex mMutex;
 PlayerSnapshot mSnapshot;
 std::vector<rbx::EntityData> mEntities;
 const void* mApi{};
 unsigned long long mSubscription{};
 unsigned int mTicks{};
};
}
