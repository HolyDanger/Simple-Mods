#include "NeighborModV2.h"
#include <algorithm>
#include <cstddef>

static const NeighborHostV2* host = nullptr;

static int applyFov(const NeighborHostV2* api) {
    int32_t value = 90;
    if (!api->GetSetting(api->mod, "FOV", &value)) return 0;
    return api->SetPlayerFovOverride(api->mod, static_cast<float>(std::clamp(value, 5, 170)));
}

static int enable(const NeighborHostV2* api) {
    if (!api || api->size < offsetof(NeighborHostV2, GetNeighborPosition) || api->abi != 2 ||
        !api->GetSetting || !api->SetPlayerFovOverride || !applyFov(api)) return 0;
    host = api;
    return 1;
}

static void disable() {
    host->SetPlayerFovOverride(host->mod, 0.0f);
    host = nullptr;
}

static void settingsChanged() {
    applyFov(host);
}

static const NeighborModV2 mod{sizeof(mod), 2, enable, disable, nullptr, settingsChanged, nullptr};

extern "C" __declspec(dllexport) const NeighborModV2* NeighborMod_GetAPIv2(uint32_t abi) {
    return abi == 2 ? &mod : nullptr;
}
