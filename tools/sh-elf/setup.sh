#!/usr/bin/env bash
# FireHearth — fetch a local SH-2 cross toolchain (no root needed).
#
# Downloads the Debian sh-elf packages and unpacks them under tools/sh-elf/,
# then creates the bare-name aliases GCC looks for (this GCC build resolves
# the assembler as plain "as", not "sh-elf-as").
#
# This is a MODERN compiler (GCC 13). It is NOT the 1995 Cygnus 2.7-96Q3 or
# Hitachi SHC the game was built with, so it cannot produce byte-identical
# output. It is used to compile the decompiled C for the real target and to
# compare instruction sequences, which catches semantic mistakes. See
# docs/TOOLCHAIN.md.
#
# Usage: tools/sh-elf/setup.sh [--check]
set -euo pipefail

HERE="$(cd "$(dirname "$0")" && pwd)"
PKGS=(gcc-sh-elf binutils-sh-elf libnewlib-sh-elf-dev)

if [[ "${1:-}" == "--check" ]]; then
  if [[ -x "$HERE/bin/sh-elf-gcc" ]]; then
    echo "toolchain present: $("$HERE/bin/sh-elf-gcc" --version | head -1)"
    exit 0
  fi
  echo "toolchain missing: run tools/sh-elf/setup.sh"
  exit 1
fi

tmp="$(mktemp -d)"
trap 'rm -rf "$tmp"' EXIT

echo "== downloading ${PKGS[*]} =="
( cd "$tmp" && apt-get download "${PKGS[@]}" )

echo "== unpacking into $HERE =="
for deb in "$tmp"/*.deb; do
  dpkg-deb -x "$deb" "$tmp/root"
done

rm -rf "$HERE/bin" "$HERE/libexec" "$HERE/lib-gcc" "$HERE/sysroot"
mkdir -p "$HERE"
cp -a "$tmp/root/usr/bin" "$HERE/bin"
cp -a "$tmp/root/usr/libexec" "$HERE/libexec"
cp -a "$tmp/root/usr/lib/gcc" "$HERE/lib-gcc"
[[ -d "$tmp/root/usr/sh-elf" ]] && cp -a "$tmp/root/usr/sh-elf" "$HERE/sysroot"

# This GCC looks for "as"/"ld" unprefixed when relocated out of /usr.
for t in as ld objcopy objdump nm ranlib ar strip readelf addr2line cpp gcc; do
  [[ -e "$HERE/bin/sh-elf-$t" && ! -e "$HERE/bin/$t" ]] && ln -s "sh-elf-$t" "$HERE/bin/$t"
done

echo
"$HERE/bin/sh-elf-gcc" --version | head -1
echo "assembler: $("$HERE/bin/sh-elf-as" --version | head -1)"
echo
echo "use it with:"
echo "  export PATH=$HERE/bin:\$PATH"
echo "  make verify SH_CC=$HERE/bin/sh-elf-gcc"
