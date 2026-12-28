# soyo.ys

Windows desktop overlay project for ROB RUN.

## Scope
This project is intended for a visual-only overlay and local configuration:
- FOV guide circle
- adjustable overlay appearance and position
- local settings and diagnostic logs
- optional update checks using a version manifest and SHA-256 verification

It does **not** read or modify game memory, inject code into the game, reveal opponents, automate aiming, or bypass anti-cheat protections. Compatibility with any game's anti-cheat is not guaranteed.

## Build
The C++ application source and CMake project files must be added before the build workflow can produce an executable. Use Visual Studio 2022 Build Tools with the **Desktop development with C++** workload and CMake support.

## Updates
Do not publish a manifest pointing to an executable until a real release binary has been built and its SHA-256 hash calculated. The example manifest is a template only.

## Security
Only download releases from this repository's Releases page. Verify the SHA-256 hash before running a downloaded executable.
