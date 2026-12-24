# PicoW_Lichtampel
Project using the PicoW board with VS Code, implementing a light sensor application.

## Build
Project has `Debug`, `Release` and `Test` targets, using CMake Presets. 

Configure:
```
cmake --list-presets
cmake --preset Debug
cmake --preset Release
cmake --preset Test
```

Build:
```
cmake --build --list-presets
cmake --build --preset app-debug
cmake --build --preset app-release
cmake --build --preset app-test
```

Test:
```
cmake --preset Test
cmake --build --preset app-test
ctest --list-presets
ctest --test-dir build/Test -R Led_1
```

## TODO
- WS2812B
- AS sensor instead of SHT
- RTC DS3232

## USB HID keyboard
- The project exposes a TinyUSB HID keyboard interface in addition to CDC.
