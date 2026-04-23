// SPDX-FileCopyrightText: 2026 AnmiTaliDev <anmitalidev@nuros.org>
// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef RFC2_MESSAGE_H
#define RFC2_MESSAGE_H

#include <stdint.h>
#include <stddef.h>

#define RFC2_LEADER_SIZE   5
#define RFC2_MAX_DATA_LEN  1023

typedef enum {
    RFC2_MSG_REGULAR = 0,
    RFC2_MSG_ERROR   = 1,
    RFC2_MSG_NOP     = 2,
} rfc2_msg_type_t;

typedef struct {
    uint8_t dst_imp;
    uint8_t dst_host;
    uint8_t link;
    uint8_t msg_type;
    uint8_t spare;
} rfc2_leader_t;

typedef struct {
    rfc2_leader_t leader;
    uint8_t       data[RFC2_MAX_DATA_LEN];
    size_t        data_len;
} rfc2_message_t;

void   rfc2_message_init(rfc2_message_t *msg, uint8_t dst_imp, uint8_t dst_host,
                         uint8_t link, rfc2_msg_type_t type);
int    rfc2_message_set_data(rfc2_message_t *msg, const void *data, size_t len);
int    rfc2_message_encode(const rfc2_message_t *msg, uint8_t *buf, size_t buf_len,
                           size_t *out_len);
int    rfc2_message_decode(const uint8_t *buf, size_t buf_len, rfc2_message_t *msg);
int    rfc2_message_is_valid(const rfc2_message_t *msg);

#endif
