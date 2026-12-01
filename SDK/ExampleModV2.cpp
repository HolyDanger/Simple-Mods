#include "NeighborModV2.h"
#include <cstddef>
#include <cstdio>

static const NeighborHostV2* host = nullptr;
static int32_t showLabel = 1;
static int32_t fontSize = 22;
static int32_t color = 0;
static bool russian = false;
static bool queued = false;
static bool positionAvailable = false;
static bool loggedPosition = false;
static bool neighborPositionAvailable = false;
static bool loggedNeighborPosition = false;
static float secondsUntilQuery = 0;
static NeighborPosition position{};
static NeighborPosition neighborPosition{};

static void gameTask(void*) {
    host->Log(host->mod, "Game-thread callback completed");
}

static void queryPosition(void*) {
    positionAvailable = host->GetPlayerPosition(host->mod, &position) != 0;
    if (positionAvailable && !loggedPosition) {
        host->Log(host->mod, "Player position read successfully");
        loggedPosition = true;
    }
    if (host->size >= sizeof(NeighborHostV2) && host->GetNeighborPosition) {
        neighborPositionAvailable = host->GetNeighborPosition(host->mod, &neighborPosition) != 0;
        if (neighborPositionAvailable && !loggedNeighborPosition) {
            host->Log(host->mod, "Neighbor position read successfully");
            loggedNeighborPosition = true;
        }
    }
}

static void readSettings() {
    host->GetSetting(host->mod, "ShowLabel", &showLabel);
    host->GetSetting(host->mod, "FontSize", &fontSize);
    host->GetSetting(host->mod, "Color", &color);
}

static int enable(const NeighborHostV2* api) {
    if (!api || api->abi != 2 || api->size < offsetof(NeighborHostV2, GetPlayerPosition)) return 0;
    host = api;
    queued = false;
    positionAvailable = loggedPosition = false;
    neighborPositionAvailable = loggedNeighborPosition = false;
    secondsUntilQuery = 0;
    readSettings();
    host->Log(host->mod, "SDK example enabled");
    return 1;
}

static void disable() { host = nullptr; }

static void contextChanged(const NeighborContextV2* context) {
    russian = context->russian != 0;
}

static void frame(const NeighborFrameV1* frame) {
    if (!queued) queued = host->QueueGameTask(host->mod, gameTask, nullptr) != 0;
    if (!showLabel || !frame->managerOpen) return;
    host->DrawText(24, 24, static_cast<float>(fontSize), color == 1 ? 0xff78dcff : 0xffffffff,
                   russian ? "Пример мода" : "Example mod");
    if (host->size < offsetof(NeighborHostV2, SetPlayerFovOverride) || !host->GetPlayerPosition) return;
    secondsUntilQuery -= frame->deltaSeconds;
    if (secondsUntilQuery <= 0) {
        host->QueueGameTask(host->mod, queryPosition, nullptr);
        secondsUntilQuery = 1;
    }
    if (positionAvailable) {
        char coordinates[128];
        std::snprintf(coordinates, sizeof(coordinates), "X %.0f   Y %.0f   Z %.0f",
                      position.x, position.y, position.z);
        host->DrawText(24, 28.0f + fontSize, static_cast<float>(fontSize), 0xffffffff, coordinates);
    }
    if (neighborPositionAvailable) {
        char coordinates[128];
        std::snprintf(coordinates, sizeof(coordinates), "%s   X %.0f   Y %.0f   Z %.0f",
                      russian ? "Сосед" : "Neighbor", neighborPosition.x, neighborPosition.y, neighborPosition.z);
        host->DrawText(24, 32.0f + 2.0f * fontSize, static_cast<float>(fontSize), 0xffffffff, coordinates);
    }
}

static const NeighborModV2 mod{sizeof(mod), 2, enable, disable, frame, readSettings, contextChanged};

extern "C" __declspec(dllexport) const NeighborModV2* NeighborMod_GetAPIv2(uint32_t abi) {
    return abi == 2 ? &mod : nullptr;
}
