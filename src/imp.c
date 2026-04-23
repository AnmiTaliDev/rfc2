// SPDX-FileCopyrightText: 2026 AnmiTaliDev <anmitalidev@nuros.org>
// SPDX-License-Identifier: GPL-3.0-or-later

#include <stdlib.h>
#include <string.h>
#include "rfc2/imp.h"

struct rfc2_imp {
    uint8_t      imp_num;
    rfc2_host_t *hosts[RFC2_IMP_MAX_HOSTS];
    int          host_count;
    rfc2_imp_t  *peers[RFC2_IMP_MAX_PEERS];
    int          peer_count;
};

rfc2_imp_t *rfc2_imp_create(uint8_t imp_num)
{
    rfc2_imp_t *imp = calloc(1, sizeof(*imp));
    if (!imp)
        return NULL;
    imp->imp_num = imp_num;
    return imp;
}

void rfc2_imp_destroy(rfc2_imp_t *imp)
{
    free(imp);
}

uint8_t rfc2_imp_get_num(const rfc2_imp_t *imp)
{
    return imp->imp_num;
}

int rfc2_imp_attach_host(rfc2_imp_t *imp, rfc2_host_t *host)
{
    if (!imp || !host || imp->host_count >= RFC2_IMP_MAX_HOSTS)
        return -1;
    imp->hosts[imp->host_count++] = host;
    return 0;
}

int rfc2_imp_connect_peer(rfc2_imp_t *imp, rfc2_imp_t *peer)
{
    if (!imp || !peer || imp->peer_count >= RFC2_IMP_MAX_PEERS)
        return -1;
    for (int i = 0; i < imp->peer_count; i++) {
        if (imp->peers[i] == peer)
            return 0;
    }
    imp->peers[imp->peer_count++] = peer;
    return 0;
}

static int route_internal(rfc2_imp_t *imp, const rfc2_message_t *msg,
                           uint8_t from_imp)
{
    if (!imp || !msg)
        return -1;

    if (msg->leader.dst_imp == imp->imp_num) {
        for (int i = 0; i < imp->host_count; i++) {
            if (rfc2_host_get_num(imp->hosts[i]) == msg->leader.dst_host)
                return rfc2_host_deliver(imp->hosts[i], msg);
        }
        return -1;
    }

    for (int i = 0; i < imp->peer_count; i++) {
        if (rfc2_imp_get_num(imp->peers[i]) == from_imp)
            continue;
        if (route_internal(imp->peers[i], msg, imp->imp_num) == 0)
            return 0;
    }

    return -1;
}

int rfc2_imp_route(rfc2_imp_t *imp, const rfc2_message_t *msg)
{
    return route_internal(imp, msg, imp->imp_num);
}
