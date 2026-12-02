#pragma once
#include <pl/Mod.hpp>
#include "bedrock/BedrockAdapter.hpp"
#include "security/Permissions.hpp"
#include <filesystem>
#include <mutex>
#include <string>
namespace msb {
class Runtime {
public:
 static Runtime& instance();
 bool load(pl::mod::ModContext& context);
 bool enable(pl::mod::ModContext& context);
 bool disable(pl::mod::ModContext& context);
 bool unload(pl::mod::ModContext& context);
private:
 bool runScripts();
 bool runSource(const std::string& source,const std::string& label);
 void stopScripts();
 void publishConsole(const std::string& line);
 std::filesystem::path mScriptsDir;
 std::string mModId;
 std::string mEditorSource{"print(\"Hello from the MSB in-game Luau editor!\")\nlocal p = Instance.new(\"Part\")\np.Name = \"LocalScriptObject\"\np.Parent = workspace\nprint(Vector3.new(3,4,0).Magnitude)"};
 std::mutex mMutex;
 bool mLoaded{false},mEnabled{false};
 bedrock::BedrockAdapter mBedrock;
 security::PermissionManager mPermissions;
};
}
