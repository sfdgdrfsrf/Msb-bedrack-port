#include "Permissions.hpp"
#include <android/log.h>
namespace msb::security { bool PermissionManager::require(Capability c,std::string_view op)const noexcept{if(allows(c))return true;__android_log_print(ANDROID_LOG_WARN,"MSB-Bedrock","Denied capability for %.*s",static_cast<int>(op.size()),op.data());return false;} }
