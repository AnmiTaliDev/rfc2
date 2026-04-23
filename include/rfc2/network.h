// SPDX-FileCopyrightText: 2026 AnmiTaliDev <anmitalidev@nuros.org>
// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef RFC2_NETWORK_H
#define RFC2_NETWORK_H

#include <stdint.h>
#include "rfc2/imp.h"
#include "rfc2/host.h"
#include "rfc2/message.h"

#define RFC2_NETWORK_MAX_IMPS 16

typedef struct rfc2_network rfc2_network_t;

rfc2_network_t *rfc2_network_create(void);
void            rfc2_network_destroy(rfc2_network_t *net);

int rfc2_network_add_imp(rfc2_network_t *net, rfc2_imp_t *imp);
int rfc2_network_connect_imps(rfc2_network_t *net, uint8_t imp_a, uint8_t imp_b);
int rfc2_network_send(rfc2_network_t *net, rfc2_host_t *src,
                      uint8_t dst_imp, uint8_t dst_host,
                      uint8_t link, const void *data, size_t len);

#endif
