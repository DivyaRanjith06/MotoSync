# MotoSync — Security Features

MotoSync combines an Android navigation app, ESP32 vehicle firmware and an Arduino_GFX motorcycle display. The system is a supplementary engineering prototype. This repository develops three security features for its existing communication paths.

| Feature | Scope | Implementation status |
| --- | --- | --- |
| F1 Secure Packet and Command Validation | Validate existing BLE payloads and bounded UART records. Reject malformed input with bounded, redacted diagnostics. | C++ and Kotlin BLE validators, C++ UART parser, and saturating rejection counters verified on the host. Live adapters and firmware contract checks are pending. |
| F2 Communication Freshness and Fail-Safe Handling | Use monotonic receive time for navigation and telemetry, invalidate state on disconnect, and request local haptic cancellation. | The portable signal model and its tests are present. Expiry and cancellation logic are pending. |
| F3 Android Sensitive-Data Protection | Check artifacts for credential exposure, protect ride history and backups, make deletion consistent, and redact BLE diagnostics. | The source audit is recorded. Android changes and device verification are pending. |

## Integration boundaries

The Android GATT link and controller-to-controller UART keep their present UUIDs and wire formats. Security modules sit at the receive, state-update, actuation, storage and release boundaries. Android UI, routing and Arduino_GFX rendering stay with the existing application and firmware. [Project context and integration plan](PROJECT_CONTEXT.md)

## Repository and host tests

| Path | Purpose |
| --- | --- |
| `core/interfaces/` | Portable signal representation |
| `core/cluster_security/` | C++ BLE and UART validators with rejection counters |
| `kotlin/validation/` | Standalone Kotlin/JVM BLE validator |
| `tests/` | Standalone CMake/CTest targets, Kotlin tests and shared BLE fixtures |
| `docs/security/` | Audit evidence, threat analysis, requirements and verification |

Use C++17, CMake and Ninja from a developer shell. Windows examples use x64 MSVC. Build outputs are ignored.

~~~powershell
foreach ($config in @('Debug', 'Release')) {
    $out = "build/f1-$config"
    cmake -S tests -B $out -G Ninja "-DCMAKE_BUILD_TYPE=$config" `
      "-DCMAKE_TRY_COMPILE_CONFIGURATION=$config" `
      "-DCMAKE_CXX_FLAGS_DEBUG=/Z7 /Ob0 /Od /RTC1"
    if ($LASTEXITCODE -ne 0) { throw 'Configuration failed' }
    cmake --build $out
    if ($LASTEXITCODE -ne 0) { throw 'Build failed' }
    ctest --test-dir $out --verbose
    if ($LASTEXITCODE -ne 0) { throw 'Tests failed' }
}
~~~

Run Kotlin with the workspace-local Kotlin 2.2.10 and JDK 17 from SEC-04. The following also compares each BLE decision with the C++ Debug and Release outputs.

~~~powershell
$jdk = (Get-ChildItem build/sec04-tools/jdk -Directory | Select-Object -First 1).FullName
$kotlin = (Resolve-Path build/sec04-tools/kotlin/kotlinc).Path
$java = Join-Path $jdk bin/java.exe
$stdlib = Join-Path $kotlin lib/kotlin-stdlib.jar
$out = 'build/f1-kotlin'
New-Item -ItemType Directory -Force -Path $out | Out-Null
& $java -cp "$kotlin/lib/*" org.jetbrains.kotlin.cli.jvm.K2JVMCompiler `
    -no-stdlib -no-reflect -classpath $stdlib -jvm-target 17 -d "$out/validation-tests.jar" `
    kotlin/validation/BlePayloadValidation.kt tests/kotlin/BlePayloadValidationTest.kt
if ($LASTEXITCODE -ne 0) { throw 'Kotlin compilation failed' }
& $java -cp "$out/validation-tests.jar;$stdlib" motosync.security.BlePayloadValidationTestKt `
    tests/fixtures/ble_payloads.tsv "$out/ble-decisions.txt"
if ($LASTEXITCODE -ne 0) { throw 'Kotlin tests failed' }
foreach ($config in @('Debug', 'Release')) {
    cmake -E compare_files "build/f1-$config/ble-decisions.txt" "$out/ble-decisions.txt"
    if ($LASTEXITCODE -ne 0) { throw "BLE decisions differ in $config" }
}
~~~

F1 host verification passed all three CTest targets in Debug and Release. Kotlin and both C++ builds agreed on 2,122 BLE inputs. UART tests verified 512 malformed records and 512 following recovery records, in addition to named checks. [Packet rules and integration hooks](docs/security/packet_validation.md) · [Verification evidence](docs/security/verification_matrix.md)

Validation checks message shape and permitted values. Freshness limits how long accepted values remain current. Peer authentication, cryptographic integrity and replay protection remain open risks. Final integration needs actual endpoint revisions, framing, limits, stop behaviour, and authorized device evidence. Cloud credential rotation and restrictions require owner-side release evidence. [Threat assessment](docs/security/TARA.md) · [Verification results and pending checks](docs/security/verification_matrix.md)
