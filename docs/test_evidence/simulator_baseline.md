# Desktop simulator baseline evidence

## Baseline and environment

| Item | Verified baseline |
| --- | --- |
| MotoSync commit | `c841ac45e884783504c800f5791fb6496fcb7bce` |
| LVGL version and pin | 9.6.0 at `e6a0df58de371b0dade6951a13217c0b7126ee4c` |
| Host and compiler | Windows 11, Visual Studio Build Tools 2026, x64 MSVC |
| Build tools | CMake 4.3.1-msvc1, Ninja 1.13.2 |
| Configuration parsing | Python 3.15 with pcpp 1.30 |
| Dependency resolution | vcpkg manifest mode, `x64-windows`, SDL2 2.32.10 reused from the installed packages |
| Build settings | Debug with `/Z7 /Ob0 /Od /RTC1` for C and C++, dependency installation and fetching disabled for the verified build |

The post-migration check configured a new `simulator/build-migration/` directory in the existing workspace and reused the local vcpkg installation. [Build and launch commands](../../README.md#build-and-run-the-desktop-baseline)

## Recorded results

| Check | Observed result |
| --- | --- |
| Post-migration configure, compile, and link | Passed. The Debug executable and SDL2 debug DLL were present. |
| Post-migration startup | Passed. The startup diagnostic reported 800 × 480, RGB565, and 2 bytes per pixel. |
| Desktop SDL rendering and mouse input | Passed during the earlier simulator verification. Clicking the Analytics tab displayed its chart. |
| Independent SDL texture format and dimensions | Unverified. |
| Physical display, embedded performance, and firmware RGB565 handling | Unverified. |
| Clean recursive clone build and clean-machine dependency provisioning | Unverified. |
| MotoSync feature and automated test coverage | Planned. This evidence covers the desktop simulator baseline. |

The simulator printed this startup diagnostic.

```text
LVGL display: 800 x 480, RGB565 (0x12), 2 bytes/pixel
```

The post-migration build reported 78 upstream MSVC C5287 mixed-enum warnings and completed successfully with warnings enabled.
