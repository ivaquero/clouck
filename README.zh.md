# Clouck 浮动时钟

![CI Build](https://github.com/ivaquero/clouck/workflows/CI%20Build/badge.svg)
![Release](https://github.com/ivaquero/clouck/workflows/Build%20and%20Release%20Clouck/badge.svg)
![code size](https://img.shields.io/github/languages/code-size/ivaquero/clouck.svg)
![repo size](https://img.shields.io/github/repo-size/ivaquero/clouck.svg)

本项目基于 Qt6 构建一个跨平台的浮动时钟。

## 灵感

全屏写代码时常常忘记时间。macOS / Linux 菜单栏上的时钟太小、不易察觉，Windows 上的也是如此。

![clock](docs/clock.png)

[English README](README.md)

## ✨ 功能特性

- [x] **跨平台**
  - [x] macOS
  - [x] Windows
  - [x] Linux
- [x] **主窗口**
  - [x] 总在最前
  - [x] 无边框
  - [x] 拖拽移动
  - [x] 可调整大小
  - [x] 全屏模式下显示
- [x] **样式**
  - [x] 右键菜单
  - [x] 设置背景颜色
  - [x] 透明背景
  - [x] 设置字体颜色
  - [x] 设置字体大小
- [x] **可配置**（XML）
  - [x] 读取设置
  - [x] 写入设置
  - [x] 重置设置
- [x] **时区**
  - [x] 选择时区

## 快速开始

### 安装

Windows 用户可通过 Scoop 安装。在 PowerShell 中执行：

```powershell
# 已安装 Scoop 可跳过此行
irm get.scoop.sh | iex

scoop bucket add extras-plus https://github.com/Scoopforge/Extras-Plus
scoop install clouck
```

### 构建与运行

#### Windows：用 Scoop 安装构建环境

Scoop 可以一次装好 MSYS2 和全部构建依赖。在 PowerShell 中执行：

```powershell
# 已安装 Scoop 可跳过此行
irm get.scoop.sh | iex

scoop bucket add extras-cn https://github.com/Scoopforge/Extras-CN
scoop install msys2-cn
```

从开始菜单打开 **UCRT64**（或执行 `ucrt64`），安装构建包：

```bash
pacman -Syu
pacman -S mingw-w64-ucrt-x86_64-toolchain \
          mingw-w64-ucrt-x86_64-cmake \
          mingw-w64-ucrt-x86_64-ninja \
          mingw-w64-ucrt-x86_64-qt6-base
```

在同一 UCRT64 终端中运行 `./build.sh`，产物为 `build/windows/Clouck.exe`。
换用其他终端可能导致编译器找不到 Qt 的 CMake 包。

#### 一键构建（推荐）

```bash
# 一键构建（CMake，输出到 build/<平台>/ 目录）
./build.sh

# 运行应用
./build/macos/Clouck.app/Contents/MacOS/Clouck  # macOS
./build/linux/Clouck                            # Linux
./build/windows/Clouck.exe                      # Windows
```

#### 手动构建

```bash
# 清理旧的构建文件
./clean.sh

# 配置 + 编译
cmake -B build/<平台> -S . -DCMAKE_BUILD_TYPE=Release
cmake --build build/<平台> --config Release
```

## 🚀 GitHub Actions

本项目使用 GitHub Actions 进行自动构建与发布：

### CI/CD 工作流

- **CI Build**：每次推送/PR 在所有平台上验证构建
- **Release**：为打了标签的版本生成分发包

### 下载预编译二进制

前往 [Releases](https://github.com/ivaquero/clouck/releases) 页面下载各平台的预编译包：

- **macOS**：DMG 安装包，内含原生应用包
- **Windows**：ZIP 包，含运行时依赖（已裁剪无用模块）
- **Linux**：TAR.ZSTD 包，含共享库

### 创建发布

1. 打新版本标签：

   ```bash
   git tag v1.0.0
   git push origin v1.0.0
   ```

2. GitHub Actions 会自动构建并为所有平台创建带二进制附件的发布

## 配置

设置保存在 Qt 标准配置目录下的 `config.xml`（Windows 为 `%APPDATA%`，macOS 为 `~/Library/Application Support`，Linux 为 `~/.config`），而不是启动目录。这样从 Finder、资源管理器或桌面快捷方式启动时设置也能保留。仓库中的 `config.xml` 仅为参考模板，运行时不读取。

选项：

- **FontColor**：十六进制格式的字体颜色
- **BackgroundColor**：带 alpha 透明度的背景颜色
- **FontSize**：字体大小（磅，限制在 8-72）
- **AlwaysOnTop**：窗口是否总在最前
- **WindowPosition**：窗口位置坐标
- **WindowSize**：窗口尺寸（像素，最小 100x50）
- **TimeZone**：IANA 时区标识（如 `America/New_York`）；留空表示跟随系统本地时间

首次修改设置时会创建该文件；无效或缺失的值会回退到默认值。

## 使用方法

- **移动**：鼠标左键点击并拖拽
- **菜单**：右键打开上下文菜单
- **自定义**：调整颜色、字体大小、总在最前
- **透明背景**：在"设置背景颜色"中调节 alpha 通道
- **时区**："选择时区"列出所有 IANA 时区及一个"Local Time"选项
- **配置**：设置保存到 `config.xml`，跨会话保留

### 项目结构

```text
clouck/
├── src/                     # 源代码目录
│   ├── CMakeLists.txt       # 目标定义
│   └── *.cpp / *.h / *.mm
├── build/                   # 构建输出（build/windows、build/macos、build/linux）
├── doc/                     # 文档图片
├── config.xml               # XML配置文件
├── Info.plist.in            # macOS应用包Info.plist模板
├── build.sh                 # 一键构建脚本
├── clean.sh                 # 清理脚本
├── CMakeLists.txt           # 顶层CMake文件
└── README.md
```

### 构建输出管理

- 所有编译输出进入对应平台的 `build/<平台>/` 目录
- 该目录会生成 `compile_commands.json`，供 clangd / IntelliSense 使用
- 使用 `./clean.sh` 可移除全部构建目录
- 使用 `./build.sh` 进行完整的一键构建

## 技术特点

- **Qt6 框架**：使用最新的 Qt6 库（Core / Gui / Widgets）
- **透明窗口**：支持 RGBA 透明背景
- **定时器更新**：每秒刷新时钟显示
- **跨时区显示**：可切换到任意 IANA 时区或跟随系统本地时间
- **设置管理**：使用 `config.xml`（XML）持久化用户偏好
- **事件处理**：自定义鼠标事件实现拖拽与缩放

## 后续计划

- 闹钟功能
- UI/UX 增强

## 需求

- Qt6（Core、Gui、Widgets）
- 支持 C++20 的编译器
- CMake 3.16+

Windows 用户按上文的 Scoop + MSYS2 UCRT64 步骤可一次装齐。

## 许可

详见 LICENSE 文件。
