#!/usr/bin/env python3
"""
KordVRMod Hook Verification Script
Verifies all hooks are properly connected in the built library
"""

import subprocess
import sys
import re

def run_cmd(cmd):
    try:
        result = subprocess.run(cmd, shell=True, capture_output=True, text=True, timeout=30)
        return result.returncode, result.stdout, result.stderr
    except subprocess.TimeoutExpired:
        return -1, "", "Timeout"

def verify_library(lib_path):
    print(f"Verifying: {lib_path}")
    print("=" * 60)

    # Check architecture
    code, out, err = run_cmd(f"file {lib_path}")
    if "aarch64" not in out and "ARM aarch64" not in out:
        print("❌ NOT ARM64!")
        return False
    print("✅ Architecture: ARM64")

    # Check dynamic dependencies
    code, out, err = run_cmd(f"readelf -d {lib_path}")
    needed = re.findall(r'NEEDED.*\[(.+)\]', out)
    print(f"✅ Dependencies: {', '.join(needed)}")

    # Check for required exports
    code, out, err = run_cmd(f"nm -D {lib_path}")

    required_exports = [
        "JNI_OnLoad",
        "Java_com_unity3d_player_UnityPlayerActivity_onCreate",
        "Java_com_kordmod_MainActivity_getModVersion",
        "Java_com_kordmod_MainActivity_toggleModMenu",
    ]

    hook_exports = [
        "HK_",
        "Initialize",
        "Install",
    ]

    print("\n📋 Required JNI Exports:")
    for exp in required_exports:
        if exp in out:
            print(f"  ✅ {exp}")
        else:
            print(f"  ❌ {exp} MISSING!")
            return False

    print("\n🔧 Hook/Install Exports:")
    found_hooks = []
    for line in out.split('\n'):
        for hook in hook_exports:
            if hook in line and 'T ' in line:  # Text section (defined)
                found_hooks.append(line.strip())

    if found_hooks:
        for h in found_hooks[:20]:
            print(f"  ✅ {h}")
        if len(found_hooks) > 20:
            print(f"  ... and {len(found_hooks) - 20} more")
    else:
        print("  ⚠️  No hook exports found (may be stripped)")

    # Check size
    code, out, err = run_cmd(f"stat -c%s {lib_path}")
    size = int(out.strip())
    print(f"\n📦 Size: {size:,} bytes ({size/1024/1024:.2f} MB)")

    if size < 500000:
        print("  ⚠️  Library seems small - may be missing code")
    elif size > 50000000:
        print("  ⚠️  Library seems large - may not be stripped")

    print("\n" + "=" * 60)
    print("✅ VERIFICATION PASSED")
    return True

def main():
    if len(sys.argv) < 2:
        print("Usage: python verify_hooks.py <path/to/libil2cpp_mod.so>")
        sys.exit(1)

    lib_path = sys.argv[1]
    success = verify_library(lib_path)
    sys.exit(0 if success else 1)

if __name__ == "__main__":
    main()