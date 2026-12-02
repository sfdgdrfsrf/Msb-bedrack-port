#include "runtime.hpp"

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
constexpr const char* kTag = "MSB-Bedrock";
constexpr std::size_t kMaxScriptBytes = 1024 * 1024;

void logInfo(const std::string& text) {
    __android_log_print(ANDROID_LOG_INFO, kTag, "%s", text.c_str());
}
void logError(const std::string& text) {
    __android_log_print(ANDROID_LOG_ERROR, kTag, "%s", text.c_str());
}

int safePrint(lua_State* state) {
    const int count = lua_gettop(state);
    std::string line;
    for (int i = 1; i <= count; ++i) {
        if (i > 1) line += "\t";
        const char* value = lua_tostring(state, i);
        line += value ? value : luaL_typename(state, i);
    }
    logInfo("[script] " + line);
    return 0;
}

void removeGlobal(lua_State* state, const char* name) {
    lua_pushnil(state);
    lua_setglobal(state, name);
}

bool executeScript(const std::filesystem::path& path) {
    std::ifstream input(path, std::ios::binary);
    if (!input) {
        logError("Cannot open script: " + path.string());
        return false;
    }
    input.seekg(0, std::ios::end);
    const auto length = input.tellg();
    if (length < 0 || static_cast<std::uint64_t>(length) > kMaxScriptBytes) {
        logError("Script exceeds 1 MiB limit: " + path.filename().string());
        return false;
    }
    input.seekg(0, std::ios::beg);
    std::string source(static_cast<std::size_t>(length), '\0');
    if (!source.empty()) input.read(source.data(), static_cast<std::streamsize>(source.size()));

    lua_State* state = luaL_newstate();
    if (!state) {
        logError("Could not allocate Luau VM");
        return false;
    }

    // Open standard Luau libraries, then remove host capabilities.
    // No filesystem, process, package loader, or debug library is exposed.
    luaL_openlibs(state);
    removeGlobal(state, "io");
    removeGlobal(state, "os");
    removeGlobal(state, "debug");
    removeGlobal(state, "package");
    removeGlobal(state, "require");
    removeGlobal(state, "dofile");
    removeGlobal(state, "loadfile");
    removeGlobal(state, "loadstring");
    removeGlobal(state, "collectgarbage");
    lua_pushcfunction(state, safePrint);
    lua_setglobal(state, "print");
    luaL_sandbox(state);

    std::size_t bytecodeSize = 0;
    char* bytecode = luau_compile(source.data(), source.size(), nullptr, &bytecodeSize);
    if (!bytecode || bytecodeSize == 0) {
        logError("Luau compilation failed: " + path.filename().string());
        std::free(bytecode);
        lua_close(state);
        return false;
    }

    const int loadResult = luau_load(state, path.filename().string().c_str(), bytecode, bytecodeSize, 0);
    std::free(bytecode);
    if (loadResult != 0) {
        const char* error = lua_tostring(state, -1);
        logError("Luau load failed (" + path.filename().string() + "): " + (error ? error : "unknown error"));
        lua_close(state);
        return false;
    }

    const int callResult = lua_pcall(state, 0, 0, 0);
    if (callResult != 0) {
        const char* error = lua_tostring(state, -1);
        logError("Script error (" + path.filename().string() + "): " + (error ? error : "unknown error"));
    } else {
        logInfo("Executed " + path.filename().string());
    }
    lua_close(state);
    return callResult == 0;
}
}

Runtime& Runtime::instance() {
    static Runtime runtime;
    return runtime;
}

bool Runtime::load(pl::mod::ModContext& context) {
    std::lock_guard lock(mMutex);
    mModId = context.id();
    mScriptsDir = context.dataDir() / "scripts";
    std::error_code ec;
    std::filesystem::create_directories(mScriptsDir, ec);
    if (ec) {
        context.logger().error("Could not create scripts directory: {}", ec.message());
        return false;
    }

    pl::modmenu::ModuleBuilder("runtime", "MSB Runtime")
        .description("Runs sandboxed Luau scripts from the mod data/scripts folder.")
        .modId(mModId)
        .defaultEnabled(false)
        .onToggle([this](std::string_view, bool enabled) {
            std::lock_guard callbackLock(mMutex);
            mEnabled = enabled;
            if (enabled) {
                logInfo("MSB Runtime enabled.");
                runScripts();
            } else {
                stopScripts();
                logInfo("MSB Runtime disabled.");
            }
        })
        .registerModule();

    mLoaded = true;
    context.logger().info("MSB Bedrock loaded. Script directory: {}", mScriptsDir.string());
    return true;
}

bool Runtime::runScripts() {
    std::error_code ec;
    if (!std::filesystem::exists(mScriptsDir, ec)) {
        std::filesystem::create_directories(mScriptsDir, ec);
    }
    if (ec) {
        logError("Scripts directory unavailable: " + ec.message());
        return false;
    }

    std::vector<std::filesystem::path> scripts;
    for (const auto& entry : std::filesystem::directory_iterator(mScriptsDir, ec)) {
        if (ec) break;
        if (!entry.is_regular_file()) continue;
        const auto ext = entry.path().extension().string();
        if (ext == ".lua" || ext == ".luau") scripts.push_back(entry.path());
    }
    std::sort(scripts.begin(), scripts.end());
    logInfo("Found " + std::to_string(scripts.size()) + " Luau scripts");
    bool allOk = true;
    for (const auto& script : scripts) allOk = executeScript(script) && allOk;
    return allOk;
}

bool Runtime::enable(pl::mod::ModContext& context) {
    std::lock_guard lock(mMutex);
    if (!mLoaded) return false;
    mEnabled = true;
    context.logger().info("MSB Runtime enabled.");
    return runScripts();
}

void Runtime::stopScripts() {
    // Scripts currently execute once in isolated VMs. Persistent callbacks and
    // scheduler support will be added with the game-event adapter milestone.
}

bool Runtime::disable(pl::mod::ModContext& context) {
    std::lock_guard lock(mMutex);
    mEnabled = false;
    stopScripts();
    context.logger().info("MSB Runtime disabled.");
    return true;
}

bool Runtime::unload(pl::mod::ModContext& context) {
    std::lock_guard lock(mMutex);
    mEnabled = false;
    stopScripts();
    pl::modmenu::unregisterModule("runtime");
    mLoaded = false;
    context.logger().info("MSB Bedrock unloaded.");
    return true;
}
}
