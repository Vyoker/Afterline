# Afterline

Native Android isometric survival game set in a post-apocalyptic Indonesia.

**Survive · Craft · Rebuild** — Bertahan. Jelajahi. Bangun Kembali.

You play VYOKER, a 22-year-old mechanic surviving in an abandoned Indonesian
kampung: a red-tile-roof house, concrete fence, banana trees, a rusted sedan,
and infected wandering the cracked road.

## Technology
- Kotlin: Android lifecycle, touch input, HUD overlay
- C++17 with Android NDK: engine and simulation
- JNI: Kotlin/C++ bridge
- OpenGL ES 3.0: isometric rendering with a sprite texture atlas
  (`app/src/main/assets/sprites/atlas.png`), procedural fallback if the atlas fails to load
- Gradle + CMake: build system
- GitHub Actions: automated APK build

## Current milestone
**v0.3.1 — Perbaikan Sprite Hilang**

- Fix atlas UV orientation in `drawSprite`: the atlas is uploaded from
  Bitmap pixels top-row-first, so sprite rects are sampled with
  `vt = rect.v0` / `vb = rect.v1`. The inverted sampling in v0.3.0 made
  top-row sprites (player, infected, trees) sample the empty bottom of
  the atlas and disappear.

### Previously: v0.3.0 — Sprite Masuk Gameplay

- Sprite rendering from the Afterline visual board asset pack: VYOKER in
  four directions (front/back/side/three-quarter) with walk bobbing and a
  melee sprite on **SERANG**, 4 infected variants with hit flash
- Trees, banana trees, bushes, grass tufts, bench, cart, and pickups
  (canned food, water, medkit) drawn as sprites, depth-sorted with the
  house, fence, and car
- Atlas loaded through Kotlin/Bitmap into the native engine; if loading
  fails the game falls back to the v0.2.0 procedural rendering

### Previously: v0.2.0 — First Playable Kampung

- Isometric kampung map (26×26 tiles): house, yard, fence with gate, road,
  sidewalk, banana trees, rusted car
- Virtual joystick movement (drag on the left side), sprint toggle or
  push the joystick fully
- 7 infected with wander/chase AI, melee attack with crowbar swing,
  knockback, health bars, kill counter
- Survival stats: HP, hunger, thirst, fatigue, in-game clock starting
  14:25, night darkness
- Pickups: canned food, drinking water, medkit
- Minimap, HUD status panel, event messages, game over + restart
- Collision for house, fence, car, and trees; depth-sorted rendering

### Controls
- Drag left side of the screen: move (push fully to run)
- **SERANG**: melee attack
- **LARI**: sprint toggle
- **ULANG**: restart

## Target
- Android 8.0 (API 26) or newer
- ARM64 (arm64-v8a)
- Offline single-player
- Landscape orientation

## Build
Run `gradle assembleDebug` from the repository root, or use the Android Build workflow.

The APK file is named `afterline-v<version>.apk` and uploaded as the
`afterline-v<version>` workflow artifact (release builds use
`afterline-v<version>-release`).

## Roadmap
- Production sprite sheets (8 directions, consistent walk/run frames),
  textured ground/roof tiles, sprite house and car
- Inventory & equipment, crafting, building interiors
- More kampung blocks, day/night cycle events, save game
