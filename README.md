# msAEngine

A cross-platform C++ / OpenGL ES 2.0 game engine I wrote and use in my own mobile games
([Digital Soccer](https://github.com/mehmetsadikakyol/DigitalSoccer-public), [Racing Garage](https://github.com/mehmetsadikakyol/RacingGarage-public)).
The same sources build for Android (NDK, `ndk-build`) and iOS (Xcode), with a thin platform layer on each side.

## Modules

| Folder | What it contains |
|---|---|
| `Engine/` | Main loop, game lifecycle, platform entry points |
| `Graphics/` | Renderer, scene/camera, mesh and skinned model loading, shader library, shadow maps, bloom, particles and emitters, billboards, skybox, frustum culling, bitmap fonts |
| `Physics/` | Rigid body scene, collision manager and vehicle physics on top of PhysX |
| `Gui/` | Retained-mode UI toolkit: buttons, labels, panels, progress bars, scroll bars, multi-touch handling |
| `Sound/` | Sound manager and media player |
| `Util/` | Math (vectors, matrices, planes), texture/bitmap loading, file I/O, A* path finding, Kalman filter, profile storage |

## Highlights

- Shared GGX / Fresnel-Schlick PBR BRDF used across player, ball, menu-prop and scenery shaders
- Skinned character rendering with per-material roughness/F0 and specular maps
- Font atlas baking that only includes the glyphs a localization table actually uses (incl. Simplified/Traditional Chinese)
- Multi-touch drag handling that is robust to palm and second-finger contacts

## Notes

Third-party SDKs (PhysX, libzip, FreeType) are not included in this repository.
