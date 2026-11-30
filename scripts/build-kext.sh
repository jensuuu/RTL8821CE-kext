#!/usr/bin/env bash
# Usage: build-kext.sh <source-root> <build-dir>
# Env:   SDK ARCH DEPLOYMENT_TARGET BUNDLE_ID ADHOC_SIGN ALLOW_INCOMPLETE [LD64] [JOBS]
set -uo pipefail

ROOT=$(readlink -f "${1:?source root}")
OUT=$(readlink -f -m "${2:?build dir}")
: "${SDK:?SDK must point at MacOSX15.5.sdk}"
ARCH=${ARCH:-x86_64}
DT=${DEPLOYMENT_TARGET:-15.0}
BUNDLE_ID=${BUNDLE_ID:-com.crangel.RTL8821CEwifi}
LD64=${LD64:-ld64.lld}
JOBS=${JOBS:-$(nproc)}
PRODUCT=RTL8821CEwifi

CLANG=${CLANG:-clang}
KFW="$SDK/System/Library/Frameworks/Kernel.framework/Versions/A"
REPORT="$OUT/build-report.txt"
rm -rf "$OUT/failed.txt"; mkdir -p "$OUT/obj" "$OUT/inc"
: > "$REPORT"
log() { echo "$*" | tee -a "$REPORT"; }

# ---------------------------------------------------------------- preflight
# Files the sources #include or the Info.plist/ObjC runtime expect, but which
# are not part of the tree. Without them the kext cannot be linked.
missing=()
need() { [ -e "$ROOT/$1" ] || missing+=("$1  ($2)"); }
need "RTL8821CEwifi.hpp"                    "main IO80211 driver class header, included by RTL80211/rtw_bridge.cpp"
need "RTL8821CEwifi.cpp"                    "main IO80211 driver class implementation (IOClass in Info.plist)"
need "HAL/RtlHalService.hpp"                "register access service used by rtw_bridge.cpp (HAL/ is expected to map to RTL8821CE/)"
need "RTL80211/openbsd/net80211/ieee80211_var.h" "included by compat.h and the net80211 sources"
need "RTL80211/openbsd/net80211/ieee80211_mira.h" "included by compat.h (from itlwm)"
need "RTL80211/linux/firmware.h"            "included by RTL8821CE/main.h"
need "RTL80211/ItlNetworkUserClient.cpp"    "IOUserClientClass in Info.plist (from itlwm)"

if [ ${#missing[@]} -gt 0 ]; then
  log "PREFLIGHT: the source tree is incomplete. Missing:"
  for m in "${missing[@]}"; do log "  - $m"; done
  if [ "${ALLOW_INCOMPLETE:-0}" != 1 ]; then
    log ""
    log "Add these files, or build the diagnostic variant:  nix build .#kext-diagnostic"
    exit 2
  fi
  log "ALLOW_INCOMPLETE=1: continuing; expect compile/link failures."
fi

# HAL/ -> RTL8821CE/ so that #include "HAL/main.h" resolves
ln -sfn "$ROOT/RTL8821CE" "$OUT/inc/HAL"

# ------------------------------------------------------------------ flags
COMMON=(
  -target "$ARCH-apple-macos$DT"
  -isysroot "$SDK"
  -nostdlibinc            # keep clang's own stdarg/stddef, drop /usr/include
  -ffreestanding -fno-builtin -fno-stack-protector
  -mkernel -fno-common -fno-strict-aliasing -fPIC
  -DKERNEL -DKERNEL_PRIVATE -DDRIVER_PRIVATE -DAPPLE -DNeXT
  -DMODULE_NAME=\"$BUNDLE_ID\" -DMODULE_VERSION=\"1.0\"
  -I"$OUT/inc"
  -I"$ROOT/include"
  -I"$ROOT/RTL80211"
  -I"$ROOT/RTL80211/openbsd"
  -I"$ROOT/RTL80211/linux"      # sha1.h etc. do #include "types.h"
  -I"$ROOT/RTL8821CE"
  -I"$ROOT"
  -isystem "$KFW/Headers"
  -isystem "$KFW/Headers/libkern"
  -isystem "$KFW/Headers/libkern/c++"
  -isystem "$KFW/PrivateHeaders"
  -w
)
CFLAGS=("${COMMON[@]}" -x c   -std=gnu11)
CXXFLAGS=("${COMMON[@]}" -x c++ -std=gnu++17 -fapple-kext -fno-exceptions -fno-rtti -fno-use-cxa-atexit)

# ---------------------------------------------------------------- compile
mapfile -t SRCS < <(find "$ROOT/RTL8821CE" "$ROOT/RTL80211" "$ROOT/$PRODUCT" \
                      -type f \( -name '*.c' -o -name '*.cpp' \) 2>/dev/null | sort)
# top-level driver class sources, if present
for f in "$ROOT"/*.cpp; do [ -e "$f" ] && SRCS+=("$f"); done

compile_one() {
  local f=$1 o
  o="$OUT/obj/$(echo "${f#$ROOT/}" | tr '/' '_').o"
  case "$f" in
    # .c files that are really C++ (they pull in IOKit/libkern C++ headers or use bare struct tags)
    # Transport files include IOKit C++ headers (IOPCIDevice, OSMetaClass) => must be C++
    */RTL8821CE/pci.c|*/RTL8821CE/rtw8821ce.c)
           "$CLANG" "${CXXFLAGS[@]}" -c "$f" -o "$o" ;;
    */openbsd/net80211/_string.c) "$CLANG" "${CFLAGS[@]}" -c "$f" -o "$o" ;;
    */openbsd/net80211/*.c|*/openbsd/sys/arp.c)
           "$CLANG" "${CXXFLAGS[@]}" -c "$f" -o "$o" ;;
    *.c)   "$CLANG" "${CFLAGS[@]}"   -c "$f" -o "$o" ;;
    *.cpp) "$CLANG" "${CXXFLAGS[@]}" -c "$f" -o "$o" ;;
  esac
}

log "Compiling ${#SRCS[@]} files for $ARCH-apple-macos$DT ..."
fail=0
for f in "${SRCS[@]}"; do
  while [ "$(jobs -rp | wc -l)" -ge "$JOBS" ]; do wait -n || true; done
  ( compile_one "$f" 2>"$OUT/obj/$(echo "${f#$ROOT/}" | tr '/' '_').err" \
      || echo "FAIL ${f#$ROOT/}" >> "$OUT/failed.txt" ) &
done
wait

if [ -s "$OUT/failed.txt" ]; then
  log ""
  log "Compile failures:"
  sort "$OUT/failed.txt" | tee -a "$REPORT"
  # first error line per failing file, so the cause (usually a missing header) is visible
  for e in "$OUT"/obj/*.err; do
    grep -m1 -E "error:|fatal error:" "$e" 2>/dev/null | sed "s|^|  $(basename "$e" .err): |" | tee -a "$REPORT"
  done
  if [ "${ALLOW_INCOMPLETE:-0}" != 1 ]; then
    exit 3
  fi
  log "ALLOW_INCOMPLETE=1: linking only the objects that compiled (kext will NOT be loadable)."
  # drop any partial objects from failed compiles
  while read -r _ rel; do rm -f "$OUT/obj/$(echo "$rel" | tr '/' '_').o"; done < "$OUT/failed.txt"
fi

# ------------------------------------------------------------------- link
BUNDLE="$OUT/$PRODUCT.kext"
mkdir -p "$BUNDLE/Contents/MacOS" "$BUNDLE/Contents/Resources"
BIN="$BUNDLE/Contents/MacOS/$PRODUCT"

log "Linking kext (needs a linker that supports -kext: $LD64) ..."
if ! "$LD64" -arch "$ARCH" -platform_version macos "$DT" "${SDK_VERSION:-15.5}" \
      -syslibroot "$SDK" -kext -no_deduplicate -undefined dynamic_lookup \
      -o "$BIN" "$OUT"/obj/*.o "$SDK/usr/lib/libkmodc++.a" "$SDK/usr/lib/libkmod.a" 2>"$OUT/link.err"; then
  cat "$OUT/link.err" | tee -a "$REPORT"
  log "Link failed. If the error is about -kext, set LD64 to a cctools/ld64 build that supports kext output."
  exit 4
fi

# ---------------------------------------------------------- Info.plist
python3 - "$ROOT/$PRODUCT/Info.plist" "$BUNDLE/Contents/Info.plist" "$PRODUCT" "$BUNDLE_ID" <<'PY'
import plistlib, sys
src, dst, exe, bid = sys.argv[1:5]
with open(src, 'rb') as f: p = plistlib.load(f)
p.setdefault('CFBundleDevelopmentRegion', 'en')
p['CFBundleExecutable'] = exe
p['CFBundleIdentifier'] = bid
p.setdefault('CFBundleInfoDictionaryVersion', '6.0')
p['CFBundleName'] = exe
p['CFBundlePackageType'] = 'KEXT'
p.setdefault('CFBundleShortVersionString', '1.0')
p.setdefault('CFBundleVersion', '1.0')
for pers in p.get('IOKitPersonalities', {}).values():
    pers['CFBundleIdentifier'] = bid
with open(dst, 'wb') as f: plistlib.dump(p, f)
PY

[ -f "$ROOT/RTL8821CE/firmware/rtw8821c_fw.bin" ] && \
  cp "$ROOT/RTL8821CE/firmware/rtw8821c_fw.bin" "$BUNDLE/Contents/Resources/"

# ------------------------------------------------------------ verification
log "Mach-O header: $(llvm-objdump --macho --private-headers "$BIN" 2>/dev/null | sed -n '1,6p' | tr '\n' ' ')"
llvm-nm "$BIN" 2>/dev/null | grep -q "_kmod_info" || log "WARNING: no _kmod_info symbol; kmutil will refuse to load this."

if [ "${ADHOC_SIGN:-0}" = 1 ]; then
  rcodesign sign "$BUNDLE" 2>&1 | tee -a "$REPORT" || log "WARNING: ad-hoc signing failed"
fi
log "Built $BUNDLE"
