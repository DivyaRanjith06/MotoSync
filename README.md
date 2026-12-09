# MotoSync

MotoSync is a supplementary smart motorcycle instrument cluster intended to reduce the need for riders to look at their phones during navigation. The planned system combines a dedicated display, smartphone-connected navigation, vehicle information, and directional haptic feedback.

MotoSync is an educational engineering prototype. Automotive certification and replacement of the OEM speedometer are outside the project scope.

## Current status

The Windows simulator runs the LVGL widgets demo at 800 × 480 in RGB565. Build, startup, rendering, and mouse input have been verified. The MotoSync dashboard, portable cluster logic, security validation, mock interfaces, and automated tests are planned. [Simulator baseline evidence](docs/test_evidence/simulator_baseline.md)

## Build and run the desktop baseline

Clone the repository and initialize its pinned LVGL submodule with these commands.

```powershell
git clone --recurse-submodules https://github.com/DivyaRanjith06/MotoSync.git
Set-Location MotoSync
```

For an existing checkout with a missing submodule, run `git submodule update --init --recursive` from the repository root.

The verified Windows build used an x64 Visual Studio Build Tools developer environment, CMake, Ninja, Python with `pcpp`, and SDL2 already installed by vcpkg for `x64-windows`. The commands below reproduce that setup with an existing dependency installation at `simulator/vcpkg_installed`. Clean-machine dependency provisioning remains unverified.

From the repository root, make the Visual Studio bundled CMake available in the developer shell. Set the PowerShell variables `$ninjaExe`, `$vcpkgToolchain`, and `$pythonExe` to the local paths for Ninja, `vcpkg.cmake`, and the Python interpreter with `pcpp`.

```powershell
$installed = (Resolve-Path simulator/vcpkg_installed).Path
cmake -S simulator -B simulator/build-migration -G Ninja `
  "-DCMAKE_MAKE_PROGRAM=$ninjaExe" "-DCMAKE_TOOLCHAIN_FILE=$vcpkgToolchain" `
  "-DVCPKG_INSTALLED_DIR=$installed" -DVCPKG_MANIFEST_INSTALL=OFF `
  -DVCPKG_TARGET_TRIPLET=x64-windows -DLV_FETCH_DEPENDENCIES=OFF `
  "-DPython_EXECUTABLE=$pythonExe" -DCMAKE_BUILD_TYPE=Debug `
  "-DCMAKE_C_FLAGS_DEBUG=/Z7 /Ob0 /Od /RTC1" `
  "-DCMAKE_CXX_FLAGS_DEBUG=/Z7 /Ob0 /Od /RTC1"
cmake --build simulator/build-migration --parallel 6
Set-Location simulator
& .\build-migration\bin\lvgl_simulator.exe
```

A successful launch prints this startup line.

```text
LVGL display: 800 x 480, RGB565 (0x12), 2 bytes/pixel
```

## Documentation

- [Project context and workstreams](PROJECT_CONTEXT.md)
- [Repository development instructions](AGENTS.md)
- [System architecture](docs/architecture/system_architecture.md)
- [Requirements](docs/requirements/requirements.md) and [open integration decisions](docs/requirements/open_decisions.md)
- [Upstream simulator README](simulator/README.md) and [upstream attribution](UPSTREAM.md)
