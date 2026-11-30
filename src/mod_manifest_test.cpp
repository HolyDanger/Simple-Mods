#include "mod_manifest.h"
#include <cstdio>

int main() {
    wchar_t temp[MAX_PATH]{}, filename[MAX_PATH]{};
    if (!GetTempPathW(MAX_PATH, temp) || !GetTempFileNameW(temp, L"smd", 0, filename)) return 1;
    const auto path = std::filesystem::path(filename);
    const auto put = [&](const wchar_t* section, const wchar_t* key, const wchar_t* value) {
        return WritePrivateProfileStringW(section, key, value, filename) != FALSE;
    };
    const bool wrote = put(L"Settings", L"Keys", L"Enabled, Size, Color, FOV, Broken, size") &&
        put(L"Setting.Enabled", L"Type", L"Bool") &&
        put(L"Setting.Size", L"Type", L"Int") &&
        put(L"Setting.Size", L"Min", L"-10") &&
        put(L"Setting.Size", L"Max", L"24") &&
        put(L"Setting.Size", L"Default", L"8") &&
        put(L"Example", L"Size", L"999") &&
        put(L"Setting.Color", L"Type", L"Choice") &&
        put(L"Setting.Color", L"Choices", L"White|Red") &&
        put(L"Setting.Color", L"Default", L"1") &&
        put(L"Setting.FOV", L"Type", L"Slider") &&
        put(L"Setting.FOV", L"Min", L"5") &&
        put(L"Setting.FOV", L"Max", L"300") &&
        put(L"Setting.FOV", L"Default", L"90") &&
        put(L"Example", L"FOV", L"500");
    bool invalid = false;
    auto settings = Manifest::ReadSettings(path, path, L"Example", invalid);
    DeleteFileW(filename);
    if (!wrote || !invalid || settings.size() != 4) return 2;
    if (settings[0].value != 0 || settings[1].value != 24 ||
        settings[1].fallback != 8 || settings[2].value != 1 ||
        settings[3].kind != Manifest::Kind::Slider || settings[3].value != 300 ||
        settings[3].min != 5 || settings[3].fallback != 90) return 3;
    if (Manifest::Integer(L"2147483648") || Manifest::Integer(L"2x")) return 4;
    if (!(Manifest::ParseVersion(L"1.2") < Manifest::ParseVersion(L"1.10.0")) ||
        Manifest::ParseVersion(L"1..2") || Manifest::ParseVersion(L"1.2.3.4")) return 5;
    bool invalidDependency = false;
    const auto dependencies = Manifest::ReadDependencies(L"Base Mod, TexturePack >= 1.2, Broken >= abc", invalidDependency);
    if (!invalidDependency || dependencies.size() != 2 || dependencies[0].id != L"Base Mod" ||
        dependencies[1].id != L"TexturePack" || dependencies[1].minimum != Manifest::ParseVersion(L"1.2.0")) return 6;
    puts("PASS: manifest validation, choice defaults and saved-value clamping");
}
