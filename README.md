# Windows Native Compose

Compose UI, Foundation and Material 3 for Kotlin/Native `mingwX64`. The Win32 host opens a Windows GUI window and renders through the Skiko C ABI bridge. Kotlin/Native applications using this host run without a JVM. The build also provides optional Room/SQLite, FileKit and Markdown adapters.

## Add to a Kotlin project

On Windows, run `git config --global core.longpaths true` before checkout so Git can write the vendored source paths.

Add this repository as a Git submodule, then register the Gradle composite in `settings.gradle.kts`.

```sh
git submodule add https://github.com/RJMultiDev/windows-native-compose.git native-compose
```

```kotlin
includeBuild("native-compose")
```

Use Kotlin 2.4.21 and the Compose compiler plugin. In your Kotlin Multiplatform application, declare `mingwX64()`, then add the dependency to `mingwX64Main`.

```kotlin
mingwX64Main.dependencies {
    implementation("io.github.rjmultidev.windowscompose:windowsComposeMaterial3:0.1.5")
}
```

The composite resolves these coordinates to source. `windowsComposeMaterial3` includes Foundation and the Win32 host. Add `windowsPersistence`, `windowsFileKit` or `windowsMarkdownRenderer` from the same group as needed.

```kotlin
import androidx.compose.material3.MaterialTheme
import androidx.compose.material3.Text
import studio.kherry.windows.win32ComposeApplication

fun main() = win32ComposeApplication("Hello") {
    MaterialTheme { Text("Hello from Windows Native Compose") }
}
```

## Build on Windows x64

Install JDK 21, CMake and Visual Studio Build Tools with ClangCL. Use the pinned Windows Release Skia archive and checksum from the [Windows workflow](.github/workflows/windows-runtime.yml). Build the bridge from the library root.

```powershell
cmake -S experiments/windows-compose-runtime/skia-bridge -B build/bridge -A x64 -T ClangCL "-DSKIA_ROOT=$skiaRoot"
cmake --build build/bridge --config Release --target KherrySkikoNative
```

Add the absolute `build/bridge/Release/KherrySkikoNative.lib` path to your mingwX64 executable's `linkerOpts`, alongside `-limm32`. Ship `KherrySkikoNative.dll` and `icudtl.dat` from the same build next to the executable. For Room, also build the `KherrySQLite` CMake target, link `KherrySQLite.lib` and ship `KherrySQLite.dll`.

For a linked Material 3 example and input smoke test, run the following from this repository on Windows.

```powershell
$bridge = (Resolve-Path build/bridge/Release).Path
.\gradlew.bat :windowsComposeMaterial3:linkDebugExecutableMingwX64 "-PwindowsSkikoImportLibrary=$bridge/KherrySkikoNative.lib"
$sample = 'experiments/windows-compose-material3/build/bin/mingwX64/debugExecutable'
Copy-Item "$bridge/KherrySkikoNative.dll","$bridge/icudtl.dat" $sample
& "$sample/KherryMaterial3Smoke.exe"
```

See [vendored source revisions and licenses](vendor/README.md) for the upstream components and smoke checks. KherryStudio's application code and installer live in its own repository.
