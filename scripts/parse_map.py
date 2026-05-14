#!/usr/bin/env python3
"""Parse an MSP430 linker .map file and display memory usage, module breakdown,
and largest functions (user code only)."""

import argparse
import re
import sys


def parse_memory_configuration(lines):
    """Parse MEMORY CONFIGURATION section. Return list of dicts for RAM and FRAM."""
    in_section = False
    regions = []
    for line in lines:
        if line.strip() == "MEMORY CONFIGURATION":
            in_section = True
            continue
        if in_section and line.strip().startswith("------"):
            continue
        if in_section and line.strip().startswith("name"):
            continue
        if in_section and line.strip() == "":
            if regions:
                break
            continue
        if in_section:
            parts = line.split()
            if len(parts) >= 6:
                name = parts[0]
                if name in ("RAM", "FRAM"):
                    regions.append({
                        "name": name,
                        "origin": int(parts[1], 16),
                        "size": int(parts[2], 16),
                        "used": int(parts[3], 16),
                        "unused": int(parts[4], 16),
                    })
    return regions


def parse_module_summary(lines):
    """Parse MODULE SUMMARY section. Return list of (group, modules, subtotal) tuples
    and grand_total dict."""
    in_section = False
    groups = []
    current_group = None
    current_modules = []
    grand_total = None

    for line in lines:
        if line.strip() == "MODULE SUMMARY":
            in_section = True
            continue
        if not in_section:
            continue
        stripped = line.strip()

        # End of section: blank line after grand total
        if stripped.startswith("LINKER GENERATED"):
            break

        # Group header like .\  or .\0_app\
        match = re.match(r"^\s{4}(\.\\.*)$", line)
        if match:
            if current_group is not None:
                groups.append((current_group, current_modules, None))
            current_group = match.group(1)
            current_modules = []
            continue

        # Module line like:  main.obj   12   0   24
        match = re.match(r"^\s{7}(\S+\.obj)\s+(\d+)\s+(\d+)\s+(\d+)", line)
        if match:
            current_modules.append({
                "name": match.group(1),
                "code": int(match.group(2)),
                "ro_data": int(match.group(3)),
                "rw_data": int(match.group(4)),
            })
            continue

        # Subtotal line
        match = re.match(r"^\s+Total:\s+(\d+)\s+(\d+)\s+(\d+)", line)
        if match:
            subtotal = {
                "code": int(match.group(1)),
                "ro_data": int(match.group(2)),
                "rw_data": int(match.group(3)),
            }
            if current_group is not None:
                groups.append((current_group, current_modules, subtotal))
                current_group = None
                current_modules = []
            continue

        # Grand total line
        match = re.match(r"^\s+Grand Total:\s+(\d+)\s+(\d+)\s+(\d+)", line)
        if match:
            grand_total = {
                "code": int(match.group(1)),
                "ro_data": int(match.group(2)),
                "rw_data": int(match.group(3)),
            }
            continue

        # Runtime library group header (single long path line)
        match = re.match(r"^\s{4}(\S+\.lib)\s*$", line)
        if match:
            if current_group is not None:
                groups.append((current_group, current_modules, None))
            current_group = match.group(1)
            current_modules = []
            continue

    return groups, grand_total


def parse_text_functions(lines):
    """Parse .text entries from SECTION ALLOCATION MAP. Return list of dicts."""
    in_text = False
    functions = []
    # Matches lines like: 0000c748  000000ce  hal_timer_msp430.obj (.text:compute_params)
    pattern = re.compile(
        r"^\s+[0-9a-f]+\s+([0-9a-f]+)\s+(\S+)\s+\(\.text(?::(?:_isr:)?(.+?))?\)"
    )

    for line in lines:
        if re.match(r"^\.text\s+", line):
            in_text = True
            continue
        if in_text and re.match(r"^\.\w+\s+", line):
            break
        if not in_text:
            continue

        match = pattern.match(line)
        if match:
            size = int(match.group(1), 16)
            module = match.group(2)
            func_name = match.group(3) if match.group(3) else "(anonymous)"
            functions.append({
                "size": size,
                "module": module,
                "function": func_name,
            })

    return functions


def get_excluded_modules(groups):
    """Collect module names from driverlib and runtime library groups."""
    excluded = set()
    for group_name, modules, _ in groups:
        if "driverlib" in group_name or ".lib" in group_name:
            for m in modules:
                excluded.add(m["name"])
    return excluded


def filter_user_functions(functions, excluded_modules):
    """Filter out runtime library and driverlib functions."""
    return [f for f in functions if f["module"] not in excluded_modules]


def print_memory_usage(regions, out=sys.stdout):
    print("MEMORY USAGE", file=out)
    print(f"  {'Name':<10} {'Origin':>8} {'Size':>8} {'Used':>8} {'Unused':>8} {'Used%':>7}", file=out)
    for r in regions:
        pct = 100.0 * r["used"] / r["size"] if r["size"] else 0
        print(
            f"  {r['name']:<10} {r['origin']:#06x}   {r['size']:>6}   {r['used']:>6}"
            f"   {r['unused']:>6}   {pct:>5.1f}%",
            file=out,
        )
    print(file=out)


def print_module_summary(groups, grand_total, out=sys.stdout):
    print("MODULE SUMMARY", file=out)
    print(f"  {'Module':<40} {'Code':>6} {'RO Data':>8} {'RW Data':>8}", file=out)
    for group_name, modules, subtotal in groups:
        print(f"  {group_name}", file=out)
        for m in modules:
            print(f"    {m['name']:<38} {m['code']:>6} {m['ro_data']:>8} {m['rw_data']:>8}", file=out)
        if subtotal:
            print(
                f"  {'Subtotal:':<40} {subtotal['code']:>6}"
                f" {subtotal['ro_data']:>8} {subtotal['rw_data']:>8}",
                file=out,
            )
    if grand_total:
        print(
            f"  {'Grand Total:':<40} {grand_total['code']:>6}"
            f" {grand_total['ro_data']:>8} {grand_total['rw_data']:>8}",
            file=out,
        )
    print(file=out)


def print_function_sizes(functions, top_n, out=sys.stdout):
    print(f"LARGEST FUNCTIONS (top {top_n})", file=out)
    print(f"  {'Size':>6}  {'Function':<40} {'Module'}", file=out)
    for f in functions[:top_n]:
        print(f"  {f['size']:>6}  {f['function']:<40} {f['module']}", file=out)
    print(file=out)


def main():
    parser = argparse.ArgumentParser(description="Parse MSP430 linker .map file")
    parser.add_argument("map_file", help="Path to .map file")
    parser.add_argument("--top", type=int, default=20, help="Number of top functions to show (default: 20)")
    parser.add_argument("-o", "--output", help="Write output to file instead of stdout")
    args = parser.parse_args()

    try:
        with open(args.map_file, "r") as f:
            lines = f.readlines()
    except FileNotFoundError:
        print(f"Error: file not found: {args.map_file}", file=sys.stderr)
        sys.exit(1)

    regions = parse_memory_configuration(lines)
    groups, grand_total = parse_module_summary(lines)
    functions = parse_text_functions(lines)
    excluded_modules = get_excluded_modules(groups)
    user_functions = filter_user_functions(functions, excluded_modules)
    user_functions.sort(key=lambda f: f["size"], reverse=True)

    out = open(args.output, "w") if args.output else sys.stdout
    try:
        print_module_summary(groups, grand_total, out)
        print_function_sizes(user_functions, args.top, out)
        print_memory_usage(regions, out)
    finally:
        if out is not sys.stdout:
            out.close()


if __name__ == "__main__":
    main()
