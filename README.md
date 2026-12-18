# ☁ Clouck

![Build Qt](https://github.com/ivaquero/clouck/workflows/Build%20Qt%20Application/badge.svg)
![Release](https://github.com/ivaquero/clouck/workflows/Build%20and%20Release%20Clouck/badge.svg)
![code size](https://img.shields.io/github/languages/code-size/ivaquero/clouck.svg)
![repo size](https://img.shields.io/github/repo-size/ivaquero/clouck.svg)

This project aims to build a cross-platform floating clock based on Qt6.

## Motivation

When coding in full screen mode, I often forget the time.
When on macOS / Linux, the clock on the menu bar is too small to be noticeable, so is the clock on Windows.

![clock](doc/clock.png)

## ✨ Features

- [x] **Cross Platform**
  - [x] MacOS
  - [x] Windows
  - [x] Linux
- [x] **Main Window**
  - [x] Always On Top
  - [x] Frameless
  - [x] Drag and Move
  - [x] Resizable
  - [x] Show in Fullscreen Mode
- [x] **Style**
  - [x] Right Click Menu
  - [x] Set Background Color
  - [x] Transparent Background
  - [x] Set Font Color
  - [x] Set FontSize
- [x] **Tweakable** (XML)
  - [x] Read Settings
  - [x] Write Settings
  - [x] Reset Settings
- [x] **Time Zone**
  - [x] Select Time Zone

## Quick Start

### Build and Run

#### Quick Build (Recommended)

```bash
# One-click build (CMake, output goes to build/<platform>/)
./build.sh

# Run application
./build/macos/Clouck.app/Contents/MacOS/Clouck  # macOS
./build/linux/Clouck                            # Linux
./build/windows/Clouck.exe                      # Windows
```

#### Manual Build

```bash
# Clean build files
./clean.sh

# Configure + build
cmake -B build/<platform> -S . -DCMAKE_BUILD_TYPE=Release
cmake --build build/<platform> --config Release
```

## 🚀 GitHub Actions

This project uses GitHub Actions for automated building and releasing:

### CI/CD Workflows

- **CI Build**: Validates builds on all platforms for every push/PR
- **Release**: Creates distributable packages for tagged releases

### Download Pre-built Binaries

Visit the [Releases](https://github.com/ivaquero/clouck/releases) page to download pre-built binaries for:

- **macOS**: DMG installer with native app bundle
- **Windows**: ZIP package with runtime dependencies (modules pruned)
- **Linux**: TAR.ZSTD package with shared libraries

### Creating a Release

1. Tag a new version:

   ```bash
   git tag v1.0.0
   git push origin v1.0.0
   ```

2. GitHub Actions will automatically build and create a release with binaries for all platforms

### Configuration

The application now uses XML configuration files instead of QSettings. Configuration is stored in `config.xml` with the following options:

- **FontColor**: Font color in hex format
- **BackgroundColor**: Background color with alpha transparency
- **FontSize**: Font size in points (8-72)
- **AlwaysOnTop**: Window always stays on top
- **WindowPosition**: Window position coordinates
- **TimeZone**: IANA timezone id (e.g. `America/New_York`); empty means system local time

The configuration file is automatically created when you first run the application and make changes to settings.

### Usage

- **Move**: Left-click and drag
- **Menu**: Right-click for context menu
- **Customize**: Change colors, font size, always-on-top behavior
- **Transparent Background**: In "Set Background Color", adjust the alpha channel
- **Time Zone**: "Select Time Zone" lists all IANA zones plus a "Local Time" option
- **Configuration**: Settings are saved to `config.xml` and persist between sessions

### Project Structure

```text
clouck/
├── src/                     # Source code
│   ├── CMakeLists.txt       # Target definition
│   └── *.cpp / *.h / *.mm
├── build/                   # Build output (build/windows, build/macos, build/linux)
├── doc/                     # Documentation assets
├── config.xml               # XML configuration file
├── Info.plist.in            # macOS bundle Info.plist template
├── build.sh                 # One-click build script
├── clean.sh                 # Clean script
├── CMakeLists.txt           # Top-level CMake file
└── README.md
```

### Build Output Management

- All compilation output goes to the platform-specific `build/<platform>/` directory
- `compile_commands.json` is generated there for clangd / IntelliSense
- Use `./clean.sh` to remove all build directories
- Use `./build.sh` for complete one-click build

### Next Steps

- Alarm functionality
- Enhanced UI/UX

## Requirements

- Qt6 (Core, Gui, Widgets)
- C++20 compatible compiler
- CMake 3.16+

## License

See LICENSE file for details.
