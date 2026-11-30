# RTL8821CEwifi.kext — Nix cross-build

Builds the kext on Linux with nixpkgs' clang + `ld64.lld` against **your own** macOS 15.5 SDK.
`src/` is the unmodified content of `RTL8821CEwifi.kext-main.zip`.

## 1. Add the SDK to the Nix store

The SDK isn't redistributable, so it is never downloaded. The store file name must match
`nix/sdk.nix`, and the hash must be exactly this one:

    cp /path/to/MacOSX15_5_sdk_tar.xz /tmp/MacOSX15.5.sdk.tar.xz
    nix-store --add-fixed sha256 /tmp/MacOSX15.5.sdk.tar.xz

(sha256 of your tarball: `5096f730e9935adbd99d4bb082c3c6c01c077d966405ee4ae45705521476332e`.
`nix-store --add-fixed` only imports the file; it does not build anything.)

## 2. Build

    nix build .#kext              # result/RTL8821CEwifi.kext
    nix build .#kext-diagnostic   # keeps going and writes result/build-report.txt

Options (override in `flake.nix`): `arch` (default `x86_64`), `deploymentTarget`, `bundleId`,
`adhocSign`, `allowIncomplete`.

## Important: the uploaded source tree is incomplete

`nix build .#kext` stops in preflight with exit 2 because these files are absent from the zip:

- `RTL8821CEwifi.hpp` / `RTL8821CEwifi.cpp`: the main driver class. `Info.plist` names it
  (`IOClass`) and `rtw_bridge.cpp` includes it. Nothing in the zip defines it.
- `HAL/RtlHalService.hpp`: included by `rtw_bridge.cpp`. The build maps `HAL/` to `RTL8821CE/`
  for `#include "HAL/main.h"`, but the service header itself doesn't exist.
- `net80211/ieee80211_var.h`: included by `compat.h` and the net80211 sources.
- `linux/firmware.h`: included by `RTL8821CE/main.h`.
- `ItlNetworkUserClient`: named as `IOUserClientClass` in `Info.plist`; it comes from itlwm.

There is also no Xcode project or Makefile in the zip. Those files likely exist only in the
author's local checkout (the upstream README says the project is still under development).
Add them under `src/` and the build proceeds.

## What is untested

I had no Nix, Linux clang, or network in my sandbox, so **none of this has been built**. I verified
only the SDK contents (Kernel.framework headers, `libkmod.a`, `libkmodc++.a` are present), the
SDK hash, and the preflight script. Likely trouble spots once the sources are complete:

- **Kext linking.** The script calls `ld64.lld -kext`. If your lld rejects `-kext`, set `LD64` to a
  cctools-port `ld64` that supports it. The script prints this hint on failure.
- Kexts built outside Xcode may need `libcc_kext` (not in the SDK) or compiler-rt builtins.
- The IO80211 headers in `include/` target the private Skywalk-era API, so compile errors there are plausible.
- `_kmod_info` must exist in the output (the script warns if not), or `kmutil` won't load it.

## Using the result

Ad-hoc signing is done by `rcodesign`. macOS 15 won't load an unsigned or ad-hoc kext without
changing SIP/kext policy, or injecting it with OpenCore on a Hackintosh (the usual route for this
hardware). Test at your own risk, as the upstream README says.

## Diagnostic result (your build, 62 files)

Two groups were build-flag problems and are fixed in `scripts/build-kext.sh`: `types.h` (include path
for `RTL80211/linux`) and `timeout.c`/`arp.c` (they are C++ and are now compiled as C++). Everything else
is genuinely missing source, not a Nix problem:

- `net80211/ieee80211_var.h` (OpenBSD net80211, available in itlwm)
- 15 Linux-compat headers that `RTL8821CE/*.c` include: `net/mac80211.h`, `asm/byteorder.h`,
  `linux/{average,bcd,bitops,debugfs,devcoredump,firmware,interrupt,iopoll,module,pci,seq_file,vmalloc,workqueue}.h`.
  Only `bitfield.h kernel.h random.h types.h` exist in `RTL80211/linux/`.
- `RTL8821CEwifi.hpp/.cpp`, `HAL/RtlHalService.hpp`, `ItlNetworkUserClient`

## Additional Linux compatibility headers (scaffolding)

The follow-up archive adds `RTL80211/linux/{debugfs.h,seq_file.h,iopoll.h,devcoredump.h,module.h,bcd.h,firmware.h}` to resolve several direct missing-header diagnostics. These are **not a complete Linux-to-IOKit port**:

- debugfs/seq_file are intentionally declarations only; Linux debugfs must stay disabled.
- `iopoll.h` provides the small atomic polling macro used by the power-sequence code.
- `module.h` metadata macros are no-ops; IOKit must register the driver.
- firmware loading and device coredump APIs are declarations only and still need macOS implementations.
- the existing `linux/net/mac80211.h` is the upstream Linux header and itself depends on additional Linux networking headers/APIs. It is not a macOS-compatible implementation.

The `RTL8821CEwifi.hpp/.cpp`, `HAL/RtlHalService.hpp`, and `ItlNetworkUserClient.cpp` files are still absent. They describe the actual IOKit driver class, hardware register service, and user client; they cannot safely be generated as empty headers or stubs. Consequently, this archive is an incremental compile scaffold, not a buildable kext.
