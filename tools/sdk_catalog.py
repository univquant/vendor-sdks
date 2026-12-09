#!/usr/bin/env python3
"""List or verify the recorded vendor SDK bundles."""

import argparse
import hashlib
import json
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]


def digest(path):
    with path.open("rb") as source:
        result = hashlib.sha256()
        for block in iter(lambda: source.read(1048576), b""):
            result.update(block)
    return result.hexdigest()


def manifest_digest(files):
    canonical = json.dumps(files, sort_keys=True, separators=(",", ":")).encode()
    return hashlib.sha256(canonical).hexdigest()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("action", choices=("list", "verify", "scan"))
    parser.add_argument("--sdk-root", type=Path, default=ROOT)
    parser.add_argument("--bundle", help="select one bundle")
    parser.add_argument("--release", help="select a recorded release instead of the active release")
    parser.add_argument("--payload-directory", type=Path, help="package path relative to --sdk-root for scan")
    args = parser.parse_args()
    sdk_root = args.sdk_root.resolve()
    if args.action == "scan":
        if args.bundle or args.release or not args.payload_directory or args.payload_directory.is_absolute():
            parser.error("scan requires a relative --payload-directory")
        payload = (sdk_root / args.payload_directory).resolve()
        if payload == sdk_root or not payload.is_relative_to(sdk_root) or not payload.is_dir():
            parser.error("payload directory must be a subdirectory of the SDK root")
        files = {}
        for path in sorted(payload.rglob("*")):
            if path.is_symlink():
                parser.error(f"SDK file must not be a symlink: {path.relative_to(payload)}")
            if path.is_file():
                files[path.relative_to(payload).as_posix()] = digest(path)
        if not files:
            parser.error("payload directory contains no files")
        print(json.dumps({"payload_directory": payload.relative_to(sdk_root).as_posix(),
                          "manifest_sha256": manifest_digest(files), "files": files}, indent=2))
        return 0
    if args.payload_directory:
        parser.error("--payload-directory requires scan")
    if args.release and not args.bundle:
        parser.error("--release requires --bundle")

    catalog = json.loads((ROOT / "sdk_catalog.json").read_text(encoding="utf-8"))
    if catalog["schema_version"] != 1:
        parser.error("unsupported catalog schema")
    bundles = catalog["bundles"]
    if args.bundle and args.bundle not in bundles:
        parser.error(f"unknown bundle {args.bundle}")
    issues = []
    for name in (args.bundle,) if args.bundle else bundles:
        bundle = bundles[name]
        version = args.release or bundle["active"]
        if version not in bundle["releases"]:
            parser.error(f"{name}: unrecorded release {version}")
        release = bundle["releases"][version]
        upstream = release.get("upstream_version") or "unidentified by vendor"
        print(f"{name} {version} | upstream package {upstream} | "
              f"{catalog['integration_platform']} | {', '.join(release['targets'])} | "
              f"{release['payload_directory']}")
        if args.action == "list":
            continue
        payload = (sdk_root / release["payload_directory"]).resolve()
        if not payload.is_relative_to(sdk_root):
            issues.append(f"{name}: payload directory is outside SDK root")
            continue
        files = release["files"]
        if manifest_digest(files) != release["manifest_sha256"]:
            issues.append(f"{name}: manifest SHA-256 mismatch")
            continue
        for relative, expected in files.items():
            path = (payload / relative).resolve()
            if not path.is_relative_to(payload) or not path.is_file():
                issues.append(f"{name}: missing or invalid {relative}")
            elif digest(path) != expected:
                issues.append(f"{name}: SHA-256 mismatch for {relative}")
    for issue in issues:
        print(issue)
    return int(bool(issues))


if __name__ == "__main__":
    raise SystemExit(main())
