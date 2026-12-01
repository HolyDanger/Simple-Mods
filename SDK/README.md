# SDK

`ExampleMod.cpp` — минимальный мод для ABI 1. Соберите x64 DLL с именем `mod.dll`, положите рядом `mod.ini.example`, переименовав его в `mod.ini`. Установите оба файла в `HelloNeighbor/Binaries/Win64/SimpleMods/mods/ExampleMod/`.

Сборка из корня проекта: `cmake --build build --config Release --target ExampleMod`. Результат: `build/Release/ExampleMod.dll`; при установке переименуйте его в `mod.dll`.

Полное руководство публикуется отдельно в GitBook. Заголовок `NeighborMod.h` содержит точные структуры и сигнатуры ABI.

`ExampleModV2.cpp` и `mod-v2.ini.example` показывают настройки в менеджере и события SDK 2. Заголовок `NeighborModV2.h` лежит в `include/` в репозитории и в `SDK/` в архиве. Команда сборки — `cmake --build build --config Release --target ExampleModV2`. Установите `ExampleModV2.dll` под именем `mod.dll` и пример манифеста под именем `mod.ini` в одну папку мода.

Начиная с 0.8.0, `GetNeighborPosition(mod, &position)` возвращает мировые координаты Соседа. Вызывайте функцию внутри обработчика, поставленного в очередь через `QueueGameTask`. Для совместимости с ранними версиями проверьте размер структуры хоста до чтения указателя на функцию. Успех возвращает 1. Если в текущем мире нет Соседа, результат равен 0, а выходное значение сохраняется. `ExampleModV2.cpp` показывает, как вывести координаты в менеджере.
