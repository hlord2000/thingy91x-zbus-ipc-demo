/*
 * Copyright (c) 2026 Nordic Semiconductor ASA
 *
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/sys/util.h>
#include <zephyr/zbus/zbus.h>
#include <zephyr/zbus/proxy_agent/zbus_proxy_agent.h>
#include <zephyr/zbus/proxy_agent/zbus_proxy_agent_ipc.h>

#include "zbus_ipc_hello_common.h"

LOG_MODULE_REGISTER(zbus_ipc_hello, CONFIG_APP_ZBUS_IPC_HELLO_LOG_LEVEL);

BUILD_ASSERT(sizeof(struct zbus_ipc_hello_msg) <= CONFIG_ZBUS_PROXY_AGENT_MAX_MESSAGE_SIZE,
	     "zbus_ipc_hello_msg exceeds proxy-agent message size");

ZBUS_PROXY_AGENT_DEFINE(
	zbus_ipc_hello_proxy,
	ZBUS_PROXY_AGENT_BACKEND_IPC,
	DT_PHANDLE(DT_PATH(zephyr_user), zbus_proxy_ipc)
);

ZBUS_CHAN_DEFINE(
	zbus_ipc_hello_req_chan,
	struct zbus_ipc_hello_msg,
	NULL,
	NULL,
	ZBUS_OBSERVERS_EMPTY,
	ZBUS_MSG_INIT(0)
);

ZBUS_PROXY_ADD_CHAN(zbus_ipc_hello_proxy, zbus_ipc_hello_req_chan);

ZBUS_SHADOW_CHAN_DEFINE(
	zbus_ipc_hello_rsp_chan,
	struct zbus_ipc_hello_msg,
	zbus_ipc_hello_proxy,
	NULL,
	ZBUS_OBSERVERS_EMPTY,
	ZBUS_MSG_INIT(0)
);

static void rsp_listener_cb(const struct zbus_channel *chan)
{
	const struct zbus_ipc_hello_msg *msg = zbus_chan_const_msg(chan);

	LOG_INF("nRF9151 received zbus IPC response %u: %s", msg->sequence, msg->text);
}

ZBUS_LISTENER_DEFINE(zbus_ipc_hello_rsp_listener, rsp_listener_cb);
ZBUS_CHAN_ADD_OBS(zbus_ipc_hello_rsp_chan, zbus_ipc_hello_rsp_listener, 0);

static void zbus_ipc_hello_thread(void *arg1, void *arg2, void *arg3)
{
	struct zbus_ipc_hello_msg msg = {0};

	ARG_UNUSED(arg1);
	ARG_UNUSED(arg2);
	ARG_UNUSED(arg3);

	k_sleep(K_SECONDS(5));

	while (true) {
		int err;

		msg.sequence++;
		snprintk(msg.text, sizeof(msg.text), "hello from nRF9151");

		err = zbus_chan_pub(&zbus_ipc_hello_req_chan, &msg, K_MSEC(100));
		if (err) {
			LOG_ERR("Failed to publish zbus IPC hello request: %d", err);
		} else {
			LOG_INF("nRF9151 sent zbus IPC request %u: %s", msg.sequence, msg.text);
		}

		k_sleep(K_SECONDS(10));
	}
}

K_THREAD_DEFINE(zbus_ipc_hello_tid, 1024, zbus_ipc_hello_thread, NULL, NULL, NULL, 14, 0, 0);
