# RTL8821CE macOS port — v4 added-file inventory

This archive adds the files requested from the previous missing-file inventory.
It is a source-tree completion/diagnostic scaffold, **not a working Wi-Fi kext**.

## Added Linux compatibility paths

- `src/RTL80211/linux/skbuff.h`
- `src/RTL80211/linux/pci.h`
- `src/RTL80211/linux/ieee80211.h`
- `src/RTL80211/linux/lockdep.h`
- `src/RTL80211/linux/unaligned.h`
- `src/RTL80211/linux/average.h`
- `src/RTL80211/linux/bitops.h`
- `src/RTL80211/linux/interrupt.h`
- `src/RTL80211/linux/vmalloc.h`
- `src/RTL80211/linux/workqueue.h`
- `src/RTL80211/net/cfg80211.h`
- `src/RTL80211/net/codel.h`
- `src/RTL80211/net/ieee80211_radiotap.h`
- `src/RTL80211/asm/byteorder.h`

## Added project files

- `src/RTL8821CEwifi.hpp`
- `src/RTL8821CEwifi.cpp`
- `src/HAL/RtlHalService.hpp`
- `src/RTL80211/ItlNetworkUserClient.cpp`

## Important limitations

Several files above are explicit placeholders or partial type shims. In particular:

- Linux `mac80211`/`cfg80211` is a substantial wireless-stack API, not just a set
  of headers. Apple's IO80211/Apple80211 APIs are different.
- `sk_buff` must be fully adapted to Darwin `mbuf_t`, including allocation,
  cloning, queueing, lifetime, DMA mapping and ownership.
- Linux PCI calls in `RTL8821CE/pci.c` must be replaced with IOPCIDevice,
  IOMemoryMap, IODMACommand and IOInterruptEventSource operations.
- `RTL8821CEwifi` is not yet an IOService/IO80211Controller subclass. The
  Info.plist IOClass therefore is not implemented.
- `ItlNetworkUserClient` is not yet an IOUserClient subclass.
- `RtlHalService` is an abstract interface only; no register-access backend
  has been implemented.
- `average.h`, `interrupt.h`, `workqueue.h`, `cfg80211.h`, `codel.h`, and
  `ieee80211.h` are incomplete. Further compile errors are expected.

Do not install or load the resulting diagnostic artifact. The purpose of this
archive is to put the missing paths in place and expose the next real API and
implementation blockers without claiming that empty stubs make the driver work.
