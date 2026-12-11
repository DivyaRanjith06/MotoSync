# Firmware integration guide

The firmware package contains portable C++17 F1 validation, F2 freshness, F4 device access, the signal interface, six host test targets, and an optional benchmark. It uses the standard library. The deployed Arduino firmware and toolchain have not been built here.

## Minimum changes at the existing boundaries

| Hook | Integration action |
| --- | --- |
| Build | Transfer the supplied `core/` tree and build the four implementation files with the existing firmware. Preserve include paths. Confirm support for C++17 floating-point `std::from_chars` on the target. |
| Startup | Restore `BleDeviceAccess` through a versioned, atomic two-slot `BleDeviceStorage` adapter. Reconcile its opaque IDs against native persistent bonds. A missing or mismatched bond stays denied. A known clean first boot has an empty registry. Report unreadable state as a failure. |
| Pairing and enrollment | Require native LE Secure Connections, encryption, MITM-authenticated pairing and persistent native bonding. Bind one trusted owner approval to one selected pairing attempt and its authenticated bond incarnation. Check capacity before pairing, reject a third enrollment and clean up provisional or orphan bonds. Confirm the actual backend and supported authenticated association method. Leave protected access closed if those requirements cannot be met. |
| Protected BLE operations | Build `BleLinkEvidence` from the actual connection. Check F4 before command callbacks, read/subscription operations and per-peer outgoing telemetry. Include write-without-response and any prepare/execute path. Gate delivery through native authenticated GATT permissions too. Device names and observed addresses are discovery data. A stored bond alone grants no access. |
| BLE command dispatch | Capture the current F2 connection ID in the adapter. After F4 allows an operation, call `BleFreshness::receive()` once. It performs F1 validation internally. Process any cancellation result before dispatching an accepted command through its existing handler. Rejected bytes never reach application state or actuators. |
| UART receive | Confirm the existing terminator, optional CR, flag encodings, ADC maximum and physical domains. Feed each byte to `UartRecordValidator`, using a limit within its 512-byte buffer. Pass complete accepted records to `UartVehicleFreshness` and update vehicle state together. Keep this path separate from BLE. |
| Poll and disconnect | Supply monotonic time across timer wrap and choose approved per-signal and UART deadlines. Poll both trackers independently of traffic. Retire F2 on disconnect, loss of link security or revocation. Read signal status before consuming a value. |
| Haptic and bond removal | Hand the F2 cancellation request to the existing actuator owner. Drop queued remote effects and stop the active remote effect before applying replacement commands. Leave local actuation decisions with their existing owner. After registry revocation, retire the link and remove the native bond. Keep it denied while native cleanup is retried. |

Keep BLE UUIDs, message bytes and UART layout unchanged. The supplied UART record is `DATA,ax,ay,az,gx,gy,gz,temp,lux,lat,lon,speed,gpsFix,sound,fuelRaw,fuelPercent,mpuOK,lightOK`. Use confirmed transport and hardware values in production. A failed registry write closes the live policy. If the outcome cannot be established on restart, report storage unavailable and keep access closed. No native callback, hardware input for owner approval, or bond-store API has been assumed.

## Host checks

From a C++17 developer shell with CMake and Ninja, run both configurations:

~~~powershell
foreach ($config in @('Debug', 'Release')) {
    $out = "build/security-final-$config"
    cmake -S tests -B $out -G Ninja "-DCMAKE_BUILD_TYPE=$config" `
        "-DCMAKE_TRY_COMPILE_CONFIGURATION=$config" "-DCMAKE_CXX_FLAGS_DEBUG=/Z7 /Ob0 /Od /RTC1"
    if ($LASTEXITCODE -ne 0) { throw 'Configuration failed' }
    cmake --build $out
    if ($LASTEXITCODE -ne 0) { throw 'Build failed' }
    ctest --test-dir $out --verbose
    if ($LASTEXITCODE -ne 0) { throw 'Tests failed' }
}
~~~

The Debug flags above are for MSVC. Use your compiler's Debug defaults on other toolchains.

## Hardware acceptance checklist

- [ ] Build with the deployed ESP32/Arduino revisions and verify numeric conversion, memory, timing, UART framing and sensor flag policies.
- [ ] Enroll two phones through the verified owner path. Refuse unknown, insecure, third and revoked peers before protected dispatch or telemetry. Verify bond identity through privacy-address rotation, reconnect, restart and replacement.
- [ ] Check valid legacy payloads, malformed inputs, stream overflow recovery and independent UART measurements.
- [ ] Confirm real deadlines and monotonic timer behavior. Test immediate disconnect/revocation invalidation, physical haptic cancellation, queued-output retirement and loss of security.
- [ ] Exercise a restart and persistence failures, confirm redacted diagnostics, and verify failed native unbonding cannot grant access.

The host policy requires evidence from the native link. Authenticate actual device connections before enabling deployment. Application-layer cryptographic message integrity and replay protection remain outside this package.
