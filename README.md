# MotoSync — Security Features

MotoSync combines an Android navigation app, ESP32 vehicle firmware and an Arduino_GFX motorcycle display. The system is a supplementary engineering prototype. This repository develops three security features for its existing communication paths.

| Feature | Scope | Implementation status |
| --- | --- | --- |
| F1 Secure Packet and Command Validation | Validate existing BLE payloads and bounded UART records. Reject malformed input with bounded, redacted diagnostics. | C++ and Kotlin BLE validators, C++ UART parser, and saturating rejection counters verified on the host. Live adapters and firmware contract checks are pending. |
| F2 Communication Freshness and Fail-Safe Handling | Use monotonic receive time for navigation and telemetry, invalidate state on disconnect, and request local haptic cancellation. | C++ and Kotlin freshness logic exercised on the host. Firmware and Android adapters and physical stopping checks are pending. |
| F3 Android Sensitive-Data Protection | Check artifacts for credential exposure, protect ride history and backups, make deletion consistent, and redact BLE diagnostics. | Release scanner and Kotlin privacy logic verified on the host. Android integration patch prepared and checked against its pinned base. Device checks and owner release evidence are pending. |
| F4 Restricted BLE Device Access | Allow up to two owner-approved bonded phones on currently authenticated and encrypted BLE links. | Portable C++ policy verified with simulated storage and link evidence. Native BLE and Android compatibility checks are pending. |

## Integration boundaries

The Android GATT link and controller-to-controller UART keep their present UUIDs and wire formats. Security modules sit at the receive, state-update, actuation, storage and release boundaries. Android UI, routing and Arduino_GFX rendering stay with the existing application and firmware. [Project context and integration plan](PROJECT_CONTEXT.md)

### F2 freshness and fail-safe hooks

- The BLE tracker maintains separate navigation, fuel and battery timestamps. A fresh fuel fault is reported as `Fault`. Accepted street, trip and haptic messages leave those timestamps unchanged. Navigation off clears guidance. Expiry marks the affected reading `Stale`. Disconnect clears all BLE readings and reconnect begins with unavailable state.
- Supply positive deadlines and nonnegative signed 64-bit monotonic milliseconds. Timestamp zero is valid. Poll independently of traffic because malformed and retired callbacks leave state and the clock watermark untouched. A reading expires when elapsed time reaches its deadline. Subtract timestamps to avoid overflow from adding deadlines. An observed negative or regressed clock clears that tracker's state and requests cancellation if remote work may be pending. Recovery needs a good time at or above the last observed time and a new accepted reading. If the clock source is reset, recreate the tracker after retiring old callback routes.
- On **ESP32**, capture the ID returned by `connect()` in each connection's callbacks, pass it to `receive()` and `disconnect()`, and serialize them with periodic `poll()`. Use a source that supplies monotonic time across timer wraps. Dispatch only `Applied` input. Deliver cancellation before dispatching replacement work and have the existing actuator owner drop queued remote effects and stop the active remote effect. Keep local actuation outside that path.
- On **Android**, attach the local ID to the actual GATT connection in `BleClusterLink.kt` and forward fuel/battery notifications with that captured ID. Process disconnect and periodic polls on the same serialized owner, using Android's monotonic clock. Read status before treating telemetry as current and retain the existing fuel-fault interpretation. Keep outgoing navigation encoding and UI unchanged.
- Feed accepted F1 UART records into the separate C++ UART freshness tracker and poll it independently. BLE lifecycle events never update its vehicle record. Confirm device deadlines, timer behavior and cancellation latency during integration.

Freshness measures time since local receipt and acceptance. The sender's original message age remains unknown, and replay protection is outside F2. [Verification evidence](docs/security/verification_matrix.md#f2-host-evidence)

### F3 Android privacy

The release scanner checks Git-tracked source and explicitly selected packages. Android integration keeps the existing ride file authoritative, removes the legacy preferences copy, and replaces raw BLE diagnostics with bounded metadata. The Android patch and credential-owner release checks are documented separately. [F3 source review and integration](docs/security/android_privacy.md)

### F4 restricted BLE device access

The cluster policy requires a current authenticated, encrypted LE Secure Connections link and a durable owner-approved enrollment. Lost link security or revocation closes protected access before command validation and freshness handling. Native pairing is the first Android integration path. [F4 policy and firmware contract](docs/security/ble_device_access.md)

## Repository and host tests

| Path | Purpose |
| --- | --- |
| `core/interfaces/` | Portable signal representation |
| `core/cluster_security/` | C++ validation, rejection counters, BLE/UART freshness and BLE device access |
| `kotlin/validation/` | Standalone Kotlin/JVM BLE validator |
| `kotlin/freshness/` | Standalone Kotlin/JVM BLE freshness tracker |
| `kotlin/privacy/` | Local ride-history policy and redacted diagnostics |
| `tools/scan_release.py` | Redacted credential and artifact release checks |
| `tests/` | Standalone CMake/CTest targets, Kotlin tests and shared BLE fixtures |
| `docs/security/` | Audit evidence, threat analysis, requirements and verification |

Use C++17, CMake and Ninja from a developer shell. Windows examples use x64 MSVC. Build outputs are ignored.

~~~powershell
foreach ($config in @('Debug', 'Release')) {
    $out = "build/f4-$config"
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

Run the standalone Kotlin validation, freshness and privacy suites with the workspace-local Kotlin 2.2.10 and JDK 17 from SEC-04. Compare the BLE validation and freshness decisions with both C++ builds.

~~~powershell
$jdk = (Get-ChildItem build/sec04-tools/jdk -Directory | Select-Object -First 1).FullName
$kotlin = (Resolve-Path build/sec04-tools/kotlin/kotlinc).Path
$java = Join-Path $jdk bin/java.exe
$stdlib = Join-Path $kotlin lib/kotlin-stdlib.jar
$out = 'build/f4-kotlin'
New-Item -ItemType Directory -Force -Path $out | Out-Null
& $java -cp "$kotlin/lib/*" org.jetbrains.kotlin.cli.jvm.K2JVMCompiler `
    -no-stdlib -no-reflect -classpath $stdlib -jvm-target 17 -d "$out/security-tests.jar" `
    kotlin/validation/BlePayloadValidation.kt kotlin/freshness/CommunicationFreshness.kt `
    kotlin/privacy/BleDiagnostics.kt kotlin/privacy/RideHistory.kt `
    tests/kotlin/BlePayloadValidationTest.kt tests/kotlin/CommunicationFreshnessTest.kt `
    tests/kotlin/AndroidPrivacyTest.kt
if ($LASTEXITCODE -ne 0) { throw 'Kotlin compilation failed' }
& $java -cp "$out/security-tests.jar;$stdlib" motosync.security.BlePayloadValidationTestKt `
    tests/fixtures/ble_payloads.tsv "$out/ble-decisions.txt"
if ($LASTEXITCODE -ne 0) { throw 'Kotlin BLE validation tests failed' }
& $java -cp "$out/security-tests.jar;$stdlib" motosync.security.CommunicationFreshnessTestKt `
    tests/fixtures/ble_freshness.tsv "$out/freshness-decisions.txt"
if ($LASTEXITCODE -ne 0) { throw 'Kotlin freshness tests failed' }
& $java -cp "$out/security-tests.jar;$stdlib" motosync.security.AndroidPrivacyTestKt $out
if ($LASTEXITCODE -ne 0) { throw 'Kotlin privacy tests failed' }
foreach ($config in @('Debug', 'Release')) {
    foreach ($decisions in @('ble-decisions.txt', 'freshness-decisions.txt')) {
        cmake -E compare_files "build/f4-$config/$decisions" "$out/$decisions"
        if ($LASTEXITCODE -ne 0) { throw "$decisions differ in $config" }
    }
}
~~~

Run the scanner's synthetic tests with `python -B -m unittest discover -s tests -p test_release_scan.py -v`. After applying the Android patch in an isolated checkout, run `python -B tests/verify_android_privacy_patch.py <android-checkout>`.

F1 host verification passed all three CTest targets in Debug and Release. Kotlin and both C++ builds agreed on 2,122 BLE inputs. UART tests verified 512 malformed records and 512 following recovery records, in addition to named checks. [Packet rules and integration hooks](docs/security/packet_validation.md) · [Verification evidence](docs/security/verification_matrix.md)

F2 host verification passed all four CTest targets in Debug and Release and both Kotlin JVM suites. All three runs matched on 62 shared BLE freshness events. Each C++ run passed 12 UART freshness and isolation checks. Host deadlines are synthetic. [F2 evidence](docs/security/verification_matrix.md#f2-host-evidence)

F3 passed 10 scanner tests, nine Kotlin privacy scenarios, and 13 static Android patch checks. F1 and F2 regressions passed in Debug, Release and Kotlin. Android build, backup, transfer and device behaviour remain open. [F3 evidence](docs/security/verification_matrix.md#f3-host-evidence)

F4 passed 65 policy checks in each C++ build. All five CTest targets passed in Debug and Release, along with the existing Kotlin and Python suites. [F4 evidence](docs/security/verification_matrix.md#f4-host-evidence)

Final integration needs actual endpoint revisions, framing, limits, stop behaviour, and authorized device evidence. Native BLE peer authentication remains unverified in firmware. Application-layer cryptographic integrity and replay protection remain residual risks. Cloud credential rotation and restrictions require owner-side release evidence. [Threat assessment](docs/security/TARA.md) · [Verification results and pending checks](docs/security/verification_matrix.md)
