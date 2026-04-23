// SPDX-FileCopyrightText: 2026 AnmiTaliDev <anmitalidev@nuros.org>
// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef RFC2_HOST_H
#define RFC2_HOST_H

#include <stdint.h>
#include <stddef.h>
#include "rfc2/message.h"

#define RFC2_HOST_QUEUE_SIZE 16

typedef struct rfc2_host rfc2_host_t;

rfc2_host_t *rfc2_host_create(uint8_t imp_num, uint8_t host_num);
void         rfc2_host_destroy(rfc2_host_t *host);

uint8_t rfc2_host_get_imp(const rfc2_host_t *host);
uint8_t rfc2_host_get_num(const rfc2_host_t *host);

int rfc2_host_send(rfc2_host_t *host, uint8_t dst_imp, uint8_t dst_host,
                   uint8_t link, const void *data, size_t len);
int rfc2_host_recv(rfc2_host_t *host, rfc2_message_t *out_msg);
int rfc2_host_deliver(rfc2_host_t *host, const rfc2_message_t *msg);
int rfc2_host_pending(const rfc2_host_t *host);

#endif
