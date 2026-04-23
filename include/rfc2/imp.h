// SPDX-FileCopyrightText: 2026 AnmiTaliDev <anmitalidev@nuros.org>
// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef RFC2_IMP_H
#define RFC2_IMP_H

#include <stdint.h>
#include "rfc2/message.h"
#include "rfc2/host.h"

#define RFC2_IMP_MAX_HOSTS 4
#define RFC2_IMP_MAX_PEERS 8

typedef struct rfc2_imp rfc2_imp_t;

rfc2_imp_t *rfc2_imp_create(uint8_t imp_num);
void        rfc2_imp_destroy(rfc2_imp_t *imp);

uint8_t rfc2_imp_get_num(const rfc2_imp_t *imp);

int rfc2_imp_attach_host(rfc2_imp_t *imp, rfc2_host_t *host);
int rfc2_imp_connect_peer(rfc2_imp_t *imp, rfc2_imp_t *peer);
int rfc2_imp_route(rfc2_imp_t *imp, const rfc2_message_t *msg);

#endif
