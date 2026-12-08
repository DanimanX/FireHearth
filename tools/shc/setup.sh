#!/usr/bin/env bash
# FireHearth — fetch Hitachi SHC (the Saturn-era C compiler) and check the
# runtime that will execute it.
#
#   tools/shc/setup.sh            # download + verify + report
#   tools/shc/setup.sh --check    # report only
#
# SHC ships as 32-bit Windows PE executables (shc.exe, shcgen.exe, shcasm.exe,
# asmsh.exe). They are NOT ELF and cannot be run directly on Linux.
#
# On x86_64 the story is simple: install wine32 and everything runs natively.
#     sudo dpkg --add-architecture i386 && sudo apt update
#     sudo apt install wine32:i386
#     tools/shc/setup.sh
#     tools/bin/shc.sh --check
#
# On aarch64 the PE must be emulated. qemu-user cannot do it (wine's loader
# re-executes itself and reads /proc/self/exe), and wine's WoW64 path fails
# because wine refuses i386 code on a non-x86 kernel. box64 + a 64-bit wine
# is the remaining route and is still being investigated; see
# docs/TOOLCHAIN.md for the exact errors measured here.
set -euo pipefail

HERE="$(cd "$(dirname "$0")" && pwd)"
ROOT="$(cd "$HERE/../.." && pwd)"
DEST="$HERE/bin"
VERSION="${SHC_VERSION:-shc-v5.0r32}"
URL="https://github.com/decompme/compilers/releases/download/compilers/$VERSION.tar.gz"
# sha256 of the upstream release asset, measured 2026-12-08
SHA256="21f26227e48a2c9325f0aaf954e569b29db8db1dd1174aff32623017d713fdf5"

report() {
    echo "host arch    : $(uname -m)"
    if [[ -f "$DEST/shc.exe" ]]; then
        echo "shc.exe      : $DEST/shc.exe ($(stat -c%s "$DEST/shc.exe") bytes)"
    else
        echo "shc.exe      : missing (run without --check)"
    fi
    local rc=0
    if [[ "$(uname -m)" == "x86_64" ]]; then
        if command -v wine >/dev/null 2>&1; then
            echo "runtime      : wine $(wine --version 2>/dev/null | head -1)"
            if wine --version 2>/dev/null | grep -q .; then
                # A 32-bit PE needs the i386 wine loader.
                if [[ -e /usr/lib/i386-linux-gnu/wine/i386-windows/kernel32.dll ]] ||
                   [[ -e /usr/lib/wine/wine ]]; then
                    echo "wine32       : present"
                else
                    echo "wine32       : MISSING -> sudo apt install wine32:i386"
                    rc=1
                fi
            fi
        else
            echo "runtime      : MISSING -> sudo apt install wine32:i386"
            rc=1
        fi
    else
        if command -v box64 >/dev/null 2>&1 && [[ -x "$ROOT/tools/wine/wine64" ]]; then
            echo "runtime      : box64 + wine64 (experimental)"
        else
            echo "runtime      : none. This host is $(uname -m); SHC needs an"
            echo "               x86 host or a working box64+wine setup."
            echo "               See docs/TOOLCHAIN.md."
            rc=1
        fi
    fi
    return "$rc"
}

if [[ "${1:-}" == "--check" ]]; then
    report
    exit $?
fi

mkdir -p "$DEST"
tmp="$(mktemp -d)"
trap 'rm -rf "$tmp"' EXIT

echo "== fetching $VERSION =="
curl -sSL --max-time 300 -o "$tmp/shc.tar.gz" "$URL"
got="$(sha256sum "$tmp/shc.tar.gz" | cut -d' ' -f1)"
if [[ "$got" != "$SHA256" ]]; then
    echo "error: checksum mismatch for $VERSION" >&2
    echo "  expected $SHA256" >&2
    echo "  got      $got" >&2
    exit 1
fi
echo "checksum OK ($SHA256)"

tar xzf "$tmp/shc.tar.gz" -C "$tmp"
cp -a "$tmp/bin/." "$DEST/"
chmod +x "$DEST"/*.exe 2>/dev/null || true
echo "installed $(ls "$DEST" | wc -l) files into $DEST"
echo
report || true
