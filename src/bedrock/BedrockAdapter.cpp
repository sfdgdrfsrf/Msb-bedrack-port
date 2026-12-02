#include "BedrockAdapter.hpp"
#include <bedrocktools/Api.hpp>
#include <bedrocktools/events/Event.hpp>
#include <bedrocktools/events/LocalPlayerTickEvent.hpp>
#include <bedrocktools/sdk/world/Actor.hpp>
#include <mutex>
namespace msb::bedrock { namespace{std::mutex gMutex;PlayerSnapshot gPlayer;}
bool BedrockAdapter::start(){auto* api=bedrocktools::api::find();if(!bedrocktools::api::compatible(api)||!api->subscribe)return false;mApi=api;mSubscription=api->subscribe(bedrocktools::events::EventType::LocalPlayerTick,bedrocktools::events::EventPriority::Normal,[](bedrocktools::events::EventType,void* payload,void* user){auto* self=static_cast<BedrockAdapter*>(user);if(!self||!payload)return;self->update(static_cast<bedrocktools::events::LocalPlayerTickEvent*>(payload)->player);},this);return mSubscription!=0;}
void BedrockAdapter::stop(){auto* api=static_cast<const bedrocktools::api::ApiV1*>(mApi);if(api&&api->unsubscribe&&mSubscription)api->unsubscribe(mSubscription);mSubscription=0;mApi=nullptr;}
void BedrockAdapter::update(void* raw){auto* p=static_cast<bedrocktools::sdk::Player*>(raw);if(!p)return;auto pos=p->position();auto rot=p->rotation();std::lock_guard lock(gMutex);gPlayer.name=p->name();gPlayer.x=pos.x;gPlayer.y=pos.y;gPlayer.z=pos.z;gPlayer.yaw=rot.x;gPlayer.pitch=rot.y;gPlayer.available=true;}
PlayerSnapshot BedrockAdapter::localPlayer()const{std::lock_guard lock(gMutex);return gPlayer;}}
