/*
 * Linux IEEE 802.11 compatibility header placeholder.
 * The upstream Linux header is a large API/ABI surface. Do not substitute
 * Apple's private 802.11 headers: the structures and constants differ.
 * Port required before compiling the Realtek mac80211 driver.
 */
#ifndef RTL8821CE_LINUX_IEEE80211_H
#define RTL8821CE_LINUX_IEEE80211_H
#include <stdint.h>
/* Common protocol constants used by low-level code. More definitions are
 * intentionally not guessed; compiler diagnostics identify the required API. */
#define IEEE80211_MAX_SSID_LEN 32
#define IEEE80211_MAX_DATA_LEN 2304
#endif
