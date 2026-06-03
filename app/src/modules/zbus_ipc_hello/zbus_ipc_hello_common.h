/*
 * Copyright (c) 2026 Nordic Semiconductor ASA
 *
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

#ifndef ZBUS_IPC_HELLO_COMMON_H_
#define ZBUS_IPC_HELLO_COMMON_H_

#include <stdint.h>

#define ZBUS_IPC_HELLO_TEXT_MAX_LEN 32

struct zbus_ipc_hello_msg {
	uint32_t sequence;
	char text[ZBUS_IPC_HELLO_TEXT_MAX_LEN];
};

#endif /* ZBUS_IPC_HELLO_COMMON_H_ */
