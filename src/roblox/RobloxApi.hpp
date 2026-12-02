#pragma once
#include <lua.h>
namespace msb::rbx { void registerApi(lua_State* state); void updateLocalPlayer(lua_State* state,const char* name,float x,float y,float z,float yaw,float pitch); }
