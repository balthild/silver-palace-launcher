# app icon

original art, no game assets. bold white "S" on a violet to pink gradient.

- `AppIcon.svg` -> `AppIcon.png` (1024 px, big sur grid: 824 px rounded square with shadow). `build-app.sh` turns it into `AppIcon.icns` for macOS 14 and 15
- `AppIcon-full.svg` -> `AppIcon.icon/Assets/AppIcon.png` (1024 px, full bleed, no corners). `AppIcon.icon` is the icon composer format, `build-app.sh` compiles it into `Assets.car` with xcode's `actool` for macOS 26+, where the system cuts the shape itself

after editing an svg, render it to a 1024x1024 png with any svg renderer (a headless browser works).
