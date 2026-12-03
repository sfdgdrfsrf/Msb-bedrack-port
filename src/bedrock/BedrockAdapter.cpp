#include "BedrockAdapter.hpp"
#include <bedrocktools/Api.hpp>
#include <bedrocktools/events/Event.hpp>
#include <bedrocktools/events/LocalPlayerTickEvent.hpp>
#include <bedrocktools/memory/Signatures.hpp>
#include <bedrocktools/sdk/world/Actor.hpp>
#include <algorithm>
#include <cstdint>
#include <vector>
#include <utility>

namespace msb::bedrock {
bool BedrockAdapter::start(){
 // Keep an existing subscription; start() is also used as a safe reconnect
 // probe because BedrockTools may load after this mod.
 if(mApi&&mSubscription)return true;
 auto* api=bedrocktools::api::find();
 if(!bedrocktools::api::compatible(api)||!api->subscribe)return false;
 mApi=api;
 mSubscription=api->subscribe(bedrocktools::events::EventType::LocalPlayerTick,
  bedrocktools::events::EventPriority::Normal,
  [](bedrocktools::events::EventType,void* payload,void* user){
   auto*self=static_cast<BedrockAdapter*>(user);if(!self||!payload)return;
   self->update(static_cast<bedrocktools::events::LocalPlayerTickEvent*>(payload)->player);
  },this);
 return mSubscription!=0;
}
void BedrockAdapter::stop(){
 auto*api=static_cast<const bedrocktools::api::ApiV1*>(mApi);
 if(api&&api->unsubscribe&&mSubscription)api->unsubscribe(mSubscription);
 mSubscription=0;mApi=nullptr;
 std::lock_guard lock(mMutex);mEntities.clear();mSnapshot.available=false;
}
void BedrockAdapter::update(void* raw){
 auto*player=static_cast<bedrocktools::sdk::Player*>(raw);if(!player)return;
 const auto pos=player->position();const auto rot=player->rotation();
 PlayerSnapshot local;local.name=player->name();local.x=pos.x;local.y=pos.y;local.z=pos.z;local.yaw=rot.x;local.pitch=rot.y;local.available=true;
 std::vector<rbx::EntityData> entities;
 // The SDK exposes the signature resolver and actor-manager list function.
 // Refresh the potentially large list every 20 ticks; local player is refreshed each tick.
 if((++mTicks%20)==0){
  auto*api=static_cast<const bedrocktools::api::ApiV1*>(mApi);
  if(api&&api->resolveSignature){
   using ActorListFn=std::vector<void*>(*)(void*);
   using IsPlayerFn=bool(*)(void*);
   using NameTagFn=std::string(*)(void*);
   const auto listAddress=api->resolveSignature(static_cast<std::uint16_t>(bedrocktools::memory::SignatureId::ActorManagerList));
   const auto playerAddress=api->resolveSignature(static_cast<std::uint16_t>(bedrocktools::memory::SignatureId::ActorIsPlayer));
   const auto nameAddress=api->resolveSignature(static_cast<std::uint16_t>(bedrocktools::memory::SignatureId::ActorGetNameTag));
   auto*level=player->level();void*manager=level?level->actorManager():nullptr;
   if(listAddress&&manager){
    auto list=reinterpret_cast<ActorListFn>(listAddress)(manager);
    auto isPlayer=playerAddress?reinterpret_cast<IsPlayerFn>(playerAddress):nullptr;
    auto getName=nameAddress?reinterpret_cast<NameTagFn>(nameAddress):nullptr;
    entities.reserve(std::min<std::size_t>(list.size(),512));
    for(void*rawActor:list){
     if(!rawActor||entities.size()>=512)continue;
     auto*actor=static_cast<bedrocktools::sdk::Actor*>(rawActor);
     const bool isP=isPlayer?isPlayer(rawActor):false;
     std::string name=getName?getName(rawActor):std::string{};
     if(name.empty()&&isP)name=static_cast<bedrocktools::sdk::Player*>(rawActor)->name();
     if(name.empty())name=isP?"Player":"Entity";
     const auto p=actor->position();const auto r=actor->rotation();
     entities.push_back({std::move(name),isP,p.x,p.y,p.z,r.x,r.y});
    }
   }
  }
  std::lock_guard lock(mMutex);mEntities=std::move(entities);mSnapshot=std::move(local);
 }else{
  std::lock_guard lock(mMutex);mSnapshot=std::move(local);
 }
}
PlayerSnapshot BedrockAdapter::localPlayer()const{std::lock_guard lock(mMutex);return mSnapshot;}
std::vector<rbx::EntityData> BedrockAdapter::worldEntities()const{std::lock_guard lock(mMutex);return mEntities;}
}
