// SPDX-FileCopyrightText: 2026 AnmiTaliDev <anmitalidev@nuros.org>
// SPDX-License-Identifier: GPL-3.0-or-later

#include <assert.h>
#include <string.h>
#include "rfc2/message.h"

static void test_init(void)
{
    rfc2_message_t msg;
    rfc2_message_init(&msg, 2, 1, 5, RFC2_MSG_REGULAR);
    assert(msg.leader.dst_imp  == 2);
    assert(msg.leader.dst_host == 1);
    assert(msg.leader.link     == 5);
    assert(msg.leader.msg_type == RFC2_MSG_REGULAR);
    assert(msg.data_len        == 0);
}

static void test_set_data(void)
{
    rfc2_message_t msg;
    rfc2_message_init(&msg, 1, 0, 0, RFC2_MSG_REGULAR);

    const char *text = "test";
    assert(rfc2_message_set_data(&msg, text, 4) == 0);
    assert(msg.data_len == 4);
    assert(memcmp(msg.data, text, 4) == 0);

    uint8_t big[RFC2_MAX_DATA_LEN + 1];
    assert(rfc2_message_set_data(&msg, big, sizeof(big)) == -1);
}

static void test_encode_decode(void)
{
    rfc2_message_t orig;
    rfc2_message_init(&orig, 3, 2, 7, RFC2_MSG_REGULAR);
    rfc2_message_set_data(&orig, "hi", 2);

    uint8_t buf[RFC2_LEADER_SIZE + 2];
    size_t out_len = 0;
    assert(rfc2_message_encode(&orig, buf, sizeof(buf), &out_len) == 0);
    assert(out_len == RFC2_LEADER_SIZE + 2);

    rfc2_message_t decoded;
    assert(rfc2_message_decode(buf, out_len, &decoded) == 0);
    assert(decoded.leader.dst_imp  == orig.leader.dst_imp);
    assert(decoded.leader.dst_host == orig.leader.dst_host);
    assert(decoded.leader.link     == orig.leader.link);
    assert(decoded.data_len        == orig.data_len);
    assert(memcmp(decoded.data, orig.data, orig.data_len) == 0);
}

static void test_is_valid(void)
{
    rfc2_message_t msg;
    rfc2_message_init(&msg, 1, 0, 1, RFC2_MSG_REGULAR);
    assert(rfc2_message_is_valid(&msg) == 1);

    msg.leader.msg_type = 99;
    assert(rfc2_message_is_valid(&msg) == 0);

    assert(rfc2_message_is_valid(NULL) == 0);
}

static void test_decode_too_short(void)
{
    uint8_t buf[2] = {0};
    rfc2_message_t msg;
    assert(rfc2_message_decode(buf, sizeof(buf), &msg) == -1);
}

int main(void)
{
    test_init();
    test_set_data();
    test_encode_decode();
    test_is_valid();
    test_decode_too_short();
    return 0;
}
