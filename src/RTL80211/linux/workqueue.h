/* Linux workqueues are not equivalent to IOWorkLoop/IOCommandGate.
 * Definitions are intentionally incomplete until cancellation and lifetime
 * semantics are implemented for the macOS driver. */
#ifndef RTL8821CE_LINUX_WORKQUEUE_H
#define RTL8821CE_LINUX_WORKQUEUE_H
struct work_struct;
struct delayed_work;
struct workqueue_struct;
#endif
