# Remaining RTL8821CE macOS port blockers

The latest diagnostic log reports these missing files:

- `RTL8821CEwifi.hpp`
- `linux/pci.h`

They are intentionally **not** supplied as empty or fake headers.

`RTL8821CEwifi.hpp` must define the actual macOS `IO80211Controller`-based
controller class, its `fHalService` member, and the methods used by
`rtw_bridge.cpp`. It must be designed together with the missing
`HAL/RtlHalService.hpp` and its implementation.

`linux/pci.h` is not a simple declarations-only header for this driver. The
Realtek `pci.c` and `rtw8821ce.c` use Linux PCI device registration, BAR mapping,
DMA, IRQ vector allocation, power management, and PCI error recovery. These
need to be ported to IOKit `IOPCIDevice`, `IODeviceMemory`, interrupt sources,
and the macOS driver lifecycle. A dummy `struct pci_dev` or no-op functions
could make compilation appear to progress while leaving hardware access
nonfunctional or unsafe.

The `linux/bug.h` added in this revision provides basic warning/panic macros
using IOKit logging. The `iopoll.h` shim now defines Darwin's `ETIMEDOUT`
without including the userspace `errno.h` header. These are compatibility
scaffolding only and are not a completed Linux-kernel API port.
