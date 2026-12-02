#include "runtime.hpp"
#include <pl/Mod.hpp>

class MSBBedrockMod {
public:
    bool load(pl::mod::ModContext& context) {
        return msb::Runtime::instance().load(context);
    }
    bool enable(pl::mod::ModContext& context) {
        return msb::Runtime::instance().enable(context);
    }
    bool disable(pl::mod::ModContext& context) {
        return msb::Runtime::instance().disable(context);
    }
    bool unload(pl::mod::ModContext& context) {
        return msb::Runtime::instance().unload(context);
    }
};

PL_REGISTER_MOD(MSBBedrockMod, MSBBedrockMod{})
