# Simple Mods

[English](README.md) | [Русский](README.ru.md)

A native mod loader for **Hello Neighbor on Windows x64**. It adds a mod manager to the main menu and pause menu. The bundled **CursorMenu** provides mouse controls for menus, sliders and confirmation dialogs.

## Download and install

Download [Simple Mods 0.7.1](https://github.com/HolyDanger/Simple-Mods/releases/download/v0.7.1/Simple-Mods-0.7.1.zip), extract the ZIP and run `Install.cmd` with the game closed. Select the folder containing `HelloNeighbor.exe`, then launch the game as usual. Open the Mods entry after Settings or press **F6**. In a Russian game menu the entry is «Моды».

The installer includes **Fov Mod**. Enable it and open its settings to adjust the player camera. The slider saves values from 5 to 300 and caps the camera at 170°.

The interface follows the game's language automatically, including changes made while the game is running. Russian uses the Russian interface; other game languages use English. Before the game menu is available, the loader uses the saved culture or Windows language. The installer follows the Windows display language.

To uninstall, close the game and run `Uninstall.cmd`. Settings and user mods are preserved.

Only the GOG executable with SHA-256 `AA057BF03B911838528B2F264009AE2484F2FAE50072A15F312F72645CCB1EA6` is supported. The installer checks compatibility; other builds need a separate profile.

## Documentation

[English documentation](https://simple-11.gitbook.io/simple-docs/en/) · [Русская документация](https://simple-11.gitbook.io/simple-docs/)

The guides cover installation, a first C++ mod, API callbacks, mod names and descriptions, configuration and troubleshooting.

## Development

Loader sources are in `src`, the API header is in `include`, and a minimal mod is in `SDK`. Install CMake, Git, Visual Studio with C++ tools and Windows SDK, then run `Build.ps1`. It downloads pinned Dear ImGui and MinHook versions and builds Release x64.

A mod consists of `mod.dll` and `mod.ini` in `HelloNeighbor/Binaries/Win64/SimpleMods/mods/<id>/`. Restart the game after adding files. New mods are disabled by default.

SDK 2 adds manifest-driven settings, dependencies and conflicts, menu and language events, and a queue for short game-thread callbacks. Build the included ExampleModV2 to try it. Existing ABI 1 mods remain supported.

Dependency licenses are in `licenses`. Game assets, saves and analysis tools are not included.

## Bug reports

Contact [@themoment233 on Telegram](https://t.me/themoment233). Include your Simple Mods version and steps to reproduce the problem.
