#!/usr/bin/env python3
"""Build script for the Thermometer project."""

import argparse
import shutil
import subprocess
import sys
from pathlib import Path

ROOT_DIR = Path(__file__).parent.parent.resolve()

GMAKE = Path("C:/ti/ccs2041/ccs/utils/bin/gmake.exe")
MSP430_PROJECT_DIR = ROOT_DIR / "targets" / "msp430" / "CCS-Workspace" / "EOC-Thermo"

TARGETS = {
    "test": {
        "description": "Unit tests (GoogleTest)",
        "cmake_options": ["-DBUILD_TARGET_TEST=ON"],
        "build_dir": ROOT_DIR / "build" / "test",
        "executable": "unit_tests",
    },
    "sim": {
        "description": "Simulator (interactive)",
        "cmake_options": ["-DBUILD_TARGET_SIM=ON"],
        "build_dir": ROOT_DIR / "build" / "sim",
        "executable": "simulator",
    },
    "msp430": {
        "description": "MSP430 firmware (TI CCS)",
        "build_dir": MSP430_PROJECT_DIR,
    },
}


def run(cmd: list, cwd: Path) -> int:
    print(f">> {' '.join(str(c) for c in cmd)}")
    result = subprocess.run(cmd, cwd=cwd)
    return result.returncode


def run_gmake(build_dir: Path, target: str) -> int:
    """Run TI gmake with the given target, streaming output."""
    proc = subprocess.Popen(
        [str(GMAKE), target],
        cwd=build_dir,
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
    )
    for line in iter(proc.stdout.readline, b""):
        sys.stdout.buffer.write(line)
        sys.stdout.buffer.flush()
    proc.wait()
    return proc.returncode


def build_msp430(args) -> None:
    """Build the MSP430 target using CCS-generated makefiles."""
    config = args.ccs_config

    if not GMAKE.is_file():
        print(f"Error: gmake not found at {GMAKE}", file=sys.stderr)
        print("Install TI Code Composer Studio or update the GMAKE path.", file=sys.stderr)
        sys.exit(1)

    build_dir = MSP430_PROJECT_DIR / config
    if not build_dir.is_dir():
        print(f"Error: build directory not found: {build_dir}", file=sys.stderr)
        print(f"Run an initial '{config}' build from CCS IDE to generate the makefiles.", file=sys.stderr)
        sys.exit(1)

    if args.clean:
        print(f"Cleaning {config}...")
        rc = run_gmake(build_dir, "clean")
        if rc != 0:
            sys.exit(rc)

    print(f"Building MSP430 ({config})...")
    rc = run_gmake(build_dir, "all")
    if rc != 0:
        print(f"Build failed (exit code {rc})")
    sys.exit(rc)


def find_executable(build_dir: Path, name: str) -> Path | None:
    """Locate the built executable, checking subdirs (Debug/Release) on Windows."""
    candidates = [build_dir / name, build_dir / (name + ".exe")]
    for subdir in build_dir.iterdir() if build_dir.exists() else []:
        if subdir.is_dir():
            candidates += [subdir / name, subdir / (name + ".exe")]
    return next((p for p in candidates if p.is_file()), None)


def _remove_readonly(func, path, _):
    """Error handler for shutil.rmtree: clear read-only bit and retry."""
    import stat
    Path(path).chmod(stat.S_IWRITE)
    func(path)


def clean(build_dir: Path) -> None:
    if build_dir.exists():
        print(f"Removing {build_dir}")
        shutil.rmtree(build_dir, onerror=_remove_readonly)


def configure(build_dir: Path, cmake_options: list) -> int:
    build_dir.mkdir(parents=True, exist_ok=True)
    cmd = ["cmake", str(ROOT_DIR)] + cmake_options
    return run(cmd, cwd=build_dir)


def build(build_dir: Path) -> int:
    cmd = ["cmake", "--build", ".", "--parallel"]
    return run(cmd, cwd=build_dir)


def main():
    parser = argparse.ArgumentParser(description="Build the Thermometer project.")
    parser.add_argument(
        "target",
        choices=list(TARGETS.keys()),
        help="Target to build: " + ", ".join(f"{k} ({v['description']})" for k, v in TARGETS.items()),
    )
    parser.add_argument(
        "--configure-only",
        action="store_true",
        help="Run CMake configure step only, skip build.",
    )
    parser.add_argument(
        "--run",
        action="store_true",
        help="Run the target executable after a successful build.",
    )
    parser.add_argument(
        "--clean",
        action="store_true",
        help="Remove the build directory before configuring (clean build).",
    )
    parser.add_argument(
        "--ccs-config",
        choices=["Debug", "Release"],
        default="Debug",
        help="CCS build configuration for the msp430 target (default: Debug).",
    )
    args = parser.parse_args()

    if args.target == "msp430":
        build_msp430(args)
        return

    target = TARGETS[args.target]
    build_dir = target["build_dir"]

    if args.clean:
        clean(build_dir)

    print(f"\n=== Configuring: {args.target} ===")
    rc = configure(build_dir, target["cmake_options"])
    if rc != 0:
        print(f"Configuration failed (exit code {rc})")
        sys.exit(rc)

    if args.configure_only:
        print("Configure-only mode — skipping build.")
        return

    print(f"\n=== Building: {args.target} ===")
    rc = build(build_dir)
    if rc != 0:
        print(f"Build failed (exit code {rc})")
        sys.exit(rc)

    print(f"\nBuild succeeded. Artifact: {build_dir / target['executable']}")

    if args.run:
        print(f"\n=== Running: {args.target} ===")
        exe = find_executable(build_dir, target["executable"])
        if exe is None:
            print(f"Executable '{target['executable']}' not found under {build_dir}")
            sys.exit(1)
        try:
            rc = run([exe], cwd=build_dir)
        except KeyboardInterrupt:
            print("\nInterrupted.")
            sys.exit(0)
        if rc != 0:
            print(f"Run failed (exit code {rc})")
            sys.exit(rc)


if __name__ == "__main__":
    main()
