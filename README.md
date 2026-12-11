# MotoSync — Security Features

MotoSync combines an Android navigation app, ESP32 vehicle firmware and an Arduino_GFX motorcycle display. The system is a supplementary engineering prototype. This repository develops three security features for its existing communication paths.

| Feature | Scope | Implementation status |
| --- | --- | --- |
| F1 Secure Packet and Command Validation | Validate existing BLE payloads and bounded UART records. Reject malformed input with bounded, redacted diagnostics. | Portable BLE payload checks and host tests are present. UART parsing, diagnostics and live adapters are pending. |
| F2 Communication Freshness and Fail-Safe Handling | Use monotonic receive time for navigation and telemetry, invalidate state on disconnect, and request local haptic cancellation. | The portable signal model and its tests are present. Expiry and cancellation logic are pending. |
| F3 Android Sensitive-Data Protection | Check artifacts for credential exposure, protect ride history and backups, make deletion consistent, and redact BLE diagnostics. | The source audit is recorded. Android changes and device verification are pending. |

## Integration boundaries

The Android GATT link and controller-to-controller UART keep their present UUIDs and wire formats. Security modules sit at the receive, state-update, actuation, storage and release boundaries. Android UI, routing and Arduino_GFX rendering stay with the existing application and firmware. [Project context and integration plan](PROJECT_CONTEXT.md)

## Repository and host tests

| Path | Purpose |
| --- | --- |
| `core/interfaces/` | Portable signal representation |
| `core/cluster_security/` | Portable BLE payload checks |
| `tests/` | Standalone CMake/CTest targets |
| `docs/security/` | Audit evidence, threat analysis, requirements and verification |

Use C++17, CMake and Ninja from a developer shell. Windows examples use x64 MSVC. Build outputs are ignored.

~~~powershell
foreach ($config in @('Debug', 'Release')) {
    $out = "build/security-$($config.ToLowerInvariant())"
    cmake -S tests -B $out -G Ninja "-DCMAKE_BUILD_TYPE=$config" `
      "-DCMAKE_TRY_COMPILE_CONFIGURATION=$config" `
      "-DCMAKE_CXX_FLAGS_DEBUG=/Z7 /Ob0 /Od /RTC1"
    if ($LASTEXITCODE -ne 0) { throw 'Configuration failed' }
    cmake --build $out
    if ($LASTEXITCODE -ne 0) { throw 'Build failed' }
    ctest --test-dir $out --output-on-failure
    if ($LASTEXITCODE -ne 0) { throw 'Tests failed' }
}
~~~

Validation checks message shape and permitted values. Freshness limits how long accepted values remain current. Peer authentication, cryptographic integrity and replay protection remain open risks. Final integration needs actual endpoint revisions, framing, limits, stop behaviour, and authorized device evidence. Cloud credential rotation and restrictions require owner-side release evidence. [Threat assessment](docs/security/TARA.md) · [Verification results and pending checks](docs/security/verification_matrix.md)
