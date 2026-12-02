#pragma once
#include <lua.h>
#include <string>
#include <vector>
namespace msb::rbx {
struct EntityData { std::string name; bool player{}; float x{},y{},z{},yaw{},pitch{}; };
void registerApi(lua_State* state);
void updateLocalPlayer(lua_State* state,const char* name,float x,float y,float z,float yaw,float pitch);
void updateWorldEntities(lua_State* state,const std::vector<EntityData>& entities);
}
