// SPDX-FileCopyrightText: 2026 AnmiTaliDev <anmitalidev@nuros.org>
// SPDX-License-Identifier: GPL-3.0-or-later

#include <string.h>
#include "rfc2/message.h"

void rfc2_message_init(rfc2_message_t *msg, uint8_t dst_imp, uint8_t dst_host,
                       uint8_t link, rfc2_msg_type_t type)
{
    memset(msg, 0, sizeof(*msg));
    msg->leader.dst_imp  = dst_imp;
    msg->leader.dst_host = dst_host;
    msg->leader.link     = link;
    msg->leader.msg_type = (uint8_t)type;
    msg->leader.spare    = 0;
}

int rfc2_message_set_data(rfc2_message_t *msg, const void *data, size_t len)
{
    if (!msg || !data || len > RFC2_MAX_DATA_LEN)
        return -1;
    memcpy(msg->data, data, len);
    msg->data_len = len;
    return 0;
}

int rfc2_message_encode(const rfc2_message_t *msg, uint8_t *buf, size_t buf_len,
                        size_t *out_len)
{
    size_t total = RFC2_LEADER_SIZE + msg->data_len;
    if (!msg || !buf || !out_len || buf_len < total)
        return -1;

    buf[0] = msg->leader.dst_imp;
    buf[1] = msg->leader.dst_host;
    buf[2] = msg->leader.link;
    buf[3] = msg->leader.msg_type;
    buf[4] = msg->leader.spare;

    if (msg->data_len > 0)
        memcpy(buf + RFC2_LEADER_SIZE, msg->data, msg->data_len);

    *out_len = total;
    return 0;
}

int rfc2_message_decode(const uint8_t *buf, size_t buf_len, rfc2_message_t *msg)
{
    if (!buf || !msg || buf_len < RFC2_LEADER_SIZE)
        return -1;

    size_t data_len = buf_len - RFC2_LEADER_SIZE;
    if (data_len > RFC2_MAX_DATA_LEN)
        return -1;

    msg->leader.dst_imp  = buf[0];
    msg->leader.dst_host = buf[1];
    msg->leader.link     = buf[2];
    msg->leader.msg_type = buf[3];
    msg->leader.spare    = buf[4];
    msg->data_len        = data_len;

    if (data_len > 0)
        memcpy(msg->data, buf + RFC2_LEADER_SIZE, data_len);

    return 0;
}

int rfc2_message_is_valid(const rfc2_message_t *msg)
{
    if (!msg)
        return 0;
    if (msg->leader.msg_type > RFC2_MSG_NOP)
        return 0;
    if (msg->data_len > RFC2_MAX_DATA_LEN)
        return 0;
    return 1;
}
