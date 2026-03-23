#!/usr/bin/env python3
import argparse
import subprocess
import sys


def run(cmd):
    result = subprocess.run(cmd, capture_output=True, text=True)
    if result.returncode != 0:
        print(f"Error running: {' '.join(cmd)}", file=sys.stderr)
        print(result.stderr, file=sys.stderr)
        sys.exit(1)
    if result.stdout.strip():
        print(result.stdout.strip())
    return result


def main():
    parser = argparse.ArgumentParser(description="Checkout a git branch.")
    parser.add_argument("branch", help="Branch name to checkout")
    parser.add_argument("--no-stash", action="store_true",
                        help="Proceed without stashing current changes")
    args = parser.parse_args()

    if not args.no_stash:
        print("Stashing current changes...")
        run(["git", "stash", "--include-untracked"])

    print("Resetting to HEAD...")
    run(["git", "reset", "--hard"])

    print(f"Checking out branch: {args.branch}")
    run(["git", "checkout", args.branch])

    print("Updating submodules recursively...")
    run(["git", "submodule", "update", "--init", "--recursive"])


if __name__ == "__main__":
    main()
