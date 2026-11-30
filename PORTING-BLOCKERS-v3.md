# RTL8821CE macOS porting blockers (v3)

## Added in v3

- `src/RTL80211/linux/if_ether.h`: minimal guarded Ethernet constants (`ETH_ALEN`, `ETH_HLEN`, `ETH_P_PAE`) used by this source tree.

## Still not implemented

These are not safe to satisfy with empty headers or dummy declarations:

- `linux/pci.h`: the upstream `RTL8821CE/pci.c` uses Linux PCI enumeration, BAR mapping, DMA mapping/coherent allocations, MSI/interrupt vectors, NAPI, power management, and PCI error recovery. A macOS port needs an IOKit `IOPCIDevice`/DMA/interrupt implementation and a redesign of the PCI transport; a header-only shim cannot provide this.
- `RTL8821CEwifi.hpp` and `RTL8821CEwifi.cpp`: the actual `IO80211Controller` driver class and lifecycle/interface integration are absent.
- `HAL/RtlHalService.hpp`: actual hardware register access service is absent.
- `RTL80211/ItlNetworkUserClient.cpp`: user-client implementation referenced by the kext metadata is absent.

## Build note

This archive only resolves the `linux/if_ether.h` include reported in the supplied build log. It does not claim that the driver compiles or works. The next expected hard blocker is `linux/pci.h` (unless another earlier transitive include is reported first).
