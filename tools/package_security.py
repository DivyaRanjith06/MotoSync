"""Create deterministic, source-only MotoSync integration ZIPs."""

import argparse
import hashlib
import json
from pathlib import Path
import zipfile

from prepare_firmware_sketches import CORE, FIRMWARE_BASE, SKETCHES

ROOT = Path(__file__).resolve().parents[1]
ANDROID_BASE = "a5fc4f8061d8436d5c4453c756da773c848e2ba8"
SECURITY_BASE = "3fbe2d193c6c429b523471cd37fe7300a8da03bd"
FIXTURES = ("tests/fixtures/ble_payloads.tsv", "tests/fixtures/ble_freshness.tsv",
            "tests/fixtures/pinned_ble_payloads.tsv")
EVIDENCE = ("docs/security/TARA.md", "docs/security/security_requirements.md",
            "docs/security/verification_matrix.md")
FIRMWARE = CORE + tuple(SKETCHES.values()) + (
    "core/cluster_security/ble_device_access.h",
    "core/cluster_security/ble_device_access.cpp",
    "tools/prepare_firmware_sketches.py",
    "tests/CMakeLists.txt",
    "tests/benchmarks/security_benchmark.cpp",
    "tests/unit/signal_test.cpp",
    "tests/unit/ble_payload_validation_test.cpp",
    "tests/unit/uart_record_validation_test.cpp",
    "tests/unit/communication_freshness_test.cpp",
    "tests/unit/ble_device_access_test.cpp",
    "tests/unit/security_pipeline_test.cpp",
    "tests/unit/firmware_bridge_test.cpp",
    "docs/security/firmware_integration.md",
    "docs/security/packet_validation.md",
    "docs/security/ble_device_access.md",
) + FIXTURES + EVIDENCE
ANDROID = (
    "kotlin/validation/BlePayloadValidation.kt",
    "kotlin/validation/ReconnectSettings.kt",
    "kotlin/freshness/CommunicationFreshness.kt",
    "kotlin/privacy/BleDiagnostics.kt",
    "kotlin/privacy/RideHistory.kt",
    "tools/scan_release.py",
    "tests/kotlin/BlePayloadValidationTest.kt",
    "tests/kotlin/CommunicationFreshnessTest.kt",
    "tests/kotlin/AndroidPrivacyTest.kt",
    "tests/kotlin/AndroidProtocolPatchTest.kt",
    "tests/test_release_scan.py",
    "tests/verify_android_privacy_patch.py",
    "docs/security/android_integration.md",
    "docs/security/android_privacy.md",
    f"docs/security/patches/android-security-{ANDROID_BASE[:7]}.patch",
) + FIXTURES + EVIDENCE


def package(output, name, source_paths, guide, base):
    files = {path: (ROOT / path).read_bytes() for path in source_paths}
    files["README.md"] = (f"# MotoSync {name} integration package\n\n"
                          f"Start with the [integration guide]({guide}). "
                          "The manifest records the SHA-256 digest of each supplied file.\n").encode("utf-8")
    index = {path: hashlib.sha256(data).hexdigest() for path, data in sorted(files.items())}
    manifest = {"package": name, f"{name}_base": base, "security_baseline": SECURITY_BASE,
                "files_sha256": index}
    files["MANIFEST.json"] = (json.dumps(manifest, indent=2) + "\n").encode("utf-8")
    filename = output / f"motosync-{name}-security.zip"
    with zipfile.ZipFile(filename, "x") as archive:
        for path, data in sorted(files.items()):
            entry = zipfile.ZipInfo(path, date_time=(1980, 1, 1, 0, 0, 0))
            archive.writestr(entry, data, compress_type=zipfile.ZIP_DEFLATED)
    with zipfile.ZipFile(filename) as archive:
        if set(archive.namelist()) != set(files) or archive.testzip() is not None:
            raise RuntimeError(f"Archive verification failed for {filename.name}")
        for path, sha256 in index.items():
            if hashlib.sha256(archive.read(path)).hexdigest() != sha256:
                raise RuntimeError(f"Archive digest mismatch for {path}")
    print(f"{filename}: {len(files)} files, SHA-256 {hashlib.sha256(filename.read_bytes()).hexdigest()}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--out", type=Path, default=ROOT / "build/security-compatibility-delivery")
    args = parser.parse_args()
    args.out.mkdir(parents=True, exist_ok=True)
    if any((args.out / f"motosync-{name}-security.zip").exists() for name in ("firmware", "android")):
        parser.error("Output already contains a security package")
    package(args.out, "firmware", FIRMWARE, "docs/security/firmware_integration.md", FIRMWARE_BASE)
    package(args.out, "android", ANDROID, "docs/security/android_integration.md", ANDROID_BASE)


if __name__ == "__main__":
    main()
