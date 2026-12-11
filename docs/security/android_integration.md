# Android integration guide

Use the single consolidated F1/F2/F3 patch on Android commit `a5fc4f8061d8436d5c4453c756da773c848e2ba8`. The patch includes the previous F3 work. Apply it directly to the pinned team source. [Pinned Android source](https://github.com/roboticengguseratvit/motosync/tree/a5fc4f8061d8436d5c4453c756da773c848e2ba8)

| Paths | Changes |
| --- | --- |
| `Protocol.kt`, `BleClusterLink.kt`, `ClusterLink.kt` | Check typed navigation and buzz codes before byte conversion. Encode street text at a complete UTF-8 boundary. Gate outgoing writes with F1. Gate incoming telemetry with F2, including F1 validation, and use the current GATT instance. Keep diagnostics byte-free in the real and demo paths. |
| `BleClusterLink.kt`, `MainActivity.kt`, `app/build.gradle.kts` | Invalidate on disconnect, poll at the next telemetry deadline, recheck elapsed time on foreground resume, and retire the link when its screen owner is disposed. Build-time properties set separate telemetry deadlines. |
| `RideStore.kt`, `RideTracking.kt`, `MainActivity.kt`, backup XML rules | Keep the private JSON history authoritative, retire the duplicate preferences data, commit deletes atomically, and exclude history and temporary copies from backup and transfer. Legacy-only data is not imported because it may contain previously deleted rides. Local deletion leaves data already shared with Firestore outside its scope. |
| `Navigation.kt`, `.gitignore` | Redact provider failure text and exclude future APK/AAB artifacts. Remove the formerly tracked APK from the index separately. |

UUIDs, payload fields, navigation algorithms, dashboard and group-ride synchronization remain unchanged. F4 uses the firmware policy and native Android pairing. Add an Android bonding-flow change only if authorized device verification demonstrates that the existing flow cannot proceed with authenticated GATT.

## Apply on the integration branch

Set `$android` to the authorized clean Android checkout. Run from the package root:

~~~powershell
$patch = (Resolve-Path docs/security/patches/android-security-a5fc4f8.patch).Path
if ((git -C $android rev-parse HEAD) -ne 'a5fc4f8061d8436d5c4453c756da773c848e2ba8') {
    throw 'Unexpected Android patch base'
}
git -C $android apply --check $patch
if ($LASTEXITCODE -ne 0) { throw 'Patch preflight failed' }
git -C $android apply $patch
if ($LASTEXITCODE -ne 0) { throw 'Patch application failed' }
$destination = Join-Path $android app/src/main/java/motosync/security
New-Item -ItemType Directory -Force -Path $destination | Out-Null
Copy-Item -LiteralPath kotlin/validation/BlePayloadValidation.kt,kotlin/freshness/CommunicationFreshness.kt,kotlin/privacy/BleDiagnostics.kt,kotlin/privacy/RideHistory.kt -Destination $destination
git -C $android rm --cached -- app/build/outputs/apk/debug/app-debug.apk
if ($LASTEXITCODE -ne 0) { throw 'Tracked APK removal failed' }
~~~

Set positive millisecond Gradle properties `motosyncFuelFreshnessMs` and `motosyncBatteryFreshnessMs` to approved values from the actual update cadence and device behaviour. With either property absent, the adapter leaves real BLE telemetry unavailable. Demo behaviour and outgoing commands remain available. For Android builds use the pinned project's Gradle 9.6.0 wrapper, AGP 9.5.2, Kotlin 2.2.10, daemon JDK 25 and compile/target SDK 37, with minSdk 26. Use an authorized build environment for the project's existing SDK and Firebase configuration.

## Host checks

The Python scanner and tests use the standard library. Before removing the APK from the index, the optional static verifier can check the applied patch in a sparse source-only review checkout where the tracked APK is unmaterialized:

~~~powershell
python -B -m unittest discover -s tests -p test_release_scan.py -v
python -B tests/verify_android_privacy_patch.py $android --consolidated
~~~

Use Kotlin 2.2.10 and a JDK 17 host. Set `$compilerDir` to the standalone `kotlinc` directory and `$jdkDir` to the JDK root. Run from the package root:

~~~powershell
$java = Join-Path $jdkDir bin/java.exe
$stdlib = Join-Path $compilerDir lib/kotlin-stdlib.jar
$out = 'build/security-final-kotlin'
New-Item -ItemType Directory -Force -Path $out | Out-Null
$sources = @(Get-ChildItem kotlin -Recurse -Filter '*.kt' | ForEach-Object FullName)
$tests = @(Get-ChildItem tests/kotlin -Filter '*.kt' | ForEach-Object FullName)
$protocol = Join-Path $android app/src/main/java/com/example/motosync/Protocol.kt
& $java -cp "$compilerDir/lib/*" org.jetbrains.kotlin.cli.jvm.K2JVMCompiler `
    -no-stdlib -no-reflect -classpath $stdlib -jvm-target 17 -d "$out/security-tests.jar" @sources @tests $protocol
if ($LASTEXITCODE -ne 0) { throw 'Kotlin host compilation failed' }
$classpath = "$out/security-tests.jar;$stdlib"
& $java -cp $classpath motosync.security.BlePayloadValidationTestKt tests/fixtures/ble_payloads.tsv "$out/ble-decisions.txt"
if ($LASTEXITCODE -ne 0) { throw 'Validation tests failed' }
& $java -cp $classpath motosync.security.CommunicationFreshnessTestKt tests/fixtures/ble_freshness.tsv "$out/freshness-decisions.txt"
if ($LASTEXITCODE -ne 0) { throw 'Freshness tests failed' }
& $java -cp $classpath motosync.security.AndroidPrivacyTestKt $out
if ($LASTEXITCODE -ne 0) { throw 'Privacy tests failed' }
& $java -cp $classpath motosync.security.AndroidProtocolPatchTestKt
if ($LASTEXITCODE -ne 0) { throw 'Patched protocol tests failed' }
~~~

## Device and release acceptance checklist

- [ ] Build with the pinned Android toolchain. Verify native pairing and protected GATT resumption with the supported phones and deployed firmware.
- [ ] Check valid navigation and haptics, street truncation, fresh telemetry, malformed and retired notifications, disconnect, expiry with no traffic, and foreground resume after sleep.
- [ ] Verify app upgrade with duplicate history, single and all-record deletion across restart, and backup and device transfer exclusions. Shared preferences backup policy applies at file granularity.
- [ ] Check real and demo diagnostics on device and verify that provider failures and BLE logs do not show private content.
- [ ] Obtain owner evidence for review, rotation or revocation of prior exposure and applicable restrictions. Scan the approved Git index and the exact artifact before distribution. Run `python tools/scan_release.py --repo <android-checkout> --artifact <apk-or-aab>`. Use a private approved-key hash list only after owner review. Firebase client configuration is handled separately from confidential tokens.

The source patch and JVM components were verified on the host. Android framework compilation, system backup/restore, live BLE, and credential restriction checks remain device or owner work.
