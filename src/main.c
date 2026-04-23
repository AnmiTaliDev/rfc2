// SPDX-FileCopyrightText: 2026 AnmiTaliDev <anmitalidev@nuros.org>
// SPDX-License-Identifier: GPL-3.0-or-later

#include <stdio.h>
#include <string.h>
#include "rfc2/network.h"
#include "rfc2/imp.h"
#include "rfc2/host.h"
#include "rfc2/message.h"

int main(void)
{
    rfc2_network_t *net = rfc2_network_create();

    rfc2_imp_t *imp1 = rfc2_imp_create(1);
    rfc2_imp_t *imp2 = rfc2_imp_create(2);

    rfc2_host_t *host_a = rfc2_host_create(1, 0);
    rfc2_host_t *host_b = rfc2_host_create(2, 0);

    rfc2_imp_attach_host(imp1, host_a);
    rfc2_imp_attach_host(imp2, host_b);

    rfc2_network_add_imp(net, imp1);
    rfc2_network_add_imp(net, imp2);
    rfc2_network_connect_imps(net, 1, 2);

    const char *payload = "Hello, ARPANET!";
    int rc = rfc2_network_send(net, host_a, 2, 0, 1,
                               payload, strlen(payload));
    printf("send: %s\n", rc == 0 ? "ok" : "failed");

    rfc2_message_t msg;
    rc = rfc2_host_recv(host_b, &msg);
    if (rc == 0) {
        printf("recv: dst_imp=%u dst_host=%u link=%u data=\"%.*s\"\n",
               msg.leader.dst_imp, msg.leader.dst_host, msg.leader.link,
               (int)msg.data_len, (char *)msg.data);
    } else {
        printf("recv: no message\n");
    }

    rfc2_host_destroy(host_a);
    rfc2_host_destroy(host_b);
    rfc2_imp_destroy(imp1);
    rfc2_imp_destroy(imp2);
    rfc2_network_destroy(net);

    return 0;
}
