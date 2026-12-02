#include "Lua51Runner.hpp"
extern "C" {
#include <lua.h>
#include <lauxlib.h>
#include <lualib.h>
}
#include <android/log.h>
#include <string>
#include <cstdlib>
#include <cstddef>
namespace {
int instructions=0;
struct LuaMemoryBudget{std::size_t bytes{};};
void* limitedAllocator(void*ud,void*ptr,std::size_t oldSize,std::size_t newSize){auto*b=static_cast<LuaMemoryBudget*>(ud);constexpr std::size_t limit=32*1024*1024;if(newSize==0){if(ptr){std::free(ptr);b->bytes=b->bytes>=oldSize?b->bytes-oldSize:0;}return nullptr;}const std::size_t actualOld=ptr?oldSize:0;if(newSize>actualOld&&b->bytes+(newSize-actualOld)>limit)return nullptr;void*next=std::realloc(ptr,newSize);if(next)b->bytes=b->bytes-actualOld+newSize;return next;}
void budgetHook(lua_State* L,lua_Debug*){instructions+=10000;if(instructions>2000000)luaL_error(L,"script instruction budget exceeded");}
void removeGlobal(lua_State*L,const char*n){lua_pushnil(L);lua_setglobal(L,n);}
int safePrint(lua_State*L){std::string line;for(int i=1;i<=lua_gettop(L);++i){if(i>1)line+="  ";const char*v=lua_tostring(L,i);line+=v?v:"nil";}__android_log_print(ANDROID_LOG_INFO,"MSB-Bedrock","[lua51] %s",line.c_str());return 0;}
}
namespace msb::lua51 {
bool execute(const std::string& source,const std::string& name){
 instructions=0;LuaMemoryBudget memory{};lua_State*L=lua_newstate(limitedAllocator,&memory);if(!L)return false;luaL_openlibs(L);
 removeGlobal(L,"io");removeGlobal(L,"os");removeGlobal(L,"debug");removeGlobal(L,"package");removeGlobal(L,"require");removeGlobal(L,"dofile");removeGlobal(L,"loadfile");lua_pushcfunction(L,safePrint);lua_setglobal(L,"print");
 lua_sethook(L,budgetHook,LUA_MASKCOUNT,10000);
 int status=luaL_loadbuffer(L,source.data(),source.size(),name.c_str());
 if(status==0)status=lua_pcall(L,0,0,0);
 if(status!=0){const char*e=lua_tostring(L,-1);__android_log_print(ANDROID_LOG_ERROR,"MSB-Bedrock","Lua 5.1 error: %s",e?e:"unknown");}
 lua_close(L);return status==0;
}
}
