#pragma once
#include <string>
namespace msb::bedrock { struct PlayerSnapshot{std::string name{"LocalPlayer"};float x{},y{},z{},yaw{},pitch{};bool available{false};};class BedrockAdapter{public:bool start();void stop();PlayerSnapshot localPlayer()const;private:void update(void* player);PlayerSnapshot mSnapshot;const void* mApi{};unsigned long long mSubscription{};}; }
