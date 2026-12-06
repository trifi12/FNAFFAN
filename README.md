# Five Nights at Starlight's (C++17 / SFML)

A complete 2D survival horror game in **C++17** using **SFML 2.5/2.6**, inspired by the resource-management, security-camera monitoring, and animatronic AI tension of FNAF 1 with 100% original characters, environments, textures, and procedural `.wav` audio.

## Features
- **Security Office**: First-person 2D office with mouse pan, animated left/right blast doors (`Q`/`E` or click), and left/right hallway lights (`Z`/`C` or click) that reveal animatronics outside.
- **8-Camera Surveillance System (`Space`)**: Interactive radar map (`CAM 1A`–`CAM 4B`), CRT static burst on camera switching, scanlines, and an audio-only Kitchen (`CAM 4B`).
- **4 Original Animatronics with Finite State Machines** (`Idle`, `Watching`, `Moving`, `Approaching`, `Attacking`, `Retreating`):
  - **Volt the Cyber-Lynx** (Right Door route)
  - **Rusty the Clockwork Bear** (Left Door route)
  - **Echo the Marionette Fox** (Pirate Cove watching mechanic — builds tension when neglected)
  - **Clank the Chef-Bot** (Kitchen audio cue + East Hall route)
- **Electricity & Blackout**: Real-time power % and 5-bar usage meter, overload penalty when both doors are closed, and full blackout danger sequence at 0%.
- **5-Night Progression**: 12 AM – 6 AM accelerated clock, saved progress (`savegame.dat`), Main Menu, Night Selection, Game Over, Night Completed, and Final Victory screens.

## Build & Run

### Ubuntu / Debian
```bash
sudo apt install libsfml-dev cmake g++
cmake -B build
cmake --build build
./build/fnaf_horror
```

### macOS (Homebrew)
```bash
brew install sfml@2 cmake
cmake -B build -DSFML_DIR=$(brew --prefix sfml@2)/lib/cmake/SFML
cmake --build build
./build/fnaf_horror
```

### Windows (vcpkg / MSYS2)
```bash
cmake -B build
cmake --build build --config Release
./build/Release/fnaf_horror.exe
```

## Push to GitHub
```bash
git init
git add .
git commit -m "Initial commit: Five Nights at Starlight's C++ SFML"
git branch -M main
git remote add origin https://github.com/<your-username>/<your-repo>.git
git push -u origin main
```
