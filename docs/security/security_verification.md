# Final security verification

The personal repository implements four security features. The TARA retains eight threats and the requirements register retains fourteen IDs. The integration packages contain host-verified code and instructions for the existing endpoints. Native BLE, embedded runtime, Android framework, and credential-owner checks are separate deployment gates. [Threat assessment](TARA.md) · [Requirements](security_requirements.md) · [Verification matrix](verification_matrix.md)

## Source review and tests

- The Android sender could narrow an invalid integer to a supported command or cut a UTF-8 code point at the 20-byte street boundary. The consolidated patch gates typed command values and reuses the tested bounded encoder.
- Android telemetry could remain marked known after disconnect and callbacks were forwarded without preserving the GATT identity. The patch links notifications to their GATT instance, retires telemetry on disconnect and applies F2 expiry on the Android monotonic clock. A foreground refresh accounts for time spent asleep.
- The reviewed C++ UART conversion and buffer guards, F2 elapsed-time arithmetic, F3 storage and redaction policy, and F4 durable registry gates remain in use. Firmware support for floating-point conversion and storage atomicity still requires testing on the deployed toolchain.

The combined host test sends synthetic GATT events through F4 authorization, F1 validation, F2 freshness and a stand-in for the existing dispatch. Its 16 checks verify that unauthorized and malformed packets cannot change accepted navigation, refresh its timestamp, or enqueue a buzz. Expiry, disconnect and revocation each cancel applicable remote work once. Host tests do not exercise physical haptics.

Fresh x64 MSVC/Ninja Debug and Release builds passed six CTest targets in each configuration. They include 65 F4 checks, 12 UART freshness checks, and 59 named UART parser checks plus 512 malformed records and 512 recovery records. The Kotlin suites passed with Kotlin 2.2.10 and Temurin 17.0.21.1. Cross-language traces matched for 2,122 BLE validation inputs and 62 freshness events in both configurations. The Kotlin tests passed 12 encoder checks and nine privacy scenarios. The standalone test against patched `Protocol.kt` passed eight checks. Python 3.15 passed ten scanner tests, 13 F3 patch checks and 19 consolidated patch checks.

Both ZIPs rebuilt byte-for-byte and passed the artifact scan. The extracted firmware package passed all six Release host tests. Its first configuration hit MSVC C1902 in CMake's default Debug compiler probe. The explicit Release probe and documented Debug `/Z7` setting resolved it. The extracted Android package passed all four JVM entry points, ten scanner tests and 19 consolidated patch checks.

## Desktop benchmark

The measurements below belong to the published pre-integration baseline. UART parser performance and object sizes for the repository-specific corrections need a new benchmark before reuse. [Correction evidence](verification_matrix.md#pinned-integration-corrections)

Measured on Windows x64 build 26300, Intel Core i7-1255U with 12 logical processors visible to the process, MSVC 19.52.37032.0 and Ninja Release. The harness batches calls on one thread under `std::chrono::steady_clock`. Each operation had a warmup of 5% of one trial followed by five timed trials. The results include loop and checksum accumulation overhead and exclude I/O, BLE, storage and logging. F2 polling reports steady-state cost. A single expiry was processed in warmup.

| Operation | Iterations per trial | Median ns/op | Min–max ns/op |
| --- | ---: | ---: | ---: |
| F1 BLE validation, alternating navigation and street | 2,000,000 | 15.49 | 15.30–16.83 |
| F1 UART parsing, one 55-byte record including terminator | 200,000 | 961.72 | 944.58–978.36 |
| F2 navigation update, including F1 validation | 1,000,000 | 10.36 | 8.94–11.79 |
| F2 periodic poll | 1,000,000 | 1.94 | 1.94–2.15 |
| F4 lookup, alternating enrolled and unknown peers | 2,000,000 | 2.99 | 2.87–3.17 |

| Buffer or object | Bytes |
| --- | ---: |
| F1 UART assembly buffer | 512 |
| `UartRecordValidator` | 696 |
| `RejectionCounters` | 22 |
| `UartVehicleFreshness` | 144 |
| `BleFreshness` | 160 |
| `BleDeviceRegistry` | 34 |
| `BleDeviceAccess` | 72 |

These are desktop ABI sizes and timings. Object sizes exclude external storage, call-stack usage, and the BLE stack. The Kotlin diagnostics keep at most eight metadata events and two saturating counters. JVM heap use and ESP32 execution were not measured.

After configuring Release at the published baseline, reproduce the historical measurements with:

~~~powershell
cmake --build build/security-final-Release --target security_benchmark
& build/security-final-Release/security_benchmark.exe
~~~

Run the [Android host instructions](android_integration.md#host-checks) with the applied Protocol file. Compare each `ble-decisions.txt` and `freshness-decisions.txt` under `build/security-final-Debug` and `build/security-final-Release` against the corresponding output under `build/security-final-kotlin` using `cmake -E compare_files`.

## Transfer strategy

Generate the two corrected source ZIPs with `python -B tools/package_security.py --out build/security-compatibility-delivery`. Each contains an exact source allowlist and a SHA-256 manifest. Build outputs, archived work, locally installed tools, credentials, and unrelated app sources stay outside both packages.

1. Identify the authorized integrated team commit containing the actual Android and firmware endpoints. In that checkout, create `security-features` from the verified team SHA using `git switch -c security-features <verified-team-sha>` when authorized.
2. Transfer the package files needed by the team tree. Apply the consolidated Android patch and the two firmware patches to their recorded bases. For a newer integrated revision, re-review the affected call sites and port the relevant changes. Prepare the independent Arduino sketch layouts and confirm target configuration.
3. Run the independent tests, inspect the team branch diff, and record the device acceptance and credential-owner evidence. Submit from the team history or its fork when publication is approved. The personal repository remains the source for the portable modules and verification material.

Tie the release checklist results to the firmware revisions, toolchain, Android build and device configurations. [Firmware checklist](firmware_integration.md#host-and-target-acceptance) · [Android checklist](android_integration.md#device-and-release-acceptance-checklist)
