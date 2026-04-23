// SPDX-FileCopyrightText: 2026 AnmiTaliDev <anmitalidev@nuros.org>
// SPDX-License-Identifier: GPL-3.0-or-later

#include <stdlib.h>
#include <string.h>
#include "rfc2/host.h"
#include "rfc2/message.h"

struct rfc2_host {
    uint8_t       imp_num;
    uint8_t       host_num;
    rfc2_message_t queue[RFC2_HOST_QUEUE_SIZE];
    int           queue_head;
    int           queue_tail;
    int           queue_count;
};

rfc2_host_t *rfc2_host_create(uint8_t imp_num, uint8_t host_num)
{
    rfc2_host_t *host = calloc(1, sizeof(*host));
    if (!host)
        return NULL;
    host->imp_num  = imp_num;
    host->host_num = host_num;
    return host;
}

void rfc2_host_destroy(rfc2_host_t *host)
{
    free(host);
}

uint8_t rfc2_host_get_imp(const rfc2_host_t *host)
{
    return host->imp_num;
}

uint8_t rfc2_host_get_num(const rfc2_host_t *host)
{
    return host->host_num;
}

int rfc2_host_send(rfc2_host_t *host, uint8_t dst_imp, uint8_t dst_host,
                   uint8_t link, const void *data, size_t len)
{
    (void)host;
    (void)dst_imp;
    (void)dst_host;
    (void)link;
    (void)data;
    (void)len;
    // Sending is handled by the network layer; this validates parameters only.
    if (!host || !data || len > RFC2_MAX_DATA_LEN)
        return -1;
    return 0;
}

int rfc2_host_deliver(rfc2_host_t *host, const rfc2_message_t *msg)
{
    if (!host || !msg)
        return -1;
    if (host->queue_count >= RFC2_HOST_QUEUE_SIZE)
        return -1;
    memcpy(&host->queue[host->queue_tail], msg, sizeof(*msg));
    host->queue_tail = (host->queue_tail + 1) % RFC2_HOST_QUEUE_SIZE;
    host->queue_count++;
    return 0;
}

int rfc2_host_recv(rfc2_host_t *host, rfc2_message_t *out_msg)
{
    if (!host || !out_msg || host->queue_count == 0)
        return -1;
    memcpy(out_msg, &host->queue[host->queue_head], sizeof(*out_msg));
    host->queue_head = (host->queue_head + 1) % RFC2_HOST_QUEUE_SIZE;
    host->queue_count--;
    return 0;
}

int rfc2_host_pending(const rfc2_host_t *host)
{
    if (!host)
        return 0;
    return host->queue_count;
}
