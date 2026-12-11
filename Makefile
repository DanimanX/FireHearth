# FireHearth — Makefile
#
# Targets:
#   make test        tooling self-test (synthetic disc, no game data needed)
#   make test-ghidra Ghidra import smoke test (slow, needs pyghidra)
#   make fingerprint identify which compiler built the binary
#   make calibrate   build the same corpus with each runnable compiler
#   make matrix      compile all of src/ with every compiler, diff vs the ROM
#   make signatures  look for compiler/library/version fingerprints
#   make tu-bounds   recover translation-unit boundaries (SHC literal pools)
#   make versions    list known disc versions
#   make extract     extract IP.BIN + boot executable from baserom/<disc>
#   make check       validate the extracted binary and its region
#   make ghidra      import into Ghidra and export config/symbols.txt
#   make split       write asm/ listings from config/symbols.txt
#   make build       compile src/ with the SH-2 toolchain
#   make build-bootable  assemble build/1ST_READ_BOOTABLE.BIN (+ retail .rodata)
#   make verify      compile src/ for SH-2 and diff every function
#                    (CC1=1 uses the original 1996 compiler, SHC=1 uses
#                    Hitachi SHC under wine, otherwise modern gcc)
#   make inspect     show one function with literals (ADDR=0x06004000)
#   make coverage    recompute progress and update README.md
#   make clean       remove build artifacts and asm/ listings
#
# VERSION selects the disc build: usa (default) | japan | undub.
# The undub shares its executable with usa, so usa is the decompilation
# target for both; see docs/VERSIONS.md.

PY      ?= python3
VERSION ?= usa
DISC    ?= baserom/mkr.cue
BIN     ?= baserom/$(VERSION)/1ST_READ.BIN
IPBIN   ?= baserom/$(VERSION)/IP.BIN
BASE    ?= 0x06004000

# Target compiler: local sh-elf-gcc if installed, or user-supplied SH_CC.
SH_CC   ?= $(wildcard tools/sh-elf/bin/sh-elf-gcc)
SH_BIN  := $(abspath $(dir $(SH_CC)))
SH_LIBGCC ?= $(or $(wildcard tools/sh-elf/lib-gcc/sh-elf/*/m2/libgcc.a),-lgcc)
SH_AS   ?= $(dir $(SH_CC))sh-elf-as
SH_LD   ?= $(dir $(SH_CC))sh-elf-ld
SH_OBJCOPY ?= $(dir $(SH_CC))sh-elf-objcopy
SH_NM   ?= $(dir $(SH_CC))sh-elf-nm
CFLAGS  ?= -m2 -mb -O2 -fomit-frame-pointer -fno-builtin -nostdlib \
           -Iinclude -ffreestanding -Wall
ASFLAGS ?= -m2 -mb
LDFLAGS ?= -m2 -mb -T config/linker.ld -nostdlib

SRCS    := $(shell find src -name '*.c' 2>/dev/null | sort)
ASMS    := $(shell find src -name '*.s' 2>/dev/null | sort)
OBJS    := $(patsubst src/%.c,build/%.o,$(SRCS)) \
           $(patsubst src/%.s,build/%.o,$(ASMS))

.PHONY: all help test test-ghidra versions extract check ghidra split \
        build build-bootable verify inspect fingerprint calibrate matrix signatures \
        tu-bounds coverage clean

all: check

help:
	@sed -n '4,19p' Makefile | sed 's/^# \{0,1\}//'

# ---------------------------------------------------------------- self-test
test:
	$(PY) tests/run_tests.py

# Slow: starts a JVM. Verifies the Ghidra import path with a synthetic binary.
test-ghidra:
	tests/ghidra_smoke.sh

# ----------------------------------------------------------------- versions
versions:
	@$(PY) -c 'import json; d=json.load(open("config/versions.json"))["versions"]; [print("%-6s %-42s %s %s" % (k, v.get("label",""), v.get("product",""), v.get("area_codes",""))) for k, v in d.items()]'

# ---------------------------------------------------------------- extraction
extract:
	@test -n "$(DISC)" || { echo "set DISC=baserom/<game>.cue"; exit 2; }
	$(PY) tools/extract_disc.py --disc "$(DISC)" --version "$(VERSION)"

check:
	$(PY) tools/check_baserom.py --bin "$(BIN)" --ip "$(IPBIN)" --base "$(BASE)"

# ------------------------------------------------------------------- ghidra
ghidra:
	FIREHEARTH_BIN="$(BIN)" tools/ghidra/bootstrap.sh

# ------------------------------------------------------------------ splitter
split:
	$(PY) tools/split_binary.py --bin "$(BIN)" --symbols config/symbols.txt \
	  --out asm --base "$(BASE)"

# -------------------------------------------------------------------- build
build/%.o: src/%.c
	@mkdir -p $(dir $@)
	@if [ -z "$(SH_CC)" ]; then \
	  echo "error: no SH-2 toolchain configured. Set SH_CC=/path/to/sh-elf-gcc"; \
	  echo "       see docs/TOOLCHAIN.md"; exit 2; fi
	PATH="$(SH_BIN):$$PATH" $(SH_CC) $(CFLAGS) -c $< -o $@

build/%.o: src/%.s
	@mkdir -p $(dir $@)
	@if [ -z "$(SH_CC)" ]; then \
	  echo "error: no SH-2 toolchain configured. Set SH_CC=/path/to/sh-elf-gcc"; \
	  echo "       see docs/TOOLCHAIN.md"; exit 2; fi
	PATH="$(SH_BIN):$$PATH" $(SH_CC) $(ASFLAGS) -c $< -o $@

build: $(OBJS)
	@if [ -z "$(SH_CC)" ]; then \
	  echo "error: no SH-2 toolchain configured (SH_CC); nothing to link" >&2; \
	  exit 2; fi
	PATH="$(SH_BIN):$$PATH" $(SH_CC) $(LDFLAGS) $(OBJS) $(SH_LIBGCC) -o build/1ST_READ.elf
	PATH="$(SH_BIN):$$PATH" $(SH_OBJCOPY) -O binary build/1ST_READ.elf build/1ST_READ.BIN
	@echo "built: build/1ST_READ.elf  build/1ST_READ.BIN"

verify:
	@if [ ! -x tools/sh-elf/bin/sh-elf-gcc ]; then \
	  echo "error: no SH-2 toolchain. Run tools/sh-elf/setup.sh" >&2; exit 2; fi
ifeq ($(CC1),1)
	$(PY) tools/verify_func.py --all --frontend cygnus --report work/verify_cygnus.json
else ifeq ($(SHC),1)
	$(PY) tools/verify_func.py --all --frontend shc --report work/verify_shc.json
else
	$(PY) tools/verify_func.py --all --report work/verify.json
endif

# Which compiler produced the retail binary? Measures code shape.
fingerprint:
	$(PY) tools/fingerprint.py --samples 600

# Compile a corpus with every runnable compiler and compare the same signals.
calibrate:
	$(PY) tools/calibrate.py

# Whole tree through each compiler: identical-function count, register habits.
matrix:
	$(PY) tools/calibrate.py --matrix

# Recover translation units: a TU ends where a literal-pool block ends.
tu-bounds:
	$(PY) tools/find_tu_bounds.py

# What compiler/library/version evidence is in the retail binary.
signatures:
	$(PY) tools/version_signatures.py

# Show one function's disassembly with literals resolved.
inspect:
	@test -n "$(ADDR)" || { echo "usage: make inspect ADDR=0x06004000"; exit 2; }
	$(PY) tools/inspect_func.py $(ADDR)

# Static Gate 2 gap/prologue audit and MAME dynamic oracle check.
audit-gate2:
	$(PY) tools/trace_mame.py audit-gate2 --bin baserom/$(VERSION)/1ST_READ.BIN

trace-check:
	$(PY) tools/trace_mame.py check

oracle-check:
	$(PY) tools/saturn_oracle.py --check

boot-test: build
	$(PY) tools/test_rebuilt_boot.py --bin build/1ST_READ.BIN --rodata-from baserom/$(VERSION)/1ST_READ.BIN --frames 900

build-bootable: build
	@test -f "$(BIN)" || { echo "error: retail binary not found: $(BIN)"; exit 2; }
	@$(PY) tools/relocate_bootable.py --bin build/1ST_READ.BIN --elf build/1ST_READ.elf \
	  --retail "$(BIN)" --symbols config/symbols.txt --nm "$(SH_NM)" \
	  --out build/1ST_READ_BOOTABLE.BIN

RETAIL_CUE ?= baserom/Magic Knight Rayearth (USA)/Magic Knight Rayearth (USA).cue
SATURN_BIOS ?= $(HOME)/.config/retroarch/system/saturn_bios.bin

patch-disc: build-bootable
	$(PY) tools/patch_disc.py --disc "$(RETAIL_CUE)" --bin build/1ST_READ_BOOTABLE.BIN --out-dir work/patched_disc

run-ymir: patch-disc
	@command -v ymir-sdl3 >/dev/null 2>&1 || { echo "error: ymir-sdl3 not found in PATH" >&2; exit 2; }
	@mkdir -p work/ymir_profile/roms/ipl
	@if [ -f "$(SATURN_BIOS)" ] && [ ! -e work/ymir_profile/roms/ipl/saturn_bios.bin ]; then \
	  ln -s "$(SATURN_BIOS)" work/ymir_profile/roms/ipl/saturn_bios.bin; fi
	ymir-sdl3 -p work/ymir_profile -d work/patched_disc/firehearth.cue

# ----------------------------------------------------------------- coverage
# REPORT selects which verification report the coverage numbers trust.
# Prefer the SHC run (make verify SHC=1) when it exists: it is the strongest
# oracle available, and the one 16 current MATCHING annotations rest on.
REPORT ?= $(or $(wildcard work/verify_shc.json),work/verify.json)

coverage:
	$(PY) tools/coverage.py --update-readme --report $(REPORT)

clean:
	rm -rf build/core build/boot build/*.o build/*.elf build/*.BIN build/*.map
	rm -f asm/*.s
