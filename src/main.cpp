#include <amethyst.hpp>
#include <string>
#include <unordered_set>
#include "../include/safe_mode.hpp"
using namespace amethyst;
using namespace cocos2d;

static std::unordered_set<std::string> g_activeCallers;

namespace safemode {
    void setSafeModeFor(const char* caller, bool enabled) {
        if (enabled) {
            g_activeCallers.insert(caller);
        }
        else {
            g_activeCallers.erase(caller);
        }
    }

    bool isSafeMode() {
        return !g_activeCallers.empty() || setting<bool>("force-safe-mode");
    }
}

AMETHYST_MOD{
    Selector clicked = on_click([] {
        alert("Safe Mode mod is on", "<cg>Your game is protected</c>");
    });
    hook<bool(MenuLayer*)>("MenuLayer::init", [clicked](auto original, MenuLayer* self) {
        bool ok = original(self);
        if (ok) add_button(self, "Notice", 160, 20, clicked, 60);
        return ok;
    });
    hook<any(GameKitManager*, BoomScore*)>(
        "GameKitManager::submitScore",
        [](auto original, GameKitManager* self, BoomScore* score) -> any {
            if (safemode::isSafeMode()) {
                log("Safe Mode: Blocked GameKitManager::submitScore");
                return any{};
            }
            return original(self, score);
        }
    );
}
