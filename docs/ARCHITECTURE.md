# Architecture

## Runtime layers
1. Android platform: NativeActivity lifecycle, window and input.
2. Core: application loop, timing, logging and configuration.
3. Renderer: EGL/OpenGL ES 3, frame state, quality profiles.
4. World: scene graph, transforms, streaming and collision.
5. Character: Neo controller, third-person camera and animation.
6. Combat: attacks, hit reactions, projectiles, dodge windows and agent AI.
7. Matrix simulation: bullet-time time scaling and visual distortion.
8. Assets: glTF 2.0/GLB loading, materials, textures and animation clips.

## Performance policy
- Medium / High / Extreme are presets, not device guarantees.
- Dynamic resolution and scalable effects should protect frame pacing.
- Simulation time scale is separate from wall-clock time so bullet time does not break input or UI.
- Android thermal state and memory pressure must be considered before raising quality.

## Milestones
- M0: native Android + OpenGL ES 3 bootstrap and CI.
- M1: third-person Neo placeholder controller, camera and touch controls.
- M2: GLB character, skeletal animation and urban test block.
- M3: melee combat, dodge timing, projectile simulation and bullet time.
- M4: agent AI, destructible props and larger streamed city.
- M5: optimization, device profiles, QA and release builds.
