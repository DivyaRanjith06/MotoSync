"""Check the exact Android patch base and the applied source structure."""

import argparse
from pathlib import Path
import subprocess
import xml.etree.ElementTree as ET


ROOT = Path(__file__).resolve().parents[1]
BASE = "a5fc4f8061d8436d5c4453c756da773c848e2ba8"
PATCH = ROOT / "docs" / "security" / "patches" / f"android-f3-{BASE[:7]}.patch"
REQUIRED = {
    ("file", "rides.json"),
    ("file", "rides.json.tmp"),
    ("sharedpref", "motosync_prefs.xml"),
    ("sharedpref", "motosync_prefs.xml.bak"),
}
SOURCES = {f"app/src/main/java/com/example/motosync/{name}.kt" for name in
           ("BleClusterLink", "ClusterLink", "MainActivity", "Navigation", "RideStore", "RideTracking")}
CHANGED = SOURCES | {".gitignore", "app/src/main/res/xml/backup_rules.xml",
                     "app/src/main/res/xml/data_extraction_rules.xml"}


def check(condition, description):
    if not condition:
        raise SystemExit(f"Failed: {description}")
    print(f"Passed: {description}")


def run_git(tree, *args):
    return subprocess.run(["git", "-C", str(tree), *map(str, args)], capture_output=True)


def exclusions(node):
    return {(child.get("domain"), child.get("path")) for child in node.findall("exclude")}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("android_tree", type=Path, help="Isolated Android checkout with the patch applied")
    tree = parser.parse_args().android_tree
    head = run_git(tree, "rev-parse", "HEAD")
    check(head.returncode == 0 and head.stdout.decode().strip() == BASE, "exact Android base")
    check(PATCH.read_bytes().startswith(f"Base-commit: {BASE}\n".encode()), "recorded patch base")
    check(run_git(tree, "apply", "--cached", "--check", PATCH).returncode == 0, "patch applies to original index")
    check(run_git(tree, "apply", "--reverse", "--check", PATCH).returncode == 0, "patch matches applied files")
    names = run_git(tree, "apply", "--numstat", PATCH)
    check(names.returncode == 0 and {line.split("\t")[2] for line in names.stdout.decode().splitlines()} == CHANGED,
          "only the nine intended Android files are patched")

    src = tree / "app" / "src" / "main"
    manifest = ET.parse(src / "AndroidManifest.xml").getroot().find("application")
    android = "{http://schemas.android.com/apk/res/android}"
    check(manifest is not None and manifest.get(android + "fullBackupContent") == "@xml/backup_rules" and
          manifest.get(android + "dataExtractionRules") == "@xml/data_extraction_rules", "manifest rule wiring")
    xml = src / "res" / "xml"
    backup = ET.parse(xml / "backup_rules.xml").getroot()
    rules = ET.parse(xml / "data_extraction_rules.xml").getroot()
    check(backup.tag == "full-backup-content" and exclusions(backup) == REQUIRED, "legacy backup exclusions")
    check(rules.tag == "data-extraction-rules" and exclusions(rules.find("cloud-backup")) == REQUIRED,
          "cloud backup exclusions")
    check(exclusions(rules.find("device-transfer")) == REQUIRED, "device-transfer exclusions")

    sources = src / "java" / "com" / "example" / "motosync"
    links = [(sources / name).read_text(encoding="utf-8") for name in ("BleClusterLink.kt", "ClusterLink.kt")]
    check(all("Protocol.toHex(" not in link and "diagnostics.summary()" in link for link in links),
          "real and demo diagnostic call sites use metadata")
    kotlin = [file.read_text(encoding="utf-8") for file in sources.glob("*.kt")]
    check(sum(text.count('"saved_rides"') for text in kotlin) == 1 and
          any('remove("saved_rides").commit()' in text for text in kotlin), "legacy preferences are removal-only")
    tracking = (sources / "RideTracking.kt").read_text(encoding="utf-8").partition("fun finish(): RideSummary?")[2]
    check(all(operation in tracking.split("// ---------------- Formatting")[0]
              for operation in ("track = track.toList()", "_track.clear()", "anchor = null", "recent.clear()")),
          "completed recorder buffer is released")
    apk = "app/build/outputs/apk/debug/app-debug.apk"
    check(run_git(tree, "ls-files", "--error-unmatch", apk).returncode == 0 and
          not (tree / apk).exists(), "tracked APK identified without materializing it")


if __name__ == "__main__":
    main()
