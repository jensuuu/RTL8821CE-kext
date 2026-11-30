/*
 * Main driver class declaration scaffold.
 * This is intentionally NOT an IOService/IO80211Controller implementation.
 * Info.plist currently names RTL8821CEwifi as IOClass; a real controller
 * subclass, start/stop lifecycle, PCI matching, networking interface setup,
 * and packet input path are still required.
 */
#ifndef RTL8821CEWIFI_HPP
#define RTL8821CEWIFI_HPP
#include <sys/kpi_mbuf.h>
#include <stdint.h>
class RtlHalService;
class RTL8821CEwifi {
public:
    RtlHalService *fHalService = nullptr;
    void inputPacket(mbuf_t packet, unsigned int length, unsigned int options, void *params);
};
#endif
