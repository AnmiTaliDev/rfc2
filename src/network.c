// SPDX-FileCopyrightText: 2026 AnmiTaliDev <anmitalidev@nuros.org>
// SPDX-License-Identifier: GPL-3.0-or-later

#include <stdlib.h>
#include <string.h>
#include "rfc2/network.h"

struct rfc2_network {
    rfc2_imp_t *imps[RFC2_NETWORK_MAX_IMPS];
    int         imp_count;
};

rfc2_network_t *rfc2_network_create(void)
{
    return calloc(1, sizeof(rfc2_network_t));
}

void rfc2_network_destroy(rfc2_network_t *net)
{
    free(net);
}

int rfc2_network_add_imp(rfc2_network_t *net, rfc2_imp_t *imp)
{
    if (!net || !imp || net->imp_count >= RFC2_NETWORK_MAX_IMPS)
        return -1;
    net->imps[net->imp_count++] = imp;
    return 0;
}

int rfc2_network_connect_imps(rfc2_network_t *net, uint8_t imp_a, uint8_t imp_b)
{
    if (!net)
        return -1;

    rfc2_imp_t *a = NULL, *b = NULL;
    for (int i = 0; i < net->imp_count; i++) {
        if (rfc2_imp_get_num(net->imps[i]) == imp_a)
            a = net->imps[i];
        if (rfc2_imp_get_num(net->imps[i]) == imp_b)
            b = net->imps[i];
    }

    if (!a || !b)
        return -1;

    if (rfc2_imp_connect_peer(a, b) < 0)
        return -1;
    if (rfc2_imp_connect_peer(b, a) < 0)
        return -1;
    return 0;
}

int rfc2_network_send(rfc2_network_t *net, rfc2_host_t *src,
                      uint8_t dst_imp, uint8_t dst_host,
                      uint8_t link, const void *data, size_t len)
{
    if (!net || !src || !data || len > RFC2_MAX_DATA_LEN)
        return -1;

    if (rfc2_host_send(src, dst_imp, dst_host, link, data, len) < 0)
        return -1;

    rfc2_message_t msg;
    rfc2_message_init(&msg, dst_imp, dst_host, link, RFC2_MSG_REGULAR);
    if (rfc2_message_set_data(&msg, data, len) < 0)
        return -1;

    uint8_t src_imp = rfc2_host_get_imp(src);
    for (int i = 0; i < net->imp_count; i++) {
        if (rfc2_imp_get_num(net->imps[i]) == src_imp)
            return rfc2_imp_route(net->imps[i], &msg);
    }

    return -1;
}
