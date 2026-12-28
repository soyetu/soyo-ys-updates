# soyo.ys

Windows x64 visual overlay project for ROB RUN.

## Included
- Transparent desktop overlay with a centered FOV guide circle.
- F8 toggles the overlay.
- END closes the application.
- CMake project targeting C++17 and Windows.

## Safety and compatibility
This is a visual guide only. It does not read or modify game memory, inject code, reveal opponents, automate aiming, or bypass anti-cheat protections. Compatibility with ROB RUN or its anti-cheat is not guaranteed. Close the overlay if the game or its anti-cheat reports a conflict.

## Build
A GitHub Actions workflow builds the Windows x64 Release executable on pushes to `main` and manual workflow dispatches. Open the repository's Actions tab and download the `soyo-ys-windows-x64` artifact from a successful run.

The local build requires Visual Studio 2022 Build Tools with the **Desktop development with C++** workload and CMake support.

## Updates
The example manifest is a template, not a published update feed. Do not publish a manifest pointing to an executable until a real release binary has been built and its SHA-256 hash calculated. The current workflow uploads a build artifact; it does not publish releases or configure the updater feed automatically.

## Security
Only run binaries built by this repository or otherwise independently verified. Check the SHA-256 hash before running a downloaded executable.
