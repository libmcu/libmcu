/*
 * SPDX-FileCopyrightText: 2026 권경환 Kyunghwan Kwon <k@libmcu.org>
 *
 * SPDX-License-Identifier: MIT
 */

#ifndef LIBMCU_ESP_IDF_BLE_GATT_FLAGS_H
#define LIBMCU_ESP_IDF_BLE_GATT_FLAGS_H

#include <stdint.h>
#include "host/ble_gatt.h"
#include "libmcu/ble.h"

static inline uint16_t lm_ble_gatt_flags(uint16_t op)
{
	static const struct {
		uint16_t op;
		uint16_t flag;
	} map[] = {
		{ BLE_GATT_OP_READ,		BLE_GATT_CHR_F_READ },
		{ BLE_GATT_OP_WRITE,		BLE_GATT_CHR_F_WRITE },
		{ BLE_GATT_OP_NOTIFY,		BLE_GATT_CHR_F_NOTIFY },
		{ BLE_GATT_OP_INDICATE,		BLE_GATT_CHR_F_INDICATE },
		{ BLE_GATT_OP_ENC_READ,		BLE_GATT_CHR_F_READ_ENC },
		{ BLE_GATT_OP_AUTH_READ,	BLE_GATT_CHR_F_READ_AUTHEN },
		{ BLE_GATT_OP_AUTHORIZE_READ,	BLE_GATT_CHR_F_READ_AUTHOR },
		{ BLE_GATT_OP_ENC_WRITE,	BLE_GATT_CHR_F_WRITE_ENC },
		{ BLE_GATT_OP_AUTH_WRITE,	BLE_GATT_CHR_F_WRITE_AUTHEN },
		{ BLE_GATT_OP_AUTHORIZE_WRITE,	BLE_GATT_CHR_F_WRITE_AUTHOR },
	};
	uint16_t flags = 0;

	for (unsigned int i = 0; i < sizeof(map) / sizeof(map[0]); i++) {
		if (op & map[i].op) {
			flags |= map[i].flag;
		}
	}

	return flags;
}

#endif /* LIBMCU_ESP_IDF_BLE_GATT_FLAGS_H */
