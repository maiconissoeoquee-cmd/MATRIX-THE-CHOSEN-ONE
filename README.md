# MATRIX: THE CHOSEN ONE

Android 3D action prototype starring Neo. The project is being built in milestones, with an original native C++ engine foundation and configurable rendering profiles.

## Current milestone
- Public repository and Android NativeActivity/CMake project foundation.
- OpenGL ES 3 renderer bootstrap.
- Runtime graphics profiles: Medium, High, Extreme.
- Touch input and gameplay systems are planned as separate modules.
- GitHub Actions builds a debug APK on push and pull requests.

**Status:** engine foundation only. This is not yet a complete Matrix game and does not yet contain Neo's production character model, city assets, combat animations, or a playable bullet-time system.

## Technical direction
- Android / Kotlin-free native application shell using Android NativeActivity.
- C++17, CMake, Android NDK, OpenGL ES 3.
- GLB asset pipeline planned (glTF 2.0).
- Third-person camera, character controller, combat, AI, streaming city and bullet-time systems planned.
- Graphics profiles change render scale, shadow quality, effects and texture budgets. Extreme quality is a target profile, not a promise that every phone can run it.

## Build
Open the repository in Android Studio with Android SDK + NDK installed, or use the GitHub Actions workflow. The workflow uploads a debug APK artifact after a successful build.

## Controls
The first milestone is a renderer bootstrap. Touch movement and combat controls will arrive with the playable character milestone.
