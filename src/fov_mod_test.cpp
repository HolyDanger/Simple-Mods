#include "NeighborModV2.h"
#include <windows.h>
#include <cstddef>
#include <cstdio>
#include <cstring>

static int32_t setting = 5;
static float requested = -1.0f;
static bool allowOverride = true;

static int readSetting(void*, const char* key, int32_t* value) {
    if (std::strcmp(key, "FOV") != 0) return 0;
    *value = setting;
    return 1;
}

static int setFov(void*, float degrees) {
    if (!allowOverride) return 0;
    requested = degrees;
    return 1;
}

int wmain(int argc, wchar_t** argv) {
    if (argc != 2) return 1;
    const auto module = LoadLibraryW(argv[1]);
    if (!module) return 2;
    const auto entry = reinterpret_cast<NeighborModEntryV2>(GetProcAddress(module, "NeighborMod_GetAPIv2"));
    const auto* mod = entry ? entry(2) : nullptr;
    if (!mod || entry(1) || mod->abi != 2 || mod->size < sizeof(*mod)) return 3;
    NeighborHostV2 host{offsetof(NeighborHostV2, SetPlayerFovOverride), 2, nullptr,
                        nullptr, nullptr, readSetting, nullptr, nullptr, setFov};
    if (mod->OnEnable(&host) || requested != -1.0f) return 4;
    host.size = offsetof(NeighborHostV2, GetNeighborPosition);
    allowOverride = false;
    if (mod->OnEnable(&host) || requested != -1.0f) return 5;
    allowOverride = true;
    if (!mod->OnEnable(&host) || requested != 5.0f) return 6;
    setting = 300;
    mod->OnSettingsChanged();
    if (requested != 170.0f) return 7;
    setting = 110;
    mod->OnSettingsChanged();
    if (requested != 110.0f) return 8;
    mod->OnDisable();
    if (requested != 0.0f) return 9;
    FreeLibrary(module);
    puts("PASS: Fov Mod host compatibility, range and restoration request");
}
