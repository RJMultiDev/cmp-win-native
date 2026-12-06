# cmp-win-native

为现有 Compose Multiplatform 项目增加 Windows x64 原生目标。Kotlin/Native 编译 `mingwX64` 可执行文件，Win32 管理窗口和输入，Skiko 负责渲染。应用运行无需 JVM。

> [!NOTE]
> 当前支持 Windows x64，处于实验阶段。接入从独立的 Windows 入口模块开始，已有 Android、iOS、macOS 或 Desktop JVM 目标可以继续使用当前依赖。

[接入文档](docs/integration.md) · [Windows CI](https://github.com/RJMultiDev/cmp-win-native/actions/workflows/windows-runtime.yml) · [上游源码与许可说明](vendor/README.md)

## 简介

- **界面**：Compose UI、Foundation、动画和 Material 3。可以复用不依赖平台专属 API 的 Composable。
- **窗口与输入**：Win32 窗口、键鼠、触控、输入法、剪贴板、文件拖放和 DPI 缩放。
- **可选适配**：Room/SQLite、FileKit 文件对话框、Markdown 渲染。

## 快速接入

在已有 CMP 仓库根目录运行以下命令。Windows 检出前请用 `git config --global core.longpaths true` 启用 Git 长路径。

```powershell
git submodule add https://github.com/RJMultiDev/cmp-win-native.git cmp-win-native
./cmp-win-native/tools/prepare-runtime.ps1
```

在根项目的 `settings.gradle.kts` 中加入 `includeBuild("cmp-win-native")`。Windows 入口模块添加 `io.github.rjmultidev:cmp-win-native:0.1.5`，并调用 `windowsApplication` 打开共享界面。[完整 Gradle 配置、示例入口和打包步骤](docs/integration.md)

准备脚本默认使用 JetBrains 的 Skia Windows x64 预构建包。已有官方 ZIP 时，可以通过 `-SkiaArchive` 直接复用，也可以从已解压的目录构建桥接。[使用 JetBrains 预构建包](docs/integration.md#使用-jetbrains-预构建包)

## 技术栈

| 组件 | 版本或实现 |
| --- | --- |
| Kotlin / Gradle | Kotlin 2.4.21 / Gradle 9.6.1 |
| Compose Multiplatform | 1.12.2 |
| Material 3 | 1.13.0-rc01 |
| Windows 宿主 | Win32、GDI、Kotlin/Native `mingwX64` |
| 渲染 | Skiko 0.150.2、固定版本 JetBrains Skia、C ABI 桥接 |

## 构建与验证

构建机需要 Windows x64、JDK 21、PowerShell 7、CMake 3.21+，以及包含 Windows SDK、MSVC x64 工具和 ClangCL 的 Visual Studio Build Tools。

```powershell
./gradlew.bat :windowsComposeRuntime:linkDebugExecutableMingwX64
& ./experiments/windows-compose-runtime/build/bin/mingwX64/debugExecutable/KherryComposeRuntime.exe --smoke
```

原生桥接和 Material 3 示例的构建命令见[接入文档](docs/integration.md#验证-material-3)。CI 还验证 Skiko 渲染、Win32 窗口输入和 Room 数据库重开。
