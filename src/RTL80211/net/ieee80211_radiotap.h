/* Radiotap compatibility placeholder. Implement only if monitor-mode metadata
 * is required; Apple packet metadata uses a different interface. */
#ifndef RTL8821CE_NET_IEEE80211_RADIOTAP_H
#define RTL8821CE_NET_IEEE80211_RADIOTAP_H
#include <stdint.h>
struct ieee80211_radiotap_header {
    uint8_t it_version;
    uint8_t it_pad;
    uint16_t it_len;
    uint32_t it_present;
} __attribute__((packed));
#endif
