#include "runtime.hpp"
#include "roblox/RobloxApi.hpp"
#include "lua51/Lua51Runner.hpp"
#include <pl/ModMenu.hpp>
#include <lua.h>
#include <lualib.h>
#include <luacode.h>
#include <android/log.h>
#include <algorithm>
#include <cstdlib>
#include <cstdint>
#include <fstream>
#include <string>
#include <vector>
namespace msb {
namespace {
constexpr const char* kTag="MSB-Bedrock";
constexpr std::size_t kMaxScriptBytes=1024*1024;
struct VmBudget{std::size_t bytes{};std::size_t safepoints{};};
void* limitedAllocator(void* ud,void* ptr,std::size_t oldSize,std::size_t newSize){
 auto* b=static_cast<VmBudget*>(ud);constexpr std::size_t limit=64*1024*1024;
 if(newSize==0){if(ptr){std::free(ptr);b->bytes=b->bytes>=oldSize?b->bytes-oldSize:0;}return nullptr;}
 const std::size_t actualOld=ptr?oldSize:0;if(newSize>actualOld&&b->bytes+(newSize-actualOld)>limit)return nullptr;
 void* next=std::realloc(ptr,newSize);if(next)b->bytes=b->bytes-actualOld+newSize;return next;
}
void vmInterrupt(lua_State* L,int){
 auto* b=static_cast<VmBudget*>(lua_callbacks(L)->userdata);
 if(b&&++b->safepoints>100000)luaL_error(L,"Luau instruction/safepoint budget exceeded");
}
void logInfo(const std::string&s){__android_log_print(ANDROID_LOG_INFO,kTag,"%s",s.c_str());}
void logError(const std::string&s){__android_log_print(ANDROID_LOG_ERROR,kTag,"%s",s.c_str());}
int safePrint(lua_State*L){std::string line;for(int i=1;i<=lua_gettop(L);++i){if(i>1)line+="  ";const char*v=lua_tostring(L,i);line+=v?v:luaL_typename(L,i);}logInfo("[script] "+line);return 0;}
void removeGlobal(lua_State*L,const char*n){lua_pushnil(L);lua_setglobal(L,n);}
bool executeLuau(const std::string&source,const std::string&label,const bedrock::PlayerSnapshot&player,const std::vector<rbx::EntityData>&entities){
 VmBudget budget{};lua_State*L=lua_newstate(limitedAllocator,&budget);if(!L){logError("Luau VM allocation failed (64 MiB limit)");return false;}lua_callbacks(L)->userdata=&budget;lua_callbacks(L)->interrupt=vmInterrupt;
 luaL_openlibs(L);
 removeGlobal(L,"io");removeGlobal(L,"os");removeGlobal(L,"debug");removeGlobal(L,"package");removeGlobal(L,"require");removeGlobal(L,"dofile");removeGlobal(L,"loadfile");removeGlobal(L,"loadstring");removeGlobal(L,"collectgarbage");
 lua_pushcfunction(L,safePrint,"print");lua_setglobal(L,"print");
 rbx::registerApi(L);
 rbx::updateLocalPlayer(L,player.available?player.name.c_str():"LocalPlayer",player.x,player.y,player.z,player.yaw,player.pitch);
 rbx::updateWorldEntities(L,entities);
 luaL_sandbox(L);
 std::size_t bytecodeSize=0;char*bytecode=luau_compile(source.data(),source.size(),nullptr,&bytecodeSize);
 if(!bytecode||!bytecodeSize){logError("Luau compile failed: "+label);std::free(bytecode);lua_close(L);return false;}
 int loaded=luau_load(L,label.c_str(),bytecode,bytecodeSize,0);std::free(bytecode);
 if(loaded!=0){const char*e=lua_tostring(L,-1);logError("Luau load error: "+std::string(e?e:"unknown"));lua_close(L);return false;}
 int result=lua_pcall(L,0,0,0);if(result!=0){const char*e=lua_tostring(L,-1);logError("Luau runtime error: "+std::string(e?e:"unknown"));}
 lua_close(L);return result==0;
}
}
Runtime& Runtime::instance(){static Runtime r;return r;}
void Runtime::publishConsole(const std::string&line){
 logInfo(line);
 std::vector<pl::modmenu::DrawCommand> draw;
 pl::modmenu::DrawCommand title{};title.type=pl::modmenu::DrawCommandType::Text;title.x=20;title.y=80;title.size=18;title.color=0xFFFFFFFF;title.text="MSB Bedrock | "+line;draw.push_back(title);
 pl::modmenu::submitDrawCommands("runtime",draw);
}
bool Runtime::load(pl::mod::ModContext&context){
 std::lock_guard lock(mMutex);mModId=context.id();mScriptsDir=context.dataDir()/"scripts";
 std::error_code ec;std::filesystem::create_directories(mScriptsDir,ec);
 if(ec){context.logger().error("Cannot create scripts directory: {}",ec.message());return false;}
 const bool adapterReady=mBedrock.start();
 pl::modmenu::ModuleBuilder("runtime","MSB Runtime")
  .description("Roblox-style Luau runtime, editor, and local-player adapter.")
  .modId(mModId).defaultEnabled(false)
  .config("editor_source","Luau editor",pl::modmenu::ConfigType::Text,mEditorSource)
  .onConfigChanged([this](std::string_view,std::string_view key,std::string_view value){if(key=="editor_source"){std::lock_guard g(mMutex);mEditorSource=std::string(value);}})
  .onToggle([this](std::string_view,bool enabled){std::lock_guard g(mMutex);mEnabled=enabled;if(enabled){publishConsole("Runtime enabled");runScripts();}else{stopScripts();publishConsole("Runtime disabled");}})
  .registerModule();
 pl::modmenu::ButtonBuilder("run_editor","Run Luau editor")
  .moduleId("runtime").modId(mModId).label("Run Luau").behavior(pl::modmenu::ButtonBehavior::Click)
  .onEvent([this](std::string_view,pl::modmenu::ButtonEvent event,float){if(event!=pl::modmenu::ButtonEvent::Click)return;std::lock_guard g(mMutex);if(!mPermissions.require(security::Capability::LocalScriptExecution,"run editor source"))return;runSource(mEditorSource,"in-game editor");})
  .registerButton();
 mLoaded=true;context.logger().info("MSB Bedrock ready. Scripts: {}. BedrockTools adapter: {}",mScriptsDir.string(),adapterReady?"connected":"not detected");
 return true;
}
bool Runtime::runSource(const std::string&source,const std::string&label){
 if(!mPermissions.require(security::Capability::LocalScriptExecution,label))return false;
 auto player=mBedrock.localPlayer();auto entities=mBedrock.worldEntities();const bool ok=executeLuau(source,label,player,entities);
 publishConsole(std::string(ok?"OK: ":"ERROR: ")+label+(player.available?" | player adapter active":" | BedrockTools adapter unavailable"));return ok;
}
bool Runtime::runScripts(){
 std::error_code ec;if(!std::filesystem::exists(mScriptsDir,ec))std::filesystem::create_directories(mScriptsDir,ec);
 if(ec){logError("Script directory unavailable: "+ec.message());return false;}
 std::vector<std::filesystem::path> files;
 for(const auto&e:std::filesystem::directory_iterator(mScriptsDir,ec)){if(ec)break;if(!e.is_regular_file())continue;auto ext=e.path().extension().string();if(ext==".lua"||ext==".luau"||ext==".lua51")files.push_back(e.path());}
 std::sort(files.begin(),files.end());bool ok=true;
 for(const auto&p:files){std::ifstream in(p,std::ios::binary);if(!in){ok=false;continue;}in.seekg(0,std::ios::end);auto len=in.tellg();if(len<0||static_cast<std::uint64_t>(len)>kMaxScriptBytes){logError("Script too large: "+p.filename().string());ok=false;continue;}in.seekg(0);std::string src(static_cast<std::size_t>(len),'\0');if(!src.empty())in.read(src.data(),static_cast<std::streamsize>(src.size()));if(p.extension()==".lua51"){const bool luaOk=mPermissions.require(security::Capability::LocalScriptExecution,p.filename().string())&&lua51::execute(src,p.filename().string());publishConsole(std::string(luaOk?"OK: ":"ERROR: ")+"Lua 5.1 "+p.filename().string());ok=luaOk&&ok;}else{ok=runSource(src,p.filename().string())&&ok;}}
 if(files.empty())publishConsole("No scripts found. Open MSB Runtime and edit Luau editor source.");return ok;
}
bool Runtime::enable(pl::mod::ModContext&c){std::lock_guard l(mMutex);if(!mLoaded)return false;mEnabled=true;c.logger().info("MSB Runtime enabled");return runScripts();}
void Runtime::stopScripts(){/* Scripts execute to completion in isolated VMs; persistent event callbacks are not implemented yet. */}
bool Runtime::disable(pl::mod::ModContext&c){std::lock_guard l(mMutex);mEnabled=false;stopScripts();c.logger().info("MSB Runtime disabled");return true;}
bool Runtime::unload(pl::mod::ModContext&c){std::lock_guard l(mMutex);mEnabled=false;stopScripts();mBedrock.stop();pl::modmenu::unregisterButton("run_editor");pl::modmenu::unregisterModule("runtime");mLoaded=false;c.logger().info("MSB Bedrock unloaded");return true;}
}
