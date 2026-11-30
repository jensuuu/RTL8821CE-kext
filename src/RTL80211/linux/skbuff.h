/*
 * RTL8821CE macOS port scaffold.
 *
 * Linux struct sk_buff is not ABI-compatible with Darwin mbuf_t. This file
 * only supplies the minimum type bridge needed to expose the next porting
 * errors. Packet allocation, queueing, cloning, DMA and ownership semantics
 * must be implemented before this driver can be used.
 */
#ifndef RTL8821CE_LINUX_SKBUFF_H
#define RTL8821CE_LINUX_SKBUFF_H

#include <stddef.h>
#include <stdint.h>
#include <sys/kpi_mbuf.h>

struct sk_buff {
    mbuf_t m;                 /* Darwin packet backing, when present */
    unsigned char *data;      /* Linux linear-data view; not yet managed */
    unsigned int len;
    unsigned int queue_mapping;
    unsigned char cb[48];
    struct sk_buff *next;
    struct sk_buff *prev;
};

struct sk_buff_head {
    struct sk_buff *next;
    struct sk_buff *prev;
    unsigned int qlen;
};

/* Deliberately declarations only: these require a real mbuf-backed port. */
struct sk_buff *alloc_skb(unsigned int size, unsigned int priority);
void kfree_skb(struct sk_buff *skb);
void dev_kfree_skb(struct sk_buff *skb);
void skb_reserve(struct sk_buff *skb, int len);
void *skb_put(struct sk_buff *skb, unsigned int len);
void *skb_put_zero(struct sk_buff *skb, unsigned int len);
void *skb_push(struct sk_buff *skb, unsigned int len);
unsigned char *skb_pull(struct sk_buff *skb, unsigned int len);
void skb_put_data(struct sk_buff *skb, const void *data, unsigned int len);
struct sk_buff *skb_copy(const struct sk_buff *skb, unsigned int priority);
unsigned int skb_get_queue_mapping(const struct sk_buff *skb);
void skb_queue_head_init(struct sk_buff_head *list);
void skb_queue_tail(struct sk_buff_head *list, struct sk_buff *skb);
struct sk_buff *skb_dequeue(struct sk_buff_head *list);
void skb_unlink(struct sk_buff *skb, struct sk_buff_head *list);
void skb_queue_purge(struct sk_buff_head *list);
unsigned int skb_queue_len(const struct sk_buff_head *list);

#define skb_queue_walk_safe(list, skb, tmp) \
    for ((skb) = (list)->next, (tmp) = (skb)->next; \
         (skb) != (struct sk_buff *)(list); \
         (skb) = (tmp), (tmp) = (skb)->next)

#endif /* RTL8821CE_LINUX_SKBUFF_H */
