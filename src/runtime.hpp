#pragma once

#include <pl/Mod.hpp>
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
    void stopScripts();
    std::filesystem::path mScriptsDir;
    std::string mModId;
    std::mutex mMutex;
    bool mLoaded{false};
    bool mEnabled{false};
};
}
