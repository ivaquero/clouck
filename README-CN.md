# Clouck 浮动时钟

## 功能特性

✅ **已实现的功能：**

- **无边框窗口** - 简洁的浮动时钟界面
- **拖拽移动** - 鼠标左键拖拽移动窗口位置
- **右键菜单** - 丰富的自定义选项
- **总在最前** - 始终显示在其他窗口之上
- **透明背景** - 支持半透明背景效果
- **自定义样式** - 可调整字体颜色、背景颜色、字体大小
- **设置持久化** - 自动保存和恢复用户设置
- **跨平台支持** - 基于Qt6，支持 macOS/Linux/Windows

## 使用方法

### 基本操作

- **移动时钟**：鼠标左键点击并拖拽
- **显示菜单**：右键点击时钟
- **退出应用**：右键菜单选择"退出"

### 自定义设置

- **字体颜色**：右键菜单 → 设置字体颜色
- **背景颜色**：右键菜单 → 设置背景颜色
- **字体大小**：右键菜单 → 设置字体大小
- **总在最前**：右键菜单 → 勾选/取消"总在最前"
- **重置设置**：右键菜单 → 重置设置

### 构建和运行

#### 快速构建（推荐）：

```bash
# 一键构建（CMake，输出到 build/<平台>/ 目录）
./build.sh

# 运行应用
./build/macos/Clouck.app/Contents/MacOS/Clouck  # macOS
./build/linux/Clouck                            # Linux
./build/windows/Clouck.exe                      # Windows
```

#### 手动构建：

```bash
# 清理旧的构建文件
./clean.sh

# 配置 + 编译
cmake -B build/<平台> -S . -DCMAKE_BUILD_TYPE=Release
cmake --build build/<平台> --config Release
```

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

## 技术特点

- **Qt6框架**：使用最新的Qt6库
- **透明窗口**：支持RGBA透明背景
- **定时器更新**：每秒更新时钟显示
- **设置管理**：使用QSettings持久化用户偏好
- **事件处理**：自定义鼠标事件实现拖拽功能

## 开发说明

### 构建输出管理

- 所有编译生成的文件（.o, moc_*.cpp, Makefile等）都会输出到`build/`目录
- 可执行文件位于`build/Clouck.app/Contents/MacOS/Clouck`（macOS）或`build/Clouck`（Linux）
- 使用`./clean.sh`可以快速清理所有构建文件
- 使用`./build.sh`可以进行完整的一键构建

### 自定义构建配置

构建统一使用 CMake，可在 `CMakeLists.txt` / `src/CMakeLists.txt` 中修改：

- `project(Clouck VERSION ...)`：应用版本号（同步到 macOS Info.plist）
- `CMAKE_BUILD_TYPE`：构建类型（Release/Debug）
- 输出目录：由 `build.sh` 按平台写入 `build/<平台>/`
