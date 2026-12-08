#!/usr/bin/env bash
# FireHearth — run Hitachi SHC (the Saturn-era C compiler) from Unix.
#
#   tools/bin/shc.sh -cpu=sh2 -endian=big -optimize=1 -speed foo.c
#   tools/bin/shc.sh --check
#
# SHC is a 32-bit Windows PE program. It is driven here by wine inside a
# prefix dedicated to this project (tools/.wine) with WINEDEBUG=-all, so a
# compile pays no debug-trace overhead. On aarch64 the Windows PE has to be
# executed by an x86 emulator; the wrapper prefers box64/wine, because
# qemu-user cannot satisfy wine's loader, which re-executes itself and reads
# /proc/self/exe (see docs/TOOLCHAIN.md for the measurements).
#
# Source and output paths are translated to the Z: drive (winepath -w) so a
# PE tool sees them as Windows paths, and the assembly SHC writes is passed
# through a CRLF normaliser, because its output is byte-comparable only after
# the line endings are fixed.
set -uo pipefail

ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
SHC_DIR="${SHC_DIR:-$ROOT/tools/shc/bin}"
PREFIX="${SHC_PREFIX:-$ROOT/tools/.wine}"
BOX64="${BOX64:-$ROOT/tools/box64/box64}"
WINELOADER_BIN="${SHC_WINELOADER:-$ROOT/tools/wine/wine64}"

msg() { printf '%s\n' "$*" >&2; }
die() { msg "shc: $*"; exit 2; }

find_shc() {
    # shc.exe is the driver; shcgen/shcasm are its back ends.
    local c
    for c in "$SHC_DIR/shc.exe" "$SHC_DIR/SHC.EXE"; do
        [[ -f "$c" ]] && { printf '%s' "$c"; return 0; }
    done
    return 1
}

runner() {
    # Echo the command prefix that runs a Windows PE.
    if [[ "$(uname -m)" == "x86_64" ]]; then
        command -v wine >/dev/null 2>&1 && { printf 'wine'; return 0; }
        return 1
    fi
    if [[ -x "$BOX64" ]]; then
        printf '%s %s' "$BOX64" "$WINELOADER_BIN"
        return 0
    fi
    if [[ -x "$ROOT/tools/wine/wine64" ]] && command -v box64 >/dev/null 2>&1; then
        printf 'box64 %s' "$ROOT/tools/wine/wine64"
        return 0
    fi
    return 1
}

if [[ "${1:-}" == "--check" ]]; then
    rc=0
    if shc=$(find_shc); then
        echo "shc.exe      : $shc"
    else
        echo "shc.exe      : MISSING (run tools/shc/setup.sh)"; rc=1
    fi
    if r=$(runner); then
        echo "runtime      : $r"
    else
        echo "runtime      : MISSING (needs wine on x86_64, box64+wine on arm64)"; rc=1
    fi
    echo "prefix       : $PREFIX$([[ -d $PREFIX ]] && echo '' || echo ' (not created)')"
    exit "$rc"
fi

[[ $# -gt 0 ]] || die "no arguments; try --check"

shc=$(find_shc) || die "shc.exe not found in $SHC_DIR (run tools/shc/setup.sh)"
read -r -a R <<< "$(runner)" || die "no way to run a 32-bit Windows binary on this host"

export WINEPREFIX="$PREFIX"
export WINEDEBUG="${SHC_WINEDEBUG:--all}"
export WINEDLLOVERRIDES="${WINEDLLOVERRIDES:-mscoree,mshtml=}"
mkdir -p "$PREFIX"

# Unix -> Windows path translation. winepath itself needs the runtime, so
# fall back to the plain Z: mapping if it is unavailable.
winpath() {
    local p="$1"
    local w
    if w=$( "${R[@]}" winepath -w "$p" 2>/dev/null ) && [[ -n "$w" ]]; then
        printf '%s' "$w"
    else
        printf 'Z:%s' "${p//\//\\}"
    fi
}

args=()
for a in "$@"; do
    case "$a" in
        /*)
            if [[ -e "$a" ]]; then args+=("$(winpath "$a")"); else args+=("$a"); fi
            ;;
        *) args+=("$a") ;;
    esac
done

# SHC writes its assembly next to the source unless -object/-assembly says
# otherwise; run it in a scratch directory and normalise whatever it emits.
"${R[@]}" "$shc" "${args[@]}"
status=$?

# Normalise CRLF in any .s/.asm produced in the working tree.
if command -v perl >/dev/null 2>&1; then
    find . -maxdepth 1 -name '*.s' -newermt '-2 minutes' -print0 2>/dev/null |
        xargs -0 -r perl -pi -e 's/\r\n/\n/g'
fi

exit "$status"
