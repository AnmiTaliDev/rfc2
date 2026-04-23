// SPDX-FileCopyrightText: 2026 AnmiTaliDev <anmitalidev@nuros.org>
// SPDX-License-Identifier: GPL-3.0-or-later

#include <assert.h>
#include <string.h>
#include "rfc2/host.h"
#include "rfc2/message.h"

static void test_create_destroy(void)
{
    rfc2_host_t *h = rfc2_host_create(1, 0);
    assert(h != NULL);
    assert(rfc2_host_get_imp(h) == 1);
    assert(rfc2_host_get_num(h) == 0);
    rfc2_host_destroy(h);
}

static void test_deliver_recv(void)
{
    rfc2_host_t *h = rfc2_host_create(1, 0);
    assert(rfc2_host_pending(h) == 0);

    rfc2_message_t msg;
    rfc2_message_init(&msg, 1, 0, 3, RFC2_MSG_REGULAR);
    rfc2_message_set_data(&msg, "abc", 3);

    assert(rfc2_host_deliver(h, &msg) == 0);
    assert(rfc2_host_pending(h) == 1);

    rfc2_message_t out;
    assert(rfc2_host_recv(h, &out) == 0);
    assert(rfc2_host_pending(h) == 0);
    assert(out.data_len == 3);
    assert(memcmp(out.data, "abc", 3) == 0);

    rfc2_host_destroy(h);
}

static void test_recv_empty(void)
{
    rfc2_host_t *h = rfc2_host_create(1, 0);
    rfc2_message_t out;
    assert(rfc2_host_recv(h, &out) == -1);
    rfc2_host_destroy(h);
}

static void test_queue_overflow(void)
{
    rfc2_host_t *h = rfc2_host_create(1, 0);
    rfc2_message_t msg;
    rfc2_message_init(&msg, 1, 0, 0, RFC2_MSG_NOP);

    for (int i = 0; i < RFC2_HOST_QUEUE_SIZE; i++)
        assert(rfc2_host_deliver(h, &msg) == 0);

    assert(rfc2_host_deliver(h, &msg) == -1);
    rfc2_host_destroy(h);
}

static void test_send_validation(void)
{
    rfc2_host_t *h = rfc2_host_create(1, 0);
    const char data[] = "x";
    assert(rfc2_host_send(h, 2, 0, 1, data, 1) == 0);
    assert(rfc2_host_send(NULL, 2, 0, 1, data, 1) == -1);
    assert(rfc2_host_send(h, 2, 0, 1, NULL, 1) == -1);
    rfc2_host_destroy(h);
}

int main(void)
{
    test_create_destroy();
    test_deliver_recv();
    test_recv_empty();
    test_queue_overflow();
    test_send_validation();
    return 0;
}
