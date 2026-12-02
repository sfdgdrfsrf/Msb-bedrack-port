#pragma once
#include <cstdint>
#include <string_view>
namespace msb::security {
enum class Capability:std::uint8_t{ReadLocalPlayer,ReadWorldSnapshot,ClientVisual,LocalScriptExecution,MutateWorld,ExecuteOnServer,Admin};
class PermissionManager{public:bool allows(Capability c)const noexcept{switch(c){case Capability::ReadLocalPlayer:case Capability::ReadWorldSnapshot:case Capability::ClientVisual:case Capability::LocalScriptExecution:return true;default:return false;}}bool require(Capability c,std::string_view operation)const noexcept;};
}
