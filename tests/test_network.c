// SPDX-FileCopyrightText: 2026 AnmiTaliDev <anmitalidev@nuros.org>
// SPDX-License-Identifier: GPL-3.0-or-later

#include <assert.h>
#include <string.h>
#include "rfc2/network.h"
#include "rfc2/imp.h"
#include "rfc2/host.h"
#include "rfc2/message.h"

static void test_direct_delivery(void)
{
    rfc2_network_t *net  = rfc2_network_create();
    rfc2_imp_t     *imp1 = rfc2_imp_create(1);
    rfc2_imp_t     *imp2 = rfc2_imp_create(2);
    rfc2_host_t    *src  = rfc2_host_create(1, 0);
    rfc2_host_t    *dst  = rfc2_host_create(2, 0);

    rfc2_imp_attach_host(imp1, src);
    rfc2_imp_attach_host(imp2, dst);
    rfc2_network_add_imp(net, imp1);
    rfc2_network_add_imp(net, imp2);
    rfc2_network_connect_imps(net, 1, 2);

    const char *payload = "rfc2";
    assert(rfc2_network_send(net, src, 2, 0, 1, payload, 4) == 0);

    rfc2_message_t msg;
    assert(rfc2_host_recv(dst, &msg) == 0);
    assert(msg.data_len == 4);
    assert(memcmp(msg.data, payload, 4) == 0);
    assert(msg.leader.link == 1);

    rfc2_host_destroy(src);
    rfc2_host_destroy(dst);
    rfc2_imp_destroy(imp1);
    rfc2_imp_destroy(imp2);
    rfc2_network_destroy(net);
}

static void test_unknown_destination(void)
{
    rfc2_network_t *net = rfc2_network_create();
    rfc2_imp_t     *imp = rfc2_imp_create(1);
    rfc2_host_t    *src = rfc2_host_create(1, 0);

    rfc2_imp_attach_host(imp, src);
    rfc2_network_add_imp(net, imp);

    assert(rfc2_network_send(net, src, 99, 0, 0, "x", 1) == -1);

    rfc2_host_destroy(src);
    rfc2_imp_destroy(imp);
    rfc2_network_destroy(net);
}

static void test_same_imp_delivery(void)
{
    rfc2_network_t *net = rfc2_network_create();
    rfc2_imp_t     *imp = rfc2_imp_create(1);
    rfc2_host_t    *h0  = rfc2_host_create(1, 0);
    rfc2_host_t    *h1  = rfc2_host_create(1, 1);

    rfc2_imp_attach_host(imp, h0);
    rfc2_imp_attach_host(imp, h1);
    rfc2_network_add_imp(net, imp);

    assert(rfc2_network_send(net, h0, 1, 1, 2, "ping", 4) == 0);

    rfc2_message_t msg;
    assert(rfc2_host_recv(h1, &msg) == 0);
    assert(msg.data_len == 4);
    assert(memcmp(msg.data, "ping", 4) == 0);

    rfc2_host_destroy(h0);
    rfc2_host_destroy(h1);
    rfc2_imp_destroy(imp);
    rfc2_network_destroy(net);
}

static void test_multi_hop(void)
{
    rfc2_network_t *net  = rfc2_network_create();
    rfc2_imp_t     *imp1 = rfc2_imp_create(1);
    rfc2_imp_t     *imp2 = rfc2_imp_create(2);
    rfc2_imp_t     *imp3 = rfc2_imp_create(3);
    rfc2_host_t    *src  = rfc2_host_create(1, 0);
    rfc2_host_t    *dst  = rfc2_host_create(3, 0);

    rfc2_imp_attach_host(imp1, src);
    rfc2_imp_attach_host(imp3, dst);
    rfc2_network_add_imp(net, imp1);
    rfc2_network_add_imp(net, imp2);
    rfc2_network_add_imp(net, imp3);
    rfc2_network_connect_imps(net, 1, 2);
    rfc2_network_connect_imps(net, 2, 3);

    // imp2 is intermediate; routing goes imp1 -> imp2 -> imp3
    assert(rfc2_network_send(net, src, 3, 0, 4, "hop", 3) == 0);

    rfc2_message_t msg;
    assert(rfc2_host_recv(dst, &msg) == 0);
    assert(msg.data_len == 3);
    assert(memcmp(msg.data, "hop", 3) == 0);

    rfc2_host_destroy(src);
    rfc2_host_destroy(dst);
    rfc2_imp_destroy(imp1);
    rfc2_imp_destroy(imp2);
    rfc2_imp_destroy(imp3);
    rfc2_network_destroy(net);
}

int main(void)
{
    test_direct_delivery();
    test_unknown_destination();
    test_same_imp_delivery();
    test_multi_hop();
    return 0;
}
