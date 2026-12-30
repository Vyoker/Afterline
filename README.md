# Afterline

Native Android isometric survival game set in a post-apocalyptic Indonesia.

## Technology
- Kotlin: Android lifecycle, touch input and platform integration
- C++17 with Android NDK: engine and simulation
- JNI: Kotlin/C++ bridge
- OpenGL ES 3.0: rendering
- Gradle + CMake: build system
- GitHub Actions: automated APK build

## Current milestone
**v0.1.0 — Native Engine Foundation**

## Initial target
- Android 8.0 (API 26) or newer
- ARM64 (arm64-v8a)
- Offline single-player
- Landscape orientation

## Build
Run `gradle assembleDebug` from the repository root, or use the Android Build workflow.

The debug APK is uploaded as the `afterline-debug-apk` workflow artifact.
